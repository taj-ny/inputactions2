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

    bool acceptsEvent(const InputEvent &event) override;

    void gestureHoldBegin(const GestureHoldBeginEvent &event, InputEventContext &context) override;
    void gestureHoldEnd(const GestureHoldEndEvent &event, InputEventContext &context) override;

    void gestureSwipeBegin(const GestureSwipeBeginEvent &event, InputEventContext &context) override;
    void gestureSwipeUpdate(const GestureSwipeUpdateEvent &event, InputEventContext &context) override;
    void gestureSwipeEnd(const GestureSwipeEndEvent &event, InputEventContext &context) override;

    void keyboardKey(const KeyboardKeyEvent &event, InputEventContext &context) override;

    void pointerButton(const PointerButtonEvent &event, InputEventContext &context) override;
    void pointerFrame(const PointerFrameEvent &event, InputEventContext &context) override;
    void pointerMotion(const PointerMotionEvent &event, InputEventContext &context) override;
    void pointerScrollContinuous(const PointerScrollContinuousEvent &event, InputEventContext &context) override;
    void pointerScrollFinger(const PointerScrollFingerEvent &event, InputEventContext &context) override;
    void pointerScrollWheel(const PointerScrollWheelEvent &event, InputEventContext &context) override;

private:
    QJSValue m_object;
    std::function<bool(const InputEvent &)> m_acceptsEventHandler;
    std::function<void(const JsGestureHoldBeginEvent &, JsInputEventContext &)> m_gestureHoldBegin;
    std::function<void(const JsGestureHoldEndEvent &, JsInputEventContext &)> m_gestureHoldEnd;
    std::function<void(const JsGestureSwipeBeginEvent &, JsInputEventContext &)> m_gestureSwipeBegin;
    std::function<void(const JsGestureSwipeUpdateEvent &, JsInputEventContext &)> m_gestureSwipeUpdate;
    std::function<void(const JsGestureSwipeEndEvent &, JsInputEventContext &)> m_gestureSwipeEnd;
    std::function<void(const JsKeyboardKeyEvent &, JsInputEventContext &)> m_keyboardKeyHandler;
    std::function<void(const JsPointerButtonEvent &, JsInputEventContext &)> m_pointerButtonHandler;
    std::function<void(const JsPointerFrameEvent &, JsInputEventContext &)> m_pointerFrameHandler;
    std::function<void(const JsPointerMotionEvent &, JsInputEventContext &)> m_pointerMotionHandler;
    std::function<void(const JsPointerScrollContinuousEvent &, JsInputEventContext &)> m_pointerScrollContinuousHandler;
    std::function<void(const JsPointerScrollFingerEvent &, JsInputEventContext &)> m_pointerScrollFingerHandler;
    std::function<void(const JsPointerScrollWheelEvent &, JsInputEventContext &)> m_pointerScrollWheelHandler;

    JsInput &m_input;
    Andromeda::Engine &m_engine;
};

}