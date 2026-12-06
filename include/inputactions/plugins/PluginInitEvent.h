#pragma once

#include <QFuture>
#include <inputactions/inputactions_export.h>

namespace InputActions
{

class Input;

class INPUTACTIONS_EXPORT PluginInitEvent
{
public:
    PluginInitEvent(Input &input);

    Input &input() { return m_input; }

private:
    Q_DISABLE_COPY_MOVE(PluginInitEvent)

    Input &m_input;
};

}