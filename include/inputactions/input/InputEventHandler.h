#pragma once

#include <cstdint>
#include <inputactions/inputactions_export.h>

namespace InputActions
{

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

    virtual bool acceptsEvent(const InputEvent &event) { return true; }
    virtual void event(const InputEvent &event, InputEventContext &context) {}

    virtual void keyboardKey(const KeyboardKeyEvent &event, InputEventContext &context) {}
    virtual void pointerButton(const PointerButtonEvent &event, InputEventContext &context) {}
    virtual void pointerFrame(const PointerFrameEvent &event, InputEventContext &context) {}
    virtual void pointerMotion(const PointerMotionEvent &event, InputEventContext &context) {}
    virtual void pointerScrollContinuous(const PointerScrollContinuousEvent &event, InputEventContext &context) {}
    virtual void pointerScrollFinger(const PointerScrollFingerEvent &event, InputEventContext &context) {}
    virtual void pointerScrollWheel(const PointerScrollWheelEvent &event, InputEventContext &context) {}

protected:
    InputEventHandler() = default;
};

}