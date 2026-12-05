#pragma once

#include "modules/inputactions/input/JsInputBackend.h"
#include <QObject>
#include <inputactions/plugins/Plugin.h>

namespace Andromeda
{
class Engine;
}

namespace InputActions
{

class ScriptInitEvent : public QObject
{
    Q_OBJECT

    Q_PROPERTY(JsInputBackend *inputBackend READ inputBackend)

public:
    ScriptInitEvent(std::unique_ptr<PluginInitEvent> parent, Andromeda::Engine &engine);
    ~ScriptInitEvent();

    JsInputBackend *inputBackend() { return &m_inputBackend; }

private:
    std::unique_ptr<PluginInitEvent> m_parent;
    JsInputBackend m_inputBackend;
};

}