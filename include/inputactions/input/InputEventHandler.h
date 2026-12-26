#pragma once

#include <cstdint>
#include <inputactions/inputactions_export.h>

namespace InputActions
{

static const uint32_t INPUT_EVENT_HANDLER_DEFAULT_POSITION = 1;

class GestureHoldBeginEvent;
class GestureHoldEndEvent;
class GesturePinchBeginEvent;
class GesturePinchEndEvent;
class GesturePinchUpdateEvent;
class GestureSwipeBeginEvent;
class GestureSwipeEndEvent;
class GestureSwipeUpdateEvent;
class InputEvent;
class InputEventContext;
class KeyboardKeyEvent;
class PointerButtonEvent;
class PointerFrameEvent;
class PointerMotionAbsoluteEvent;
class PointerMotionEvent;
class PointerScrollContinuousEvent;
class PointerScrollFingerEvent;
class PointerScrollWheelEvent;

class INPUTACTIONS_EXPORT InputEventHandler
{
public:
    virtual ~InputEventHandler() = default;

    /**
     * Where to install the handler in the chain. Lower positions come first.
     */
    uint32_t position() const { return m_position; }

    /**
     * Generic method called for all events.
     * @returns Whether to call the specialized event method. Default: true
     */
    virtual bool event(InputEvent &event, InputEventContext &context) { return true; }

    virtual void gestureHoldBegin(GestureHoldBeginEvent &event, InputEventContext &context) {}
    virtual void gestureHoldEnd(GestureHoldEndEvent &event, InputEventContext &context) {}

    virtual void gesturePinchBegin(GesturePinchBeginEvent &event, InputEventContext &context) {}
    virtual void gesturePinchUpdate(GesturePinchUpdateEvent &event, InputEventContext &context) {}
    virtual void gesturePinchEnd(GesturePinchEndEvent &event, InputEventContext &context) {}

    virtual void gestureSwipeBegin(GestureSwipeBeginEvent &event, InputEventContext &context) {}
    virtual void gestureSwipeUpdate(GestureSwipeUpdateEvent &event, InputEventContext &context) {}
    virtual void gestureSwipeEnd(GestureSwipeEndEvent &event, InputEventContext &context) {}

    virtual void keyboardKey(KeyboardKeyEvent &event, InputEventContext &context) {}

    virtual void pointerButton(PointerButtonEvent &event, InputEventContext &context) {}
    virtual void pointerFrame(PointerFrameEvent &event, InputEventContext &context) {}
    virtual void pointerMotion(PointerMotionEvent &event, InputEventContext &context) {}
    virtual void pointerMotionAbsolute(PointerMotionAbsoluteEvent &event, InputEventContext &context) {}
    virtual void pointerScrollContinuous(PointerScrollContinuousEvent &event, InputEventContext &context) {}
    virtual void pointerScrollFinger(PointerScrollFingerEvent &event, InputEventContext &context) {}
    virtual void pointerScrollWheel(PointerScrollWheelEvent &event, InputEventContext &context) {}

protected:
    InputEventHandler() = default;

    void setPosition(uint32_t value) { m_position = value; }

private:
    uint32_t m_position = INPUT_EVENT_HANDLER_DEFAULT_POSITION;
};

}