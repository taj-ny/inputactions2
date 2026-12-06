#include "Config.h"
#include "inputactions/InputActionsHost.h"
#include "runtime-plugin/RuntimePlugin.h"
#include <andromeda/Engine.h>
#include <andromeda/extensions/ExtensionManager.h>
#include <andromeda/extensions/ExtensionMetadata.h>
#include <inputactions/input/InputBackend.h>

namespace InputActions
{

Config::Config()
    : m_inputBackend(InputActionsHost::instance().createInputBackend())
    , m_jsEngine(std::make_unique<Andromeda::Engine>())
    , m_extensionManager(std::make_unique<Andromeda::ExtensionManager>(*m_jsEngine))
{
    m_jsEngine->qtEngine().installExtensions(QJSEngine::ConsoleExtension);

    m_extensionManager->addBuiltinExtension(RuntimePlugin::metadata(), std::make_unique<RuntimePlugin>(*m_inputBackend));

    Andromeda::ExtensionMetadata inputActionsExtension("org.inputactions");
    inputActionsExtension.dependenciesRef().emplace_back(RuntimePlugin::metadata().id());
    inputActionsExtension.dependenciesRef().emplace_back("org.inputactions.user-config", true);
    m_extensionManager->addBuiltinExtension(inputActionsExtension);
    m_extensionManager->addDependency(inputActionsExtension.id());
}

Config::~Config() = default;

QFuture<void> Config::destroyAndDeleteLater()
{
    return m_extensionManager->executeUnloadPhase().then([this]() {
        deleteLater();
    });
}

InputBackend &Config::inputBackend() const
{
    return *m_inputBackend;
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