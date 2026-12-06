#pragma once

#include <andromeda/Engine.h>
#include <inputactions/input/InputEvent.h>
#include <inputactions/inputactions_export.h>
#include <inputactions/scripts/modules/inputactions/JsPoint.h>

namespace Andromeda
{
class Engine;
}

namespace InputActions
{

class JsInputDevice;

class INPUTACTIONS_EXPORT JsInputEvent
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

class INPUTACTIONS_EXPORT JsKeyboardKeyEvent : public JsInputEvent
{
    Q_GADGET

    Q_PROPERTY(uint32_t key READ key WRITE setKey)
    Q_PROPERTY(bool state READ state WRITE setState)

public:
    /**
     * For QVariant only. Creates an invalid object.
     */
    JsKeyboardKeyEvent();

    Q_INVOKABLE JsKeyboardKeyEvent(JsInputDevice *sender);
    JsKeyboardKeyEvent(KeyboardKeyEvent parent);

    uint32_t key() const;
    void setKey(uint32_t value);

    bool state() const;
    void setState(bool value);

    InputEvent &parent() override { return m_parent; }
    const InputEvent &parent() const override { return m_parent; }

private:
    KeyboardKeyEvent m_parent;
};

class INPUTACTIONS_EXPORT JsPointerButtonEvent : public JsInputEvent
{
    Q_GADGET

    Q_PROPERTY(uint32_t button READ button WRITE setButton)
    Q_PROPERTY(bool state READ state WRITE setState)

public:
    /**
     * For QVariant only. Creates an invalid object.
     */
    JsPointerButtonEvent();

    Q_INVOKABLE JsPointerButtonEvent(JsInputDevice *sender);
    JsPointerButtonEvent(PointerButtonEvent parent);

    uint32_t button() const;
    void setButton(uint32_t value);

    bool state() const;
    void setState(bool value);

    InputEvent &parent() override { return m_parent; }
    const InputEvent &parent() const override { return m_parent; }

private:
    PointerButtonEvent m_parent;
};

class INPUTACTIONS_EXPORT JsPointerMotionEvent : public JsInputEvent
{
    Q_GADGET

    Q_PROPERTY(JsPoint delta READ delta WRITE setDelta)
    Q_PROPERTY(JsPoint deltaUnaccelerated READ deltaUnaccelerated WRITE setDeltaUnaccelerated)

public:
    /**
     * For QVariant only. Creates an invalid object.
     */
    JsPointerMotionEvent();

    Q_INVOKABLE JsPointerMotionEvent(JsInputDevice *sender);
    JsPointerMotionEvent(PointerMotionEvent parent);

    JsPointerMotionEvent(const JsPointerMotionEvent &);
    JsPointerMotionEvent(JsPointerMotionEvent &&);

    JsPoint delta() const;
    void setDelta(JsPoint value);

    JsPoint deltaUnaccelerated() const;
    void setDeltaUnaccelerated(JsPoint value);

    InputEvent &parent() override { return m_parent; }
    const InputEvent &parent() const override { return m_parent; }

    JsPointerMotionEvent &operator=(const JsPointerMotionEvent &);
    JsPointerMotionEvent &operator=(JsPointerMotionEvent &&);

private:
    void setupPointWrappers();

    PointerMotionEvent m_parent;
    JsPoint m_delta;
    JsPoint m_deltaUnaccelerated;
};

class INPUTACTIONS_EXPORT JsPointerFrameEvent : public JsInputEvent
{
    Q_GADGET

public:
    /**
     * For QVariant only. Creates an invalid object.
     */
    JsPointerFrameEvent();

    Q_INVOKABLE JsPointerFrameEvent(JsInputDevice *sender);
    JsPointerFrameEvent(PointerFrameEvent parent);

    InputEvent &parent() override { return m_parent; }
    const InputEvent &parent() const override { return m_parent; }

private:
    PointerFrameEvent m_parent;
};

}

Q_DECLARE_METATYPE(InputActions::JsPointerMotionEvent)