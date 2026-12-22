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

void JsInputEventHandler::initialize()
{
    if (const auto acceptsEventFunc = m_object.property("acceptsEvent"); acceptsEventFunc.isCallable()) {
        m_acceptsEventHandler = [this, acceptsEventFunc = std::move(acceptsEventFunc)](const auto &event) {
            return m_engine.catchCallWithInstance(acceptsEventFunc, m_object, {m_engine.qtEngine().toScriptValue(event)}).toBool();
        };
    }

    const auto setupHandler = [this](auto &handler, const QString &name) {
        if (const auto handlerFunc = m_object.property(name); handlerFunc.isCallable()) {
            handler = [this, handlerFunc = std::move(handlerFunc)](const auto &event, auto &context) {
                m_engine.catchCallWithInstance(handlerFunc, m_object, {m_engine.qtEngine().toScriptValue(event), m_engine.qtEngine().newQObject(&context)});
            };
        }
    };
    setupHandler(m_gestureHoldBegin, "gestureHoldBegin");
    setupHandler(m_gestureHoldEnd, "gestureHoldEnd");
    setupHandler(m_gestureSwipeBegin, "gestureSwipeBegin");
    setupHandler(m_gestureSwipeUpdate, "gestureSwipeUpdate");
    setupHandler(m_gestureSwipeEnd, "gestureSwipeEnd");
    setupHandler(m_keyboardKeyHandler, "keyboardKey");
    setupHandler(m_pointerButtonHandler, "pointerButton");
    setupHandler(m_pointerFrameHandler, "pointerFrame");
    setupHandler(m_pointerMotionHandler, "pointerMotion");
    setupHandler(m_pointerScrollContinuousHandler, "pointerScrollContinuous");
    setupHandler(m_pointerScrollFingerHandler, "pointerScrollFinger");
    setupHandler(m_pointerScrollWheelHandler, "pointerScrollWheel");
}

bool JsInputEventHandler::acceptsEvent(const InputEvent &event)
{
    if (!m_acceptsEventHandler) {
        return true;
    }

    return m_acceptsEventHandler(event);
}

template<typename THandler, typename TEvent>
void processEvent(Andromeda::Engine &engine, const THandler &handler, const TEvent &event, InputEventContext &context)
{
    auto *jsContext = new JsInputEventContext(context, engine);
    handler(event, *jsContext);
    jsContext->invalidate();
}

void JsInputEventHandler::gestureHoldBegin(const GestureHoldBeginEvent &event, InputEventContext &context)
{
    if (!m_gestureHoldBegin) {
        return;
    }
    processEvent(m_engine, m_gestureHoldBegin, JsGestureHoldBeginEvent(event, m_input.wrapperForDevice(event.sender()), m_engine), context);
}

void JsInputEventHandler::gestureHoldEnd(const GestureHoldEndEvent &event, InputEventContext &context)
{
    if (!m_gestureHoldEnd) {
        return;
    }
    processEvent(m_engine, m_gestureHoldEnd, JsGestureHoldEndEvent(event, m_input.wrapperForDevice(event.sender()), m_engine), context);
}

void JsInputEventHandler::gestureSwipeBegin(const GestureSwipeBeginEvent &event, InputEventContext &context)
{
    if (!m_gestureSwipeBegin) {
        return;
    }
    processEvent(m_engine, m_gestureSwipeBegin, JsGestureSwipeBeginEvent(event, m_input.wrapperForDevice(event.sender()), m_engine), context);
}

void JsInputEventHandler::gestureSwipeUpdate(const GestureSwipeUpdateEvent &event, InputEventContext &context)
{
    if (!m_gestureSwipeUpdate) {
        return;
    }
    processEvent(m_engine, m_gestureSwipeUpdate, JsGestureSwipeUpdateEvent(event, m_input.wrapperForDevice(event.sender()), m_engine), context);
}

void JsInputEventHandler::gestureSwipeEnd(const GestureSwipeEndEvent &event, InputEventContext &context)
{
    if (!m_gestureSwipeEnd) {
        return;
    }
    processEvent(m_engine, m_gestureSwipeEnd, JsGestureSwipeEndEvent(event, m_input.wrapperForDevice(event.sender()), m_engine), context);
}

void JsInputEventHandler::keyboardKey(const KeyboardKeyEvent &event, InputEventContext &context)
{
    if (!m_keyboardKeyHandler) {
        return;
    }
    processEvent(m_engine, m_keyboardKeyHandler, JsKeyboardKeyEvent(event, m_input.wrapperForDevice(event.sender()), m_engine), context);
}

void JsInputEventHandler::pointerButton(const PointerButtonEvent &event, InputEventContext &context)
{
    if (!m_pointerButtonHandler) {
        return;
    }
    processEvent(m_engine, m_pointerButtonHandler, JsPointerButtonEvent(event, m_input.wrapperForDevice(event.sender()), m_engine), context);
}

void JsInputEventHandler::pointerFrame(const PointerFrameEvent &event, InputEventContext &context)
{
    if (!m_pointerFrameHandler) {
        return;
    }
    processEvent(m_engine, m_pointerFrameHandler, JsPointerFrameEvent(event, m_input.wrapperForDevice(event.sender()), m_engine), context);
}

void JsInputEventHandler::pointerMotion(const PointerMotionEvent &event, InputEventContext &context)
{
    if (!m_pointerMotionHandler) {
        return;
    }
    processEvent(m_engine, m_pointerMotionHandler, JsPointerMotionEvent(event, m_input.wrapperForDevice(event.sender()), m_engine), context);
}

void JsInputEventHandler::pointerScrollContinuous(const PointerScrollContinuousEvent &event, InputEventContext &context)
{
    if (!m_pointerScrollContinuousHandler) {
        return;
    }
    processEvent(m_engine,
                 m_pointerScrollContinuousHandler,
                 JsPointerScrollContinuousEvent(event, m_input.wrapperForDevice(event.sender()), m_engine),
                 context);
}

void JsInputEventHandler::pointerScrollFinger(const PointerScrollFingerEvent &event, InputEventContext &context)
{
    if (!m_pointerScrollFingerHandler) {
        return;
    }
    processEvent(m_engine, m_pointerScrollFingerHandler, JsPointerScrollFingerEvent(event, m_input.wrapperForDevice(event.sender()), m_engine), context);
}

void JsInputEventHandler::pointerScrollWheel(const PointerScrollWheelEvent &event, InputEventContext &context)
{
    if (!m_pointerScrollWheelHandler) {
        return;
    }
    processEvent(m_engine, m_pointerScrollWheelHandler, JsPointerScrollWheelEvent(event, m_input.wrapperForDevice(event.sender()), m_engine), context);
}

}