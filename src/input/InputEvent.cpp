#include <inputactions/input/InputEvent.h>

namespace InputActions
{

InputEvent::InputEvent(InputDevice &sender)
    : m_sender(&sender)
{
}

InputDevice &InputEvent::sender() const
{
    return *m_sender;
}

GestureHoldBeginEvent::GestureHoldBeginEvent(InputDevice &sender)
    : InputEvent(sender)
{
}

GestureHoldEndEvent::GestureHoldEndEvent(InputDevice &sender)
    : InputEvent(sender)
{
}

GesturePinchBeginEvent::GesturePinchBeginEvent(InputDevice &sender)
    : InputEvent(sender)
{
}

GesturePinchUpdateEvent::GesturePinchUpdateEvent(InputDevice &sender)
    : InputEvent(sender)
{
}

GesturePinchEndEvent::GesturePinchEndEvent(InputDevice &sender)
    : InputEvent(sender)
{
}

GestureSwipeBeginEvent::GestureSwipeBeginEvent(InputDevice &sender)
    : InputEvent(sender)
{
}

GestureSwipeUpdateEvent::GestureSwipeUpdateEvent(InputDevice &sender)
    : InputEvent(sender)
{
}

GestureSwipeEndEvent::GestureSwipeEndEvent(InputDevice &sender)
    : InputEvent(sender)
{
}

KeyboardKeyEvent::KeyboardKeyEvent(InputDevice &sender)
    : InputEvent(sender)
{
}

PointerButtonEvent::PointerButtonEvent(InputDevice &sender)
    : InputEvent(sender)
{
}

PointerMotionAbsoluteEvent::PointerMotionAbsoluteEvent(InputDevice &sender)
    : InputEvent(sender)
{
}

PointerMotionEvent::PointerMotionEvent(InputDevice &sender)
    : InputEvent(sender)
{
}

PointerFrameEvent::PointerFrameEvent(InputDevice &sender)
    : InputEvent(sender)
{
}

PointerScrollContinuousEvent::PointerScrollContinuousEvent(InputDevice &sender)
    : InputEvent(sender)
{
}

PointerScrollFingerEvent::PointerScrollFingerEvent(InputDevice &sender)
    : InputEvent(sender)
{
}

PointerScrollWheelEvent::PointerScrollWheelEvent(InputDevice &sender)
    : InputEvent(sender)
{
}

}