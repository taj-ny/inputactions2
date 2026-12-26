#include "Config.h"
#include "inputactions/InputActionsHost.h"
#include "runtime-plugin/RuntimePlugin.h"
#include <andromeda/Engine.h>
#include <andromeda/Error.h>
#include <andromeda/extensions/ExtensionManager.h>
#include <andromeda/extensions/ExtensionMetadata.h>
#include <inputactions/input/Input.h>

namespace InputActions
{

Config::Config()
    : m_input(InputActionsHost::instance().createInput())
    , m_jsEngine(new Andromeda::Engine())
    , m_extensionManager(new Andromeda::ExtensionManager(*m_jsEngine))
{
    m_input->setParent(this);
    m_jsEngine->setParent(this);
    m_extensionManager->setParent(this);

    m_jsEngine->qtEngine().installExtensions(QJSEngine::ConsoleExtension | QJSEngine::GarbageCollectionExtension);

    // temporary solution
    connect(m_jsEngine, &Andromeda::Engine::unhandledError, this, [](const auto &e) {
        qWarning() << e.what();
    });

    m_extensionManager->addBuiltinExtension(RuntimePlugin::metadata(), std::make_unique<RuntimePlugin>(*m_input));

    Andromeda::ExtensionMetadata inputActionsExtension("dev.taj-ny.inputactions");
    inputActionsExtension.dependenciesRef().emplace_back(RuntimePlugin::metadata().id());
    inputActionsExtension.dependenciesRef().emplace_back("dev.taj-ny.inputactions.main", true);
    m_extensionManager->addBuiltinExtension(inputActionsExtension);
    m_extensionManager->addBuiltinExtension(InputActionsHost::instance().id());
    m_extensionManager->addDependency(inputActionsExtension.id());
}

Config::~Config() = default;

QFuture<void> Config::destroyAndDeleteLater()
{
    m_input->reset();
    return m_extensionManager->executeUnloadPhase().then([this]() {
        deleteLater();
    });
}

Input &Config::input() const
{
    return *m_input;
}

Andromeda::Engine &Config::jsEngine() const
{
    return *m_jsEngine;
}

Andromeda::ExtensionManager &Config::extensionManager()
{
    return *m_extensionManager;
}

}