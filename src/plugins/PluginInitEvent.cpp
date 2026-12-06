#include <inputactions/plugins/PluginInitEvent.h>

namespace InputActions
{

PluginInitEvent::PluginInitEvent(Input &input)
    : m_input(input)
{
}

}