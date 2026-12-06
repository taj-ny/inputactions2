#pragma once

#include <QFuture>
#include <memory>

namespace Andromeda
{
class Engine;
class ExtensionManager;
}

namespace InputActions
{

class ConfigWatcher;
class CoreJSModule;
class Input;

class Config : public QObject
{
    Q_OBJECT

public:
    Config();
    ~Config() override;

    Input &input() const;
    Andromeda::Engine &jsEngine() const;
    Andromeda::ExtensionManager &extensionManager();

    QFuture<void> destroyAndDeleteLater();

private:
    std::unique_ptr<Input> m_input;
    std::unique_ptr<Andromeda::Engine> m_jsEngine;
    std::unique_ptr<Andromeda::ExtensionManager> m_extensionManager;
};

}