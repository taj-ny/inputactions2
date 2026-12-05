#include <inputactions/plugins/PluginInitEvent.h>

namespace InputActions
{

PluginInitEvent::PluginInitEvent(InputBackend &inputBackend)
    : m_inputBackend(inputBackend)
{
}

}