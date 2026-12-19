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
    Input *m_input;
    Andromeda::Engine *m_jsEngine;
    Andromeda::ExtensionManager *m_extensionManager;
};

}