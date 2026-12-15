#pragma once

#include <andromeda/Engine.h>
#include <inputactions/input/InputEvent.h>
#include <inputactions/inputactions_export.h>
#include <inputactions/scripts/modules/inputactions/JsPoint.h>
#include <optional>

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

    virtual InputEvent &wrappee() = 0;
    virtual const InputEvent &wrappee() const = 0;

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
    JsKeyboardKeyEvent() = default;

    Q_INVOKABLE JsKeyboardKeyEvent(JsInputDevice *sender);
    JsKeyboardKeyEvent(KeyboardKeyEvent wrappee);

    uint32_t key() const;
    void setKey(uint32_t value);

    bool state() const;
    void setState(bool value);

    InputEvent &wrappee() override { return *m_wrappee; }
    const InputEvent &wrappee() const override { return *m_wrappee; }

private:
    std::optional<KeyboardKeyEvent> m_wrappee;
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
    JsPointerButtonEvent() = default;

    Q_INVOKABLE JsPointerButtonEvent(JsInputDevice *sender);
    JsPointerButtonEvent(PointerButtonEvent wrappee);

    uint32_t button() const;
    void setButton(uint32_t value);

    bool state() const;
    void setState(bool value);

    InputEvent &wrappee() override { return *m_wrappee; }
    const InputEvent &wrappee() const override { return *m_wrappee; }

private:
    std::optional<PointerButtonEvent> m_wrappee;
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
    JsPointerMotionEvent() = default;

    Q_INVOKABLE JsPointerMotionEvent(JsInputDevice *sender);
    JsPointerMotionEvent(PointerMotionEvent wrappee);

    JsPointerMotionEvent(const JsPointerMotionEvent &);
    JsPointerMotionEvent(JsPointerMotionEvent &&);

    JsPoint delta() const;
    void setDelta(JsPoint value);

    JsPoint deltaUnaccelerated() const;
    void setDeltaUnaccelerated(JsPoint value);

    InputEvent &wrappee() override { return *m_wrappee; }
    const InputEvent &wrappee() const override { return *m_wrappee; }

    JsPointerMotionEvent &operator=(const JsPointerMotionEvent &);
    JsPointerMotionEvent &operator=(JsPointerMotionEvent &&);

private:
    void setupPointWrappers();

    std::optional<PointerMotionEvent> m_wrappee;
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
    JsPointerFrameEvent() = default;

    Q_INVOKABLE JsPointerFrameEvent(JsInputDevice *sender);
    JsPointerFrameEvent(PointerFrameEvent wrappee);

    InputEvent &wrappee() override { return *m_wrappee; }
    const InputEvent &wrappee() const override { return *m_wrappee; }

private:
    std::optional<PointerFrameEvent> m_wrappee;
};

}

Q_DECLARE_METATYPE(InputActions::JsPointerMotionEvent)