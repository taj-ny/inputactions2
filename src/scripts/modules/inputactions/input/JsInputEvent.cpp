#include <andromeda/Engine.h>
#include <inputactions/input/InputDevice.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputDevice.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputEvent.h>

namespace InputActions
{

JsInputDevice *JsInputEvent::sender() const
{
    return new JsInputDevice(wrappee().sender());
}

void JsInputEvent::setSender(JsInputDevice *sender)
{
    wrappee().setSender(sender->wrappee());
}

JsKeyboardKeyEvent::JsKeyboardKeyEvent()
    : m_wrappee({})
{
}

JsKeyboardKeyEvent::JsKeyboardKeyEvent(JsInputDevice *sender)
    : m_wrappee(sender->wrappee())
{
}

JsKeyboardKeyEvent::JsKeyboardKeyEvent(KeyboardKeyEvent wrappee)
    : m_wrappee(std::move(wrappee))
{
}

uint32_t JsKeyboardKeyEvent::key() const
{
    return m_wrappee.key();
}

void JsKeyboardKeyEvent::setKey(uint32_t value)
{
    m_wrappee.setKey(value);
}

bool JsKeyboardKeyEvent::state() const
{
    return m_wrappee.state();
}

void JsKeyboardKeyEvent::setState(bool value)
{
    m_wrappee.setState(value);
}

JsPointerButtonEvent::JsPointerButtonEvent()
    : m_wrappee({})
{
}

JsPointerButtonEvent::JsPointerButtonEvent(JsInputDevice *sender)
    : m_wrappee(sender->wrappee())
{
}

JsPointerButtonEvent::JsPointerButtonEvent(PointerButtonEvent wrappee)
    : m_wrappee(std::move(wrappee))
{
}

uint32_t JsPointerButtonEvent::button() const
{
    return m_wrappee.button();
}

void JsPointerButtonEvent::setButton(uint32_t value)
{
    m_wrappee.setButton(value);
}

bool JsPointerButtonEvent::state() const
{
    return m_wrappee.state();
}

void JsPointerButtonEvent::setState(bool value)
{
    m_wrappee.setState(value);
}

JsPointerMotionEvent::JsPointerMotionEvent()
    : m_wrappee({})
{
}

JsPointerMotionEvent::JsPointerMotionEvent(JsInputDevice *sender)
    : m_wrappee(sender->wrappee())
{
    setupPointWrappers();
}

JsPointerMotionEvent::JsPointerMotionEvent(PointerMotionEvent wrappee)
    : m_wrappee(std::move(wrappee))
{
    setupPointWrappers();
}

JsPointerMotionEvent::JsPointerMotionEvent(const JsPointerMotionEvent &other)
    : m_wrappee({})
{
    *this = other;
}

JsPointerMotionEvent::JsPointerMotionEvent(JsPointerMotionEvent &&other)
    : m_wrappee({})
{
    *this = other;
}

JsPoint JsPointerMotionEvent::delta() const
{
    return m_delta;
}

void JsPointerMotionEvent::setDelta(JsPoint value)
{
    m_delta.setX(value.x());
    m_delta.setY(value.y());
}

JsPoint JsPointerMotionEvent::deltaUnaccelerated() const
{
    return m_deltaUnaccelerated;
}

void JsPointerMotionEvent::setDeltaUnaccelerated(JsPoint value)
{
    m_deltaUnaccelerated.setX(value.x());
    m_deltaUnaccelerated.setY(value.y());
}

void JsPointerMotionEvent::setupPointWrappers()
{
    m_delta = JsPoint::wrap(m_wrappee.deltaRef());
    m_deltaUnaccelerated = JsPoint::wrap(m_wrappee.deltaUnacceleratedRef());
}

JsPointerMotionEvent &JsPointerMotionEvent::operator=(const JsPointerMotionEvent &other)
{
    m_wrappee = other.m_wrappee;
    setupPointWrappers();
    return *this;
}

JsPointerMotionEvent &JsPointerMotionEvent::operator=(JsPointerMotionEvent &&other)
{
    std::swap(m_wrappee, other.m_wrappee);
    std::swap(m_delta, other.m_delta);
    std::swap(m_deltaUnaccelerated, other.m_deltaUnaccelerated);
    return *this;
}

JsPointerFrameEvent::JsPointerFrameEvent()
    : m_wrappee({})
{
}

JsPointerFrameEvent::JsPointerFrameEvent(JsInputDevice *sender)
    : m_wrappee(sender->wrappee())
{
}

JsPointerFrameEvent::JsPointerFrameEvent(PointerFrameEvent wrappee)
    : m_wrappee(std::move(wrappee))
{
}

}