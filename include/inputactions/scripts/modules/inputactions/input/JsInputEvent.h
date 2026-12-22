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

    Q_PROPERTY(QJSValue sender READ sender WRITE setSender)

public:
    QJSValue sender() const;
    void setSender(QJSValue value);

    virtual InputEvent &wrappee() = 0;
    virtual const InputEvent &wrappee() const = 0;

protected:
    JsInputEvent(JsInputDevice *sender, Andromeda::Engine *engine);

private:
    JsInputDevice *m_sender;
    Andromeda::Engine *m_engine;
};

class INPUTACTIONS_EXPORT JsGestureHoldBeginEvent : public JsInputEvent
{
    Q_GADGET

    Q_PROPERTY(uint32_t fingerCount READ fingerCount WRITE setFingerCount)

public:
    /**
     * For QVariant only. Creates an invalid object.
     */
    JsGestureHoldBeginEvent();

    Q_INVOKABLE JsGestureHoldBeginEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsGestureHoldBeginEvent(GestureHoldBeginEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    uint32_t fingerCount() const;
    void setFingerCount(uint32_t value);

    InputEvent &wrappee() override { return *m_wrappee; }
    const InputEvent &wrappee() const override { return *m_wrappee; }

private:
    std::optional<GestureHoldBeginEvent> m_wrappee;
};

class INPUTACTIONS_EXPORT JsGestureHoldEndEvent : public JsInputEvent
{
    Q_GADGET

    Q_PROPERTY(bool cancelled READ cancelled WRITE setCancelled)

public:
    /**
     * For QVariant only. Creates an invalid object.
     */
    JsGestureHoldEndEvent();

    Q_INVOKABLE JsGestureHoldEndEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsGestureHoldEndEvent(GestureHoldEndEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    bool cancelled() const;
    void setCancelled(bool value);

    InputEvent &wrappee() override { return *m_wrappee; }
    const InputEvent &wrappee() const override { return *m_wrappee; }

private:
    std::optional<GestureHoldEndEvent> m_wrappee;
};

class INPUTACTIONS_EXPORT JsGestureSwipeBeginEvent : public JsInputEvent
{
    Q_GADGET

    Q_PROPERTY(uint32_t fingerCount READ fingerCount WRITE setFingerCount)

public:
    /**
     * For QVariant only. Creates an invalid object.
     */
    JsGestureSwipeBeginEvent();

    Q_INVOKABLE JsGestureSwipeBeginEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsGestureSwipeBeginEvent(GestureSwipeBeginEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    uint32_t fingerCount() const;
    void setFingerCount(uint32_t value);

    InputEvent &wrappee() override { return *m_wrappee; }
    const InputEvent &wrappee() const override { return *m_wrappee; }

private:
    std::optional<GestureSwipeBeginEvent> m_wrappee;
};

class INPUTACTIONS_EXPORT JsGestureSwipeUpdateEvent : public JsInputEvent
{
    Q_GADGET

    Q_PROPERTY(JsPoint delta READ delta WRITE setDelta)
    Q_PROPERTY(JsPoint deltaUnaccelerated READ deltaUnaccelerated WRITE setDeltaUnaccelerated)

public:
    /**
     * For QVariant only. Creates an invalid object.
     */
    JsGestureSwipeUpdateEvent();

    Q_INVOKABLE JsGestureSwipeUpdateEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsGestureSwipeUpdateEvent(GestureSwipeUpdateEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    JsGestureSwipeUpdateEvent(const JsGestureSwipeUpdateEvent &);

    JsPoint delta() const;
    void setDelta(JsPoint value);

    JsPoint deltaUnaccelerated() const;
    void setDeltaUnaccelerated(JsPoint value);

    InputEvent &wrappee() override { return *m_wrappee; }
    const InputEvent &wrappee() const override { return *m_wrappee; }

    JsGestureSwipeUpdateEvent &operator=(const JsGestureSwipeUpdateEvent &);

private:
    void setupPointWrappers();

    std::optional<GestureSwipeUpdateEvent> m_wrappee;
    JsPoint m_delta;
    JsPoint m_deltaUnaccelerated;
};

class INPUTACTIONS_EXPORT JsGestureSwipeEndEvent : public JsInputEvent
{
    Q_GADGET

    Q_PROPERTY(bool cancelled READ cancelled WRITE setCancelled)

public:
    /**
     * For QVariant only. Creates an invalid object.
     */
    JsGestureSwipeEndEvent();

    Q_INVOKABLE JsGestureSwipeEndEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsGestureSwipeEndEvent(GestureSwipeEndEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    bool cancelled() const;
    void setCancelled(bool value);

    InputEvent &wrappee() override { return *m_wrappee; }
    const InputEvent &wrappee() const override { return *m_wrappee; }

private:
    std::optional<GestureSwipeEndEvent> m_wrappee;
};

class INPUTACTIONS_EXPORT JsKeyboardKeyEvent : public JsInputEvent
{
    Q_GADGET

    Q_PROPERTY(uint32_t key READ key WRITE setKey)
    Q_PROPERTY(KeyboardKeyState state READ state WRITE setState)

public:
    /**
     * For QVariant only. Creates an invalid object.
     */
    JsKeyboardKeyEvent();

    Q_INVOKABLE JsKeyboardKeyEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsKeyboardKeyEvent(KeyboardKeyEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    uint32_t key() const;
    void setKey(uint32_t value);

    KeyboardKeyState state() const;
    void setState(KeyboardKeyState value);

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
    JsPointerButtonEvent();

    Q_INVOKABLE JsPointerButtonEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsPointerButtonEvent(PointerButtonEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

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
    JsPointerMotionEvent();

    Q_INVOKABLE JsPointerMotionEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsPointerMotionEvent(PointerMotionEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    JsPointerMotionEvent(const JsPointerMotionEvent &);

    JsPoint delta() const;
    void setDelta(JsPoint value);

    JsPoint deltaUnaccelerated() const;
    void setDeltaUnaccelerated(JsPoint value);

    InputEvent &wrappee() override { return *m_wrappee; }
    const InputEvent &wrappee() const override { return *m_wrappee; }

    JsPointerMotionEvent &operator=(const JsPointerMotionEvent &);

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
    JsPointerFrameEvent();

    Q_INVOKABLE JsPointerFrameEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsPointerFrameEvent(PointerFrameEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    InputEvent &wrappee() override { return *m_wrappee; }
    const InputEvent &wrappee() const override { return *m_wrappee; }

private:
    std::optional<PointerFrameEvent> m_wrappee;
};

class INPUTACTIONS_EXPORT JsPointerScrollContinuousEvent : public JsInputEvent
{
    Q_GADGET

    Q_PROPERTY(JsPoint delta READ delta WRITE setDelta)

public:
    /**
     * For QVariant only. Creates an invalid object.
     */
    JsPointerScrollContinuousEvent();

    Q_INVOKABLE JsPointerScrollContinuousEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsPointerScrollContinuousEvent(PointerScrollContinuousEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    JsPointerScrollContinuousEvent(const JsPointerScrollContinuousEvent &);

    JsPoint delta() const;
    void setDelta(JsPoint value);

    InputEvent &wrappee() override { return *m_wrappee; }
    const InputEvent &wrappee() const override { return *m_wrappee; }

    JsPointerScrollContinuousEvent &operator=(const JsPointerScrollContinuousEvent &);

private:
    void setupPointWrappers();

    std::optional<PointerScrollContinuousEvent> m_wrappee;
    JsPoint m_delta;
};

class INPUTACTIONS_EXPORT JsPointerScrollFingerEvent : public JsInputEvent
{
    Q_GADGET

    Q_PROPERTY(JsPoint delta READ delta WRITE setDelta)

public:
    /**
     * For QVariant only. Creates an invalid object.
     */
    JsPointerScrollFingerEvent();

    Q_INVOKABLE JsPointerScrollFingerEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsPointerScrollFingerEvent(PointerScrollFingerEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    JsPointerScrollFingerEvent(const JsPointerScrollFingerEvent &);

    JsPoint delta() const;
    void setDelta(JsPoint value);

    InputEvent &wrappee() override { return *m_wrappee; }
    const InputEvent &wrappee() const override { return *m_wrappee; }

    JsPointerScrollFingerEvent &operator=(const JsPointerScrollFingerEvent &);

private:
    void setupPointWrappers();

    std::optional<PointerScrollFingerEvent> m_wrappee;
    JsPoint m_delta;
};

class INPUTACTIONS_EXPORT JsPointerScrollWheelEvent : public JsInputEvent
{
    Q_GADGET

    Q_PROPERTY(JsPoint delta READ delta WRITE setDelta)
    Q_PROPERTY(JsPoint deltaV120 READ deltaV120 WRITE setDeltaV120)

public:
    /**
     * For QVariant only. Creates an invalid object.
     */
    JsPointerScrollWheelEvent();

    Q_INVOKABLE JsPointerScrollWheelEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsPointerScrollWheelEvent(PointerScrollWheelEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    JsPointerScrollWheelEvent(const JsPointerScrollWheelEvent &);

    JsPoint delta() const;
    void setDelta(JsPoint value);

    JsPoint deltaV120() const;
    void setDeltaV120(JsPoint value);

    InputEvent &wrappee() override { return *m_wrappee; }
    const InputEvent &wrappee() const override { return *m_wrappee; }

    JsPointerScrollWheelEvent &operator=(const JsPointerScrollWheelEvent &);

private:
    void setupPointWrappers();

    std::optional<PointerScrollWheelEvent> m_wrappee;
    JsPoint m_delta;
    JsPoint m_deltaV120;
};

}