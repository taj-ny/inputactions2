#include "ConfigLoader.h"
#include "Config.h"
#include <QDBusMessage>
#include <QDir>
#include <QFileInfo>
#include <andromeda/Engine.h>
#include <andromeda/extensions/ExtensionLifecyclePhaseException.h>
#include <andromeda/extensions/ExtensionLifecyclePhaseExecutor.h>
#include <andromeda/extensions/ExtensionManager.h>
#include <andromeda/promises/Promises.h>
#include <inputactions/input/InputBackend.h>
#include <inputactions/plugins/Plugin.h>
#include <inputactions/plugins/PluginInitEvent.h>
#include <inputactions/plugins/PluginPostInitEvent.h>

namespace InputActions
{

ConfigLoader::ConfigLoader()
    : m_bus(QDBusConnection::sessionBus())
{
    m_bus.registerService("dev.taj-ny.inputactions");
    m_bus.registerObject("/dev/taj_ny/inputactions/ConfigLoader", this, QDBusConnection::ExportAllSlots);
}

ConfigLoader::~ConfigLoader()
{
    if (m_currentConfig) {
        m_currentConfig->destroyAndDeleteLater();
    }
    m_bus.unregisterService("dev.taj-ny.inputactions");
    m_bus.unregisterObject("/dev/taj_ny/inputactions/ConfigLoader");
}

void ConfigLoader::load(const QDBusMessage &message)
{
    message.setDelayedReply(true);
    load().then([this, message]() {
        m_bus.send(message.createReply());
    });
}

QFuture<void> ConfigLoader::load()
{
    QFuture<void> future;
    if (m_currentFuture.isFinished()) {
        future = doLoad();
    } else {
        future = m_currentFuture
                     .then([this]() {
                         return doLoad();
                     })
                     .unwrap();
    }

    // Wrap future to allow multiple continuations
    auto promise = std::make_shared<QPromise<void>>();
    promise->start();
    m_currentFuture = future.then([promise]() {
        promise->finish();
    });
    return promise->future();
}

QFuture<void> ConfigLoader::doLoad()
{
    auto promise = std::make_shared<QPromise<void>>();
    promise->start();

    auto &config = *new Config();
    auto &extensionManager = config.extensionManager();
    extensionManager.executeLoadPhase()
        .then([&extensionManager]() {
            return extensionManager.executePreInitPhase();
        })
        .unwrap()
        .then([&extensionManager]() {
            return extensionManager.executeRuntimeInitPhase();
        })
        .unwrap()
        .then([&extensionManager]() {
            return extensionManager.executeInitPhase();
        })
        .unwrap()
        .then([&extensionManager, &config]() {
            Andromeda::ExtensionLifecyclePhaseExecutor executor("inputActionsInit", extensionManager, config.jsEngine());

            executor.setupPluginPhase<Plugin, &Plugin::inputActionsInit, PluginInitEvent>([&config](auto &plugin, auto &instance) {
                return std::make_unique<PluginInitEvent>(config.inputBackend());
            });
            executor.setupScriptPhase();

            return executor.execute();
        })
        .unwrap()
        .then([&extensionManager]() {
            return extensionManager.executePostInitPhase();
        })
        .unwrap()
        .then([this]() {
            if (auto *config = m_currentConfig) {
                m_currentConfig = {};
                return config->destroyAndDeleteLater();
            }
            return QtFuture::makeReadyVoidFuture();
        })
        .unwrap()
        .then([this, &extensionManager, &config]() {
            m_currentConfig = &config;
            config.inputBackend().initialize();

            Andromeda::ExtensionLifecyclePhaseExecutor executor("inputActionsPostInit", extensionManager, config.jsEngine());

            executor.setupPluginPhase<Plugin, &Plugin::inputActionsPostInit, PluginPostInitEvent>([](auto &plugin, auto &instance) {
                return std::make_unique<PluginPostInitEvent>();
            });
            executor.setupScriptPhase();

            return executor.execute();
        })
        .unwrap()
        .then([promise]() {
            promise->finish();
        })
        .onFailed([this, &config, promise](const Andromeda::ExtensionLifecyclePhaseException &e) {
            qWarning() << e.what();
            config.destroyAndDeleteLater();
            if (&config == m_currentConfig) {
                m_currentConfig = {};
            }
            promise->finish();
        });
    return promise->future();
}

ConfigLoader &ConfigLoader::instance()
{
    if (!s_instance) {
        s_instance = std::make_shared<ConfigLoader>();
    }
    return *s_instance;
}

void ConfigLoader::destroyInstance()
{
    s_instance.reset();
}

}