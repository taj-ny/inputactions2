#pragma once

#include <andromeda/Engine.h>
#include <andromeda/memory/CopyOnDeleteRef.h>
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

class INPUTACTIONS_EXPORT JsInputEvent : public QObject
{
    Q_OBJECT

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
    Q_OBJECT

    Q_PROPERTY(uint32_t fingerCount READ fingerCount WRITE setFingerCount)

public:
    Q_INVOKABLE JsGestureHoldBeginEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsGestureHoldBeginEvent(Andromeda::CopyOnDeleteRef<GestureHoldBeginEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    uint32_t fingerCount() const;
    void setFingerCount(uint32_t value);

    InputEvent &wrappee() override { return m_wrappee.value(); }
    const InputEvent &wrappee() const override { return m_wrappee.value(); }

private:
    Andromeda::CopyOnDeleteRef<GestureHoldBeginEvent> m_wrappee;
};

class INPUTACTIONS_EXPORT JsGestureHoldEndEvent : public JsInputEvent
{
    Q_OBJECT

    Q_PROPERTY(bool cancelled READ cancelled WRITE setCancelled)

public:
    Q_INVOKABLE JsGestureHoldEndEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsGestureHoldEndEvent(Andromeda::CopyOnDeleteRef<GestureHoldEndEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    bool cancelled() const;
    void setCancelled(bool value);

    InputEvent &wrappee() override { return m_wrappee.value(); }
    const InputEvent &wrappee() const override { return m_wrappee.value(); }

private:
    Andromeda::CopyOnDeleteRef<GestureHoldEndEvent> m_wrappee;
};

class INPUTACTIONS_EXPORT JsGesturePinchBeginEvent : public JsInputEvent
{
    Q_OBJECT

    Q_PROPERTY(uint32_t fingerCount READ fingerCount WRITE setFingerCount)

public:
    Q_INVOKABLE JsGesturePinchBeginEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsGesturePinchBeginEvent(Andromeda::CopyOnDeleteRef<GesturePinchBeginEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    uint32_t fingerCount() const;
    void setFingerCount(uint32_t value);

    InputEvent &wrappee() override { return m_wrappee.value(); }
    const InputEvent &wrappee() const override { return m_wrappee.value(); }

private:
    Andromeda::CopyOnDeleteRef<GesturePinchBeginEvent> m_wrappee;
};

class INPUTACTIONS_EXPORT JsGesturePinchUpdateEvent : public JsInputEvent
{
    Q_OBJECT

    Q_PROPERTY(double angleDelta READ angleDelta WRITE setAngleDelta)
    Q_PROPERTY(JsPoint delta READ delta WRITE setDelta)
    Q_PROPERTY(double scale READ scale WRITE setScale)

public:
    Q_INVOKABLE JsGesturePinchUpdateEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsGesturePinchUpdateEvent(Andromeda::CopyOnDeleteRef<GesturePinchUpdateEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    double angleDelta() const;
    void setAngleDelta(double value);

    JsPoint delta() const;
    void setDelta(JsPoint value);

    double scale() const;
    void setScale(double value);

    InputEvent &wrappee() override { return m_wrappee.value(); }
    const InputEvent &wrappee() const override { return m_wrappee.value(); }

private:
    void setupPointProxies();

    Andromeda::CopyOnDeleteRef<GesturePinchUpdateEvent> m_wrappee;
    JsPoint m_delta;
    JsPoint m_deltaUnaccelerated;
};

class INPUTACTIONS_EXPORT JsGesturePinchEndEvent : public JsInputEvent
{
    Q_OBJECT

    Q_PROPERTY(bool cancelled READ cancelled WRITE setCancelled)

public:
    Q_INVOKABLE JsGesturePinchEndEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsGesturePinchEndEvent(Andromeda::CopyOnDeleteRef<GesturePinchEndEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    bool cancelled() const;
    void setCancelled(bool value);

    InputEvent &wrappee() override { return m_wrappee.value(); }
    const InputEvent &wrappee() const override { return m_wrappee.value(); }

private:
    Andromeda::CopyOnDeleteRef<GesturePinchEndEvent> m_wrappee;
};

class INPUTACTIONS_EXPORT JsGestureSwipeBeginEvent : public JsInputEvent
{
    Q_OBJECT

