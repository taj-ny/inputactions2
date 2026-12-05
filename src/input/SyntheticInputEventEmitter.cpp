#include "SyntheticInputEventEmitter.h"
#include <inputactions/input/InputBackend.h>
#include <inputactions/input/InputEventContext.h>

namespace InputActions
{

SyntheticInputEventEmitter::SyntheticInputEventEmitter(InputBackend &inputBackend)
    : m_inputBackend(inputBackend)
{
}

void SyntheticInputEventEmitter::event(const InputEvent &event, InputEventContext &context)
{
    if (context.synthetic()) {
        m_inputBackend.emitSyntheticEvent(event);
    }
}

}