#include <inputactions/input/Input.h>
#include <inputactions/input/InputEventContext.h>

namespace InputActions
{

InputEventContext::InputEventContext(Input &input, InputEventHandler &handler, bool synthetic)
    : m_synthetic(synthetic)
    , m_input(&input)
    , m_handler(&handler)
{
}

void InputEventContext::processEvent(const InputEvent &event)
{
    m_input->processEventInternal(event, true, m_handler);
}

}