    Q_PROPERTY(uint32_t fingerCount READ fingerCount WRITE setFingerCount)

public:
    Q_INVOKABLE JsGestureSwipeBeginEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsGestureSwipeBeginEvent(Andromeda::CopyOnDeleteRef<GestureSwipeBeginEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    uint32_t fingerCount() const;
    void setFingerCount(uint32_t value);

    InputEvent &wrappee() override { return m_wrappee.value(); }
    const InputEvent &wrappee() const override { return m_wrappee.value(); }

private:
    Andromeda::CopyOnDeleteRef<GestureSwipeBeginEvent> m_wrappee;
};

class INPUTACTIONS_EXPORT JsGestureSwipeUpdateEvent : public JsInputEvent
{
    Q_OBJECT

    Q_PROPERTY(JsPoint delta READ delta WRITE setDelta)
    Q_PROPERTY(JsPoint deltaUnaccelerated READ deltaUnaccelerated WRITE setDeltaUnaccelerated)

public:
    Q_INVOKABLE JsGestureSwipeUpdateEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsGestureSwipeUpdateEvent(Andromeda::CopyOnDeleteRef<GestureSwipeUpdateEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    JsPoint delta() const;
    void setDelta(JsPoint value);

    JsPoint deltaUnaccelerated() const;
    void setDeltaUnaccelerated(JsPoint value);

    InputEvent &wrappee() override { return m_wrappee.value(); }
    const InputEvent &wrappee() const override { return m_wrappee.value(); }

private:
    void setupPointProxies();

    Andromeda::CopyOnDeleteRef<GestureSwipeUpdateEvent> m_wrappee;
    JsPoint m_delta;
    JsPoint m_deltaUnaccelerated;
};

class INPUTACTIONS_EXPORT JsGestureSwipeEndEvent : public JsInputEvent
{
    Q_OBJECT

    Q_PROPERTY(bool cancelled READ cancelled WRITE setCancelled)

public:
    Q_INVOKABLE JsGestureSwipeEndEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsGestureSwipeEndEvent(Andromeda::CopyOnDeleteRef<GestureSwipeEndEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    bool cancelled() const;
    void setCancelled(bool value);

    InputEvent &wrappee() override { return m_wrappee.value(); }
    const InputEvent &wrappee() const override { return m_wrappee.value(); }

private:
    Andromeda::CopyOnDeleteRef<GestureSwipeEndEvent> m_wrappee;
};

class INPUTACTIONS_EXPORT JsKeyboardKeyEvent : public JsInputEvent
{
    Q_OBJECT

    Q_PROPERTY(uint32_t keySym READ keySym WRITE setKeySym)
    Q_PROPERTY(uint32_t scanCode READ scanCode WRITE setScanCode)
    Q_PROPERTY(KeyboardKeyState state READ state WRITE setState)

public:
    Q_INVOKABLE JsKeyboardKeyEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsKeyboardKeyEvent(Andromeda::CopyOnDeleteRef<KeyboardKeyEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    uint32_t keySym() const;
    void setKeySym(uint32_t value);

    uint32_t scanCode() const;
    void setScanCode(uint32_t value);

    KeyboardKeyState state() const;
    void setState(KeyboardKeyState value);

    InputEvent &wrappee() override { return m_wrappee.value(); }
    const InputEvent &wrappee() const override { return m_wrappee.value(); }

private:
    Andromeda::CopyOnDeleteRef<KeyboardKeyEvent> m_wrappee;
};

class INPUTACTIONS_EXPORT JsPointerButtonEvent : public JsInputEvent
{
    Q_OBJECT

    Q_PROPERTY(uint32_t button READ button WRITE setButton)
    Q_PROPERTY(bool state READ state WRITE setState)

public:
    Q_INVOKABLE JsPointerButtonEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsPointerButtonEvent(Andromeda::CopyOnDeleteRef<PointerButtonEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    uint32_t button() const;
    void setButton(uint32_t value);

    bool state() const;
    void setState(bool value);

    InputEvent &wrappee() override { return m_wrappee.value(); }
    const InputEvent &wrappee() const override { return m_wrappee.value(); }

private:
    Andromeda::CopyOnDeleteRef<PointerButtonEvent> m_wrappee;
};

class INPUTACTIONS_EXPORT JsPointerMotionAbsoluteEvent : public JsInputEvent
{
    Q_OBJECT

    Q_PROPERTY(JsPoint position READ position WRITE setPosition)

public:
    Q_INVOKABLE JsPointerMotionAbsoluteEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsPointerMotionAbsoluteEvent(Andromeda::CopyOnDeleteRef<PointerMotionAbsoluteEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    JsPoint position() const;
    void setPosition(JsPoint value);

    InputEvent &wrappee() override { return m_wrappee.value(); }
    const InputEvent &wrappee() const override { return m_wrappee.value(); }

private:
    void setupPointProxies();

    Andromeda::CopyOnDeleteRef<PointerMotionAbsoluteEvent> m_wrappee;
    JsPoint m_position;
};

class INPUTACTIONS_EXPORT JsPointerMotionEvent : public JsInputEvent
{
    Q_OBJECT

    Q_PROPERTY(JsPoint delta READ delta WRITE setDelta)
    Q_PROPERTY(JsPoint deltaUnaccelerated READ deltaUnaccelerated WRITE setDeltaUnaccelerated)

public:
    Q_INVOKABLE JsPointerMotionEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsPointerMotionEvent(Andromeda::CopyOnDeleteRef<PointerMotionEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    JsPoint delta() const;
    void setDelta(JsPoint value);

    JsPoint deltaUnaccelerated() const;
    void setDeltaUnaccelerated(JsPoint value);

    InputEvent &wrappee() override { return m_wrappee.value(); }
    const InputEvent &wrappee() const override { return m_wrappee.value(); }

private:
    void setupPointProxies();

    Andromeda::CopyOnDeleteRef<PointerMotionEvent> m_wrappee;
    JsPoint m_delta;
    JsPoint m_deltaUnaccelerated;
};

class INPUTACTIONS_EXPORT JsPointerFrameEvent : public JsInputEvent
{
    Q_OBJECT

public:
    Q_INVOKABLE JsPointerFrameEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsPointerFrameEvent(Andromeda::CopyOnDeleteRef<PointerFrameEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    InputEvent &wrappee() override { return m_wrappee.value(); }
    const InputEvent &wrappee() const override { return m_wrappee.value(); }

private:
    Andromeda::CopyOnDeleteRef<PointerFrameEvent> m_wrappee;
};

class INPUTACTIONS_EXPORT JsPointerScrollContinuousEvent : public JsInputEvent
{
    Q_OBJECT

    Q_PROPERTY(JsPoint delta READ delta WRITE setDelta)

public:
    Q_INVOKABLE JsPointerScrollContinuousEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsPointerScrollContinuousEvent(Andromeda::CopyOnDeleteRef<PointerScrollContinuousEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    JsPoint delta() const;
    void setDelta(JsPoint value);

    InputEvent &wrappee() override { return m_wrappee.value(); }
    const InputEvent &wrappee() const override { return m_wrappee.value(); }

private:
    void setupPointProxies();

    Andromeda::CopyOnDeleteRef<PointerScrollContinuousEvent> m_wrappee;
    JsPoint m_delta;
};

class INPUTACTIONS_EXPORT JsPointerScrollFingerEvent : public JsInputEvent
{
    Q_OBJECT

    Q_PROPERTY(JsPoint delta READ delta WRITE setDelta)

public:
    Q_INVOKABLE JsPointerScrollFingerEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsPointerScrollFingerEvent(Andromeda::CopyOnDeleteRef<PointerScrollFingerEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    JsPoint delta() const;
    void setDelta(JsPoint value);

    InputEvent &wrappee() override { return m_wrappee.value(); }
    const InputEvent &wrappee() const override { return m_wrappee.value(); }

private:
    void setupPointProxies();

    Andromeda::CopyOnDeleteRef<PointerScrollFingerEvent> m_wrappee;
    JsPoint m_delta;
};

class INPUTACTIONS_EXPORT JsPointerScrollWheelEvent : public JsInputEvent
{
    Q_OBJECT

    Q_PROPERTY(JsPoint delta READ delta WRITE setDelta)
    Q_PROPERTY(JsPoint deltaV120 READ deltaV120 WRITE setDeltaV120)

public:
    Q_INVOKABLE JsPointerScrollWheelEvent(JsInputDevice *sender, Andromeda::Engine *engine);
    JsPointerScrollWheelEvent(Andromeda::CopyOnDeleteRef<PointerScrollWheelEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine);

    JsPoint delta() const;
    void setDelta(JsPoint value);

    JsPoint deltaV120() const;
    void setDeltaV120(JsPoint value);

    InputEvent &wrappee() override { return m_wrappee.value(); }
    const InputEvent &wrappee() const override { return m_wrappee.value(); }

private:
    void setupPointProxies();

    Andromeda::CopyOnDeleteRef<PointerScrollWheelEvent> m_wrappee;
    JsPoint m_delta;
    JsPoint m_deltaV120;
};

}