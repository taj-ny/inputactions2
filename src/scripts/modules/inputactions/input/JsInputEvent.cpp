#include "JsInputEvent.h"
#include "JsInputDevice.h"
#include <inputactions/input/InputDevice.h>

namespace InputActions
{

JsInputDevice *JsInputEvent::sender() const
{
    return new JsInputDevice(parent().sender());
}

void JsInputEvent::setSender(JsInputDevice *sender)
{
    parent().setSender(sender->parent());
}

JSKeyboardKeyEvent::JSKeyboardKeyEvent(JsInputDevice *sender)
    : m_parent(sender->parent())
{
}

JSKeyboardKeyEvent::JSKeyboardKeyEvent(KeyboardKeyEvent parent)
    : m_parent(std::move(parent))
{
}

uint32_t JSKeyboardKeyEvent::key() const
{
    return m_parent.key();
}

void JSKeyboardKeyEvent::setKey(uint32_t value)
{
    m_parent.setKey(value);
}

bool JSKeyboardKeyEvent::state() const
{
    return m_parent.state();
}

void JSKeyboardKeyEvent::setState(bool value)
{
    m_parent.setState(value);
}

JSPointerButtonEvent::JSPointerButtonEvent(JsInputDevice *sender)
    : m_parent(sender->parent())
{
}

JSPointerButtonEvent::JSPointerButtonEvent(PointerButtonEvent parent)
    : m_parent(std::move(parent))
{
}

uint32_t JSPointerButtonEvent::button() const
{
    return m_parent.button();
}

void JSPointerButtonEvent::setButton(uint32_t value)
{
    m_parent.setButton(value);
}

bool JSPointerButtonEvent::state() const
{
    return m_parent.state();
}

void JSPointerButtonEvent::setState(bool value)
{
    m_parent.setState(value);
}

JSPointerFrameEvent::JSPointerFrameEvent(JsInputDevice *sender)
    : m_parent(sender->parent())
{
}

JSPointerFrameEvent::JSPointerFrameEvent(PointerFrameEvent parent)
    : m_parent(std::move(parent))
{
}

}