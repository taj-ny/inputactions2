#include "ScriptInitEvent.h"
#include "modules/inputactions/input/JsInputBackend.h"
#include <andromeda/Engine.h>
#include <inputactions/plugins/PluginInitEvent.h>

namespace InputActions
{

ScriptInitEvent::ScriptInitEvent(std::unique_ptr<PluginInitEvent> parent, Andromeda::Engine &engine)
    : m_parent(std::move(parent))
    , m_inputBackend(parent->inputBackend(), engine)
{
    QJSEngine::setObjectOwnership(&m_inputBackend, QJSEngine::CppOwnership);
}

ScriptInitEvent::~ScriptInitEvent() = default;

}