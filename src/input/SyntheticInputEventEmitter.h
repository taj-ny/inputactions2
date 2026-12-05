#pragma once

#include <inputactions/input/InputEventHandler.h>

namespace InputActions
{

class InputBackend;

class SyntheticInputEventEmitter : public InputEventHandler
{
public:
    SyntheticInputEventEmitter(InputBackend &inputBackend);

    void event(const InputEvent &event, InputEventContext &context) override;

private:
    InputBackend &m_inputBackend;
};

}