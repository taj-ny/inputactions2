#include <andromeda/Engine.h>
#include <inputactions/input/InputDevice.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputDevice.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputEvent.h>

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

JsKeyboardKeyEvent::JsKeyboardKeyEvent(JsInputDevice *sender)
    : m_parent(sender->parent())
{
}

JsKeyboardKeyEvent::JsKeyboardKeyEvent(KeyboardKeyEvent parent)
    : m_parent(std::move(parent))
{
}

uint32_t JsKeyboardKeyEvent::key() const
{
    return m_parent.key();
}

void JsKeyboardKeyEvent::setKey(uint32_t value)
{
    m_parent.setKey(value);
}

bool JsKeyboardKeyEvent::state() const
{
    return m_parent.state();
}

void JsKeyboardKeyEvent::setState(bool value)
{
    m_parent.setState(value);
}

JsPointerButtonEvent::JsPointerButtonEvent(JsInputDevice *sender)
    : m_parent(sender->parent())
{
}

JsPointerButtonEvent::JsPointerButtonEvent(PointerButtonEvent parent)
    : m_parent(std::move(parent))
{
}

uint32_t JsPointerButtonEvent::button() const
{
    return m_parent.button();
}

void JsPointerButtonEvent::setButton(uint32_t value)
{
    m_parent.setButton(value);
}

bool JsPointerButtonEvent::state() const
{
    return m_parent.state();
}

void JsPointerButtonEvent::setState(bool value)
{
    m_parent.setState(value);
}

JsPointerMotionEvent::JsPointerMotionEvent()
    : m_parent({})
{
}

JsPointerMotionEvent::JsPointerMotionEvent(JsInputDevice *sender)
    : m_parent(sender->parent())
{
}

JsPointerMotionEvent::JsPointerMotionEvent(PointerMotionEvent parent)
    : m_parent(std::move(parent))
    , m_delta(JsPoint::wrap(parent.delta()))
    , m_deltaUnaccelerated(JsPoint::wrap(parent.deltaUnaccelerated()))
{
}

JsPoint JsPointerMotionEvent::delta() const
{
    return m_delta;
}

void JsPointerMotionEvent::setDelta(const JsPoint &value)
{
    m_delta.setX(value.x());
    m_delta.setY(value.y());
}

JsPoint JsPointerMotionEvent::deltaUnaccelerated() const
{
    return m_deltaUnaccelerated;
}

void JsPointerMotionEvent::setDeltaUnaccelerated(const JsPoint &value)
{
    m_deltaUnaccelerated.setX(value.x());
    m_deltaUnaccelerated.setY(value.y());
}

JsPointerFrameEvent::JsPointerFrameEvent(JsInputDevice *sender)
    : m_parent(sender->parent())
{
}

JsPointerFrameEvent::JsPointerFrameEvent(PointerFrameEvent parent)
    : m_parent(std::move(parent))
{
}

}