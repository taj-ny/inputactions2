#pragma once

#include <QFuture>
#include <inputactions/inputactions_export.h>

namespace InputActions
{

class InputBackend;

class INPUTACTIONS_EXPORT PluginInitEvent
{
public:
    PluginInitEvent(InputBackend &inputBackend);

    InputBackend &inputBackend() { return m_inputBackend; }

private:
    Q_DISABLE_COPY_MOVE(PluginInitEvent)

    InputBackend &m_inputBackend;
};

}