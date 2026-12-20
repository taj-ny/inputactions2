#include "SyntheticInputEventEmitter.h"
#include <inputactions/input/Input.h>
#include <inputactions/input/InputEventContext.h>

namespace InputActions
{

SyntheticInputEventEmitter::SyntheticInputEventEmitter(Input &input)
    : m_input(input)
{
    setPosition(UINT32_MAX);
}

void SyntheticInputEventEmitter::event(const InputEvent &event, InputEventContext &context)
{
    if (context.synthetic()) {
        m_input.emitSyntheticEvent(event);
    }
}

}