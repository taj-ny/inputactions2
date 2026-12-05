#pragma once

#include <andromeda/Engine.h>
#include <inputactions/input/InputEvent.h>

namespace InputActions
{

class JsInputDevice;

class JsInputEvent
{
    Q_GADGET

    Q_PROPERTY(JsInputDevice *sender READ sender WRITE setSender)

public:
    JsInputDevice *sender() const;
    void setSender(JsInputDevice *value);

    virtual InputEvent &parent() = 0;
    virtual const InputEvent &parent() const = 0;

protected:
    JsInputEvent() = default;
};

class JSKeyboardKeyEvent : public JsInputEvent
{
    Q_GADGET

    Q_PROPERTY(uint32_t key READ key WRITE setKey)
    Q_PROPERTY(bool state READ state WRITE setState)

public:
    Q_INVOKABLE JSKeyboardKeyEvent(JsInputDevice *sender);
    JSKeyboardKeyEvent(KeyboardKeyEvent parent);

    uint32_t key() const;
    void setKey(uint32_t value);

    bool state() const;
    void setState(bool value);

    InputEvent &parent() override { return m_parent; }
    const InputEvent &parent() const override { return m_parent; }

private:
    KeyboardKeyEvent m_parent;
};

class JSPointerButtonEvent : public JsInputEvent
{
    Q_GADGET

    Q_PROPERTY(uint32_t button READ button WRITE setButton)
    Q_PROPERTY(bool state READ state WRITE setState)

public:
    Q_INVOKABLE JSPointerButtonEvent(JsInputDevice *sender);
    JSPointerButtonEvent(PointerButtonEvent parent);

    uint32_t button() const;
    void setButton(uint32_t value);

    bool state() const;
    void setState(bool value);

    InputEvent &parent() override { return m_parent; }
    const InputEvent &parent() const override { return m_parent; }

private:
    PointerButtonEvent m_parent;
};

class JSPointerFrameEvent : public JsInputEvent
{
    Q_GADGET

public:
    Q_INVOKABLE JSPointerFrameEvent(JsInputDevice *sender);
    JSPointerFrameEvent(PointerFrameEvent parent);

    InputEvent &parent() override { return m_parent; }
    const InputEvent &parent() const override { return m_parent; }

private:
    PointerFrameEvent m_parent;
};

}