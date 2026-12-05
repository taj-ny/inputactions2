#pragma once

#include <QObject>
#include <andromeda/plugins/runtime/RuntimePlugin.h>

namespace Andromeda
{
class ExtensionMetadata;
}

namespace InputActions
{

class InputBackend;

class RuntimePlugin
    : public QObject
    , public Andromeda::RuntimePlugin
{
    Q_OBJECT

public:
    RuntimePlugin(InputBackend &inputBackend);

    QFuture<void> runtimeInit(Andromeda::RuntimePluginInitEvent &event) override;

    static Andromeda::ExtensionMetadata metadata();

private:
    InputBackend &m_inputBackend;
};

}