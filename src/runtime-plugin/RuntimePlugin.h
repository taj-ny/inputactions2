#pragma once

#include <QObject>
#include <andromeda/plugins/runtime/RuntimePlugin.h>

namespace Andromeda
{
class ExtensionMetadata;
}

namespace InputActions
{

class Input;

class RuntimePlugin
    : public QObject
    , public Andromeda::RuntimePlugin
{
    Q_OBJECT

public:
    RuntimePlugin(Input &input);

    QFuture<void> runtimeInit(Andromeda::RuntimePluginInitEvent &event) override;

    static Andromeda::ExtensionMetadata metadata();

private:
    Input &m_input;
};

}