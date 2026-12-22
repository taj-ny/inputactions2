#pragma once

#include <cstdint>
#include <inputactions/inputactions_export.h>

namespace InputActions
{

static const uint32_t INPUT_EVENT_HANDLER_DEFAULT_POSITION = 1;

class GestureHoldBeginEvent;
class GestureHoldEndEvent;
class GestureSwipeBeginEvent;
class GestureSwipeEndEvent;
class GestureSwipeUpdateEvent;
class InputEvent;
class InputEventContext;
class KeyboardKeyEvent;
class PointerButtonEvent;
class PointerFrameEvent;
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

    virtual bool acceptsEvent(const InputEvent &event) { return true; }
    virtual void event(const InputEvent &event, InputEventContext &context) {}

    virtual void gestureHoldBegin(const GestureHoldBeginEvent &event, InputEventContext &context) {}
    virtual void gestureHoldEnd(const GestureHoldEndEvent &event, InputEventContext &context) {}

    virtual void gestureSwipeBegin(const GestureSwipeBeginEvent &event, InputEventContext &context) {}
    virtual void gestureSwipeUpdate(const GestureSwipeUpdateEvent &event, InputEventContext &context) {}
    virtual void gestureSwipeEnd(const GestureSwipeEndEvent &event, InputEventContext &context) {}

    virtual void keyboardKey(const KeyboardKeyEvent &event, InputEventContext &context) {}

    virtual void pointerButton(const PointerButtonEvent &event, InputEventContext &context) {}
    virtual void pointerFrame(const PointerFrameEvent &event, InputEventContext &context) {}
    virtual void pointerMotion(const PointerMotionEvent &event, InputEventContext &context) {}
    virtual void pointerScrollContinuous(const PointerScrollContinuousEvent &event, InputEventContext &context) {}
    virtual void pointerScrollFinger(const PointerScrollFingerEvent &event, InputEventContext &context) {}
    virtual void pointerScrollWheel(const PointerScrollWheelEvent &event, InputEventContext &context) {}

protected:
    InputEventHandler() = default;

    void setPosition(uint32_t value) { m_position = value; }

private:
    uint32_t m_position = INPUT_EVENT_HANDLER_DEFAULT_POSITION;
};

}