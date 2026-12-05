#pragma once

#include <QJSValue>
#include <inputactions/input/InputEventHandler.h>

namespace Andromeda
{
class Engine;
}

namespace InputActions
{

class JsInputEventContext;
class JSKeyboardKeyEvent;
class JSPointerButtonEvent;
class JSPointerFrameEvent;

class JsInputEventHandler : public InputEventHandler
{
public:
    JsInputEventHandler(QJSValue object, Andromeda::Engine &engine);

    const QJSValue &object() const { return m_object; }

    void initialize();

    bool acceptsEvent(const InputEvent &event) override;

    void keyboardKey(const KeyboardKeyEvent &event, InputEventContext &context) override;
    void pointerButton(const PointerButtonEvent &event, InputEventContext &context) override;
    void pointerFrame(const PointerFrameEvent &event, InputEventContext &context) override;

private:
    QJSValue m_object;
    std::function<bool(const InputEvent &)> m_acceptsEventHandler;
    std::function<void(const JSKeyboardKeyEvent &, JsInputEventContext &)> m_keyboardKeyHandler;
    std::function<void(const JSPointerButtonEvent &, JsInputEventContext &)> m_pointerButtonHandler;
    std::function<void(const JSPointerFrameEvent &, JsInputEventContext &)> m_pointerFrameHandler;

    Andromeda::Engine &m_engine;
};

}