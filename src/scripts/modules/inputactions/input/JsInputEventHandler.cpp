#include "JsInputEventHandler.h"
#include "JsInputEvent.h"
#include "JsInputEventContext.h"
#include <andromeda/Engine.h>
#include <inputactions/input/InputEvent.h>
#include <inputactions/input/InputEventContext.h>

namespace InputActions
{

JsInputEventHandler::JsInputEventHandler(QJSValue object, Andromeda::Engine &engine)
    : m_object(std::move(object))
    , m_engine(engine)
{
}

void JsInputEventHandler::initialize()
{
    if (const auto acceptsEventFunc = m_object.property("acceptsEvent"); acceptsEventFunc.isCallable()) {
        m_acceptsEventHandler = [this, acceptsEventFunc = std::move(acceptsEventFunc)](const auto &event) {
            return m_engine.call(acceptsEventFunc, {m_engine.qtEngine().toScriptValue(event)}).toBool();
        };
    }

    const auto setupHandler = [this](auto &handler, const QString &name) {
        if (const auto handlerFunc = m_object.property(name); handlerFunc.isCallable()) {
            handler = [this, handlerFunc = std::move(handlerFunc)](const auto &event, auto &context) {
                m_engine.call(handlerFunc, {m_engine.qtEngine().toScriptValue(event), m_engine.qtEngine().newQObject(&context)});
            };
        }
    };
    setupHandler(m_keyboardKeyHandler, "keyboardKey");
    setupHandler(m_pointerButtonHandler, "pointerButton");
    setupHandler(m_pointerFrameHandler, "pointerFrame");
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

void JsInputEventHandler::keyboardKey(const KeyboardKeyEvent &event, InputEventContext &context)
{
    if (!m_keyboardKeyHandler) {
        return;
    }
    processEvent(m_engine, m_keyboardKeyHandler, JSKeyboardKeyEvent(event), context);
}

void JsInputEventHandler::pointerButton(const PointerButtonEvent &event, InputEventContext &context)
{
    if (!m_pointerButtonHandler) {
        return;
    }
    processEvent(m_engine, m_pointerButtonHandler, JSPointerButtonEvent(event), context);
}

void JsInputEventHandler::pointerFrame(const PointerFrameEvent &event, InputEventContext &context)
{
    if (!m_pointerFrameHandler) {
        return;
    }
    processEvent(m_engine, m_pointerFrameHandler, JSPointerFrameEvent(event), context);
}

}