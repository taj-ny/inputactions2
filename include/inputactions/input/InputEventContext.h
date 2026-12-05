#pragma once

#include <inputactions/inputactions_export.h>

namespace InputActions
{

class INPUTACTIONS_EXPORT InputEventContext
{
public:
    InputEventContext(bool synthetic = false);

    /**
     * Whether to block the event, preventing it from reaching the next handler.
     */
    bool block() const { return m_block; }
    void setBlock(bool value) { m_block = value; }

    bool synthetic() const { return m_synthetic; }

private:
    bool m_block{};
    bool m_synthetic{};
};

}