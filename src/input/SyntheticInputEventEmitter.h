#pragma once

#include <inputactions/input/InputEventHandler.h>

namespace InputActions
{

class Input;

class SyntheticInputEventEmitter : public InputEventHandler
{
public:
    SyntheticInputEventEmitter(Input &input);

    void event(const InputEvent &event, InputEventContext &context) override;

private:
    Input &m_input;
};

}