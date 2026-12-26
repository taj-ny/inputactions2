#pragma once

#include <QJSValue>
#include <inputactions/input/InputEventHandler.h>
#include <inputactions/inputactions_export.h>

namespace Andromeda
{
class Engine;
}

namespace InputActions
{

class JsGestureHoldBeginEvent;
class JsGestureHoldEndEvent;
class JsGestureSwipeBeginEvent;
class JsGestureSwipeUpdateEvent;
class JsGestureSwipeEndEvent;
class JsInput;
class JsInputEvent;
class JsInputEventContext;
class JsKeyboardKeyEvent;
class JsPointerButtonEvent;
class JsPointerFrameEvent;
class JsPointerMotionEvent;
class JsPointerScrollContinuousEvent;
class JsPointerScrollFingerEvent;
class JsPointerScrollWheelEvent;

class INPUTACTIONS_EXPORT JsInputEventHandler : public InputEventHandler
{
public:
    JsInputEventHandler(QJSValue object, JsInput &input, Andromeda::Engine &engine);

    QJSValue object() const { return m_object; }

    void initialize();

    void gestureHoldBegin(GestureHoldBeginEvent &event, InputEventContext &context) override;
    void gestureHoldEnd(GestureHoldEndEvent &event, InputEventContext &context) override;

    void gesturePinchBegin(GesturePinchBeginEvent &event, InputEventContext &context) override;
    void gesturePinchUpdate(GesturePinchUpdateEvent &event, InputEventContext &context) override;
    void gesturePinchEnd(GesturePinchEndEvent &event, InputEventContext &context) override;

    void gestureSwipeBegin(GestureSwipeBeginEvent &event, InputEventContext &context) override;
    void gestureSwipeUpdate(GestureSwipeUpdateEvent &event, InputEventContext &context) override;
    void gestureSwipeEnd(GestureSwipeEndEvent &event, InputEventContext &context) override;

    void keyboardKey(KeyboardKeyEvent &event, InputEventContext &context) override;

    void pointerButton(PointerButtonEvent &event, InputEventContext &context) override;
    void pointerFrame(PointerFrameEvent &event, InputEventContext &context) override;
    void pointerMotion(PointerMotionEvent &event, InputEventContext &context) override;
    void pointerMotionAbsolute(PointerMotionAbsoluteEvent &event, InputEventContext &context) override;
    void pointerScrollContinuous(PointerScrollContinuousEvent &event, InputEventContext &context) override;
    void pointerScrollFinger(PointerScrollFingerEvent &event, InputEventContext &context) override;
    void pointerScrollWheel(PointerScrollWheelEvent &event, InputEventContext &context) override;

private:
    QJSValue m_object;

    JsInput &m_input;
    Andromeda::Engine &m_engine;
};

}