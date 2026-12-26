#pragma once

#include <inputactions/inputactions_export.h>
#include <memory>

namespace InputActions
{

class Input;
class InputEvent;
class InputEventHandler;

class INPUTACTIONS_EXPORT InputEventContext
{
public:
    InputEventContext(Input &input, InputEventHandler &handler, bool synthetic = false);

    /**
     * Whether to block the event, preventing it from reaching the next handler. Changing this property after the event handler function has returned has no
     * effect.
     */
    bool block() const { return m_block; }
    void setBlock(bool value) { m_block = value; }

    /**
     * Whether this is an artificial input event that did not originate from an input device. Real events which had their properties modified also count as
     * synthetic.
     */
    bool synthetic() const { return m_synthetic; }

    /**
     * Sends the specified input event through the handler chain starting from the next handler, then emits the event if not blocked.
     *
     * If the InputEventHandler is no longer installed, this method does nothing.
     */
    void processEvent(const InputEvent &event);

private:
    bool m_block{};
    bool m_synthetic{};

    Input *m_input;
    InputEventHandler *m_handler;
};

}