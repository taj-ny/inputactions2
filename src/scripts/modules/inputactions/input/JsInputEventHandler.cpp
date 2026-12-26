#include <andromeda/Engine.h>
#include <inputactions/input/InputEvent.h>
#include <inputactions/input/InputEventContext.h>
#include <inputactions/scripts/modules/inputactions/input/JsInput.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputEvent.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputEventContext.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputEventHandler.h>

namespace InputActions
{

JsInputEventHandler::JsInputEventHandler(QJSValue object, JsInput &input, Andromeda::Engine &engine)
    : m_object(std::move(object))
    , m_input(input)
    , m_engine(engine)
{
    setPosition(m_object.property("position").toUInt());
}

#define EVENT_HANDLER(method, type)                                                                                                        \
    void JsInputEventHandler::method(type &event, InputEventContext &context)                                                              \
    {                                                                                                                                      \
        auto genericHandler = m_object.property("event");                                                                                  \
        auto specializedHandler = m_object.property(#method);                                                                              \
                                                                                                                                           \
        if (genericHandler.isUndefined() && specializedHandler.isUndefined()) {                                                            \
            return;                                                                                                                        \
        }                                                                                                                                  \
                                                                                                                                           \
        Andromeda::CopyOnDeleteRefRoot<type> eventHolder(event);                                                                           \
        Andromeda::CopyOnDeleteRefRoot<InputEventContext> contextHolder(context);                                                          \
                                                                                                                                           \
        auto jsEvent = m_engine.metaQObject<Js##type>().createJsInstance(eventHolder, m_input.wrapperForDevice(event.sender()), m_engine); \
        auto jsContext = m_engine.metaQObject<JsInputEventContext>().createJsInstance(contextHolder, m_engine);                            \
                                                                                                                                           \
        auto callSpecializedHandler = true;                                                                                                \
        if (!genericHandler.isUndefined()) {                                                                                               \
            const auto result = m_engine.catchCallWithInstance(genericHandler, m_object, {jsEvent, jsContext});                            \
            callSpecializedHandler = !result.isError() && result.toBool();                                                                 \
        }                                                                                                                                  \
        if (callSpecializedHandler) {                                                                                                      \
            m_engine.catchCallWithInstance(specializedHandler, m_object, {jsEvent, jsContext});                                            \
        }                                                                                                                                  \
    }

EVENT_HANDLER(gestureHoldBegin, GestureHoldBeginEvent)
EVENT_HANDLER(gestureHoldEnd, GestureHoldEndEvent)
EVENT_HANDLER(gesturePinchBegin, GesturePinchBeginEvent)
EVENT_HANDLER(gesturePinchUpdate, GesturePinchUpdateEvent)
EVENT_HANDLER(gesturePinchEnd, GesturePinchEndEvent)
EVENT_HANDLER(gestureSwipeBegin, GestureSwipeBeginEvent)
EVENT_HANDLER(gestureSwipeUpdate, GestureSwipeUpdateEvent)
EVENT_HANDLER(gestureSwipeEnd, GestureSwipeEndEvent)
EVENT_HANDLER(keyboardKey, KeyboardKeyEvent)
EVENT_HANDLER(pointerButton, PointerButtonEvent)
EVENT_HANDLER(pointerFrame, PointerFrameEvent)
EVENT_HANDLER(pointerMotion, PointerMotionEvent)
EVENT_HANDLER(pointerMotionAbsolute, PointerMotionAbsoluteEvent)
EVENT_HANDLER(pointerScrollContinuous, PointerScrollContinuousEvent)
EVENT_HANDLER(pointerScrollFinger, PointerScrollFingerEvent)
EVENT_HANDLER(pointerScrollWheel, PointerScrollWheelEvent)
}