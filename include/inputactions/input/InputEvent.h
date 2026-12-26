#pragma once

#include <QPointF>
#include <cstdint>
#include <inputactions/enums.h>
#include <inputactions/inputactions_export.h>

namespace InputActions
{

class InputDevice;

class INPUTACTIONS_EXPORT InputEvent
{
public:
    virtual ~InputEvent() = default;

    InputDevice &sender() const;
    void setSender(InputDevice &value) { m_sender = &value; }

    bool operator==(const InputEvent &) const = default;

protected:
    InputEvent(InputDevice &sender);

private:
    InputDevice *m_sender;
};

class INPUTACTIONS_EXPORT GestureHoldBeginEvent : public InputEvent
{
public:
    GestureHoldBeginEvent(InputDevice &sender);

    uint32_t fingerCount() const { return m_fingerCount; }
    void setFingerCount(uint32_t value) { m_fingerCount = value; }

    bool operator==(const GestureHoldBeginEvent &) const = default;

private:
    uint32_t m_fingerCount{};
};

class INPUTACTIONS_EXPORT GestureHoldEndEvent : public InputEvent
{
public:
    GestureHoldEndEvent(InputDevice &sender);

    bool cancelled() const { return m_cancelled; }
    void setCancelled(bool value) { m_cancelled = value; }

    bool operator==(const GestureHoldEndEvent &) const = default;

private:
    bool m_cancelled{};
};

class INPUTACTIONS_EXPORT GesturePinchBeginEvent : public InputEvent
{
public:
    GesturePinchBeginEvent(InputDevice &sender);

    uint32_t fingerCount() const { return m_fingerCount; }
    void setFingerCount(uint32_t value) { m_fingerCount = value; }

    bool operator==(const GesturePinchBeginEvent &) const = default;

private:
    uint32_t m_fingerCount{};
};

class INPUTACTIONS_EXPORT GesturePinchUpdateEvent : public InputEvent
{
public:
    GesturePinchUpdateEvent(InputDevice &sender);

    double angleDelta() const { return m_angleDelta; }
    void setAngleDelta(double value) { m_angleDelta = value; }

    QPointF delta() const { return m_delta; }
    QPointF &deltaRef() { return m_delta; }
    void setDelta(QPointF value) { m_delta = value; }

    double scale() const { return m_scale; }
    void setScale(double value) { m_scale = value; }

    bool operator==(const GesturePinchUpdateEvent &) const = default;

private:
    double m_angleDelta{};
    QPointF m_delta;
    double m_scale{};
};

class INPUTACTIONS_EXPORT GesturePinchEndEvent : public InputEvent
{
public:
    GesturePinchEndEvent(InputDevice &sender);

    bool cancelled() const { return m_cancelled; }
    void setCancelled(bool value) { m_cancelled = value; }

    bool operator==(const GesturePinchEndEvent &) const = default;

private:
    bool m_cancelled{};
};

class INPUTACTIONS_EXPORT GestureSwipeBeginEvent : public InputEvent
{
public:
    GestureSwipeBeginEvent(InputDevice &sender);

    uint32_t fingerCount() const { return m_fingerCount; }
    void setFingerCount(uint32_t value) { m_fingerCount = value; }

    bool operator==(const GestureSwipeBeginEvent &) const = default;

private:
    uint32_t m_fingerCount{};
};

class INPUTACTIONS_EXPORT GestureSwipeUpdateEvent : public InputEvent
{
public:
    GestureSwipeUpdateEvent(InputDevice &sender);

    QPointF delta() const { return m_delta; }
    QPointF &deltaRef() { return m_delta; }
    void setDelta(QPointF value) { m_delta = value; }

    QPointF deltaUnaccelerated() const { return m_deltaUnaccelerated; }
    QPointF &deltaUnacceleratedRef() { return m_deltaUnaccelerated; }
    void setDeltaUnaccelerated(QPointF value) { m_deltaUnaccelerated = value; }

    bool operator==(const GestureSwipeUpdateEvent &) const = default;

private:
    QPointF m_delta;
    QPointF m_deltaUnaccelerated;
};

class INPUTACTIONS_EXPORT GestureSwipeEndEvent : public InputEvent
{
public:
    GestureSwipeEndEvent(InputDevice &sender);

    bool cancelled() const { return m_cancelled; }
    void setCancelled(bool value) { m_cancelled = value; }

    bool operator==(const GestureSwipeEndEvent &) const = default;

private:
    bool m_cancelled{};
};

class INPUTACTIONS_EXPORT KeyboardKeyEvent : public InputEvent
{
public:
    KeyboardKeyEvent(InputDevice &sender);

    /**
     * The symbol generated from the key, affected by the layout and modifiers. See xkbcommon/xkbcommon-keysyms.h for the full list.
     *
     * This property is not used when emitting events.
     */
    uint32_t keySym() const { return m_keySym; }
    void setKeySym(uint32_t value) { m_keySym = value; }

    /**
     * The physical key on the keyboard, not affected by the layout or modifiers. See linux/input-event-codes.h for the full list (KEY_ prefix).
     */
    uint32_t scanCode() const { return m_scanCode; }
    void setScanCode(uint32_t value) { m_scanCode = value; }

    KeyboardKeyState state() const { return m_state; }
    void setState(KeyboardKeyState value) { m_state = value; }

    bool operator==(const KeyboardKeyEvent &) const = default;

private:
    uint32_t m_keySym{};
    uint32_t m_scanCode{};
    KeyboardKeyState m_state{};
};

class INPUTACTIONS_EXPORT PointerButtonEvent : public InputEvent
{
public:
    PointerButtonEvent(InputDevice &sender);

    uint32_t button() const { return m_button; }
    void setButton(uint32_t value) { m_button = value; }

    bool state() const { return m_state; }
    void setState(bool value) { m_state = value; }

    bool operator==(const PointerButtonEvent &) const = default;

private:
    uint32_t m_button{};
    bool m_state{};
};

class INPUTACTIONS_EXPORT PointerMotionAbsoluteEvent : public InputEvent
{
public:
    PointerMotionAbsoluteEvent(InputDevice &sender);

    QPointF position() const { return m_position; }
    QPointF &positionRef() { return m_position; }
    void setPosition(QPointF value) { m_position = value; }

    bool operator==(const PointerMotionAbsoluteEvent &) const = default;

private:
    QPointF m_position;
};

class INPUTACTIONS_EXPORT PointerMotionEvent : public InputEvent
{
public:
    PointerMotionEvent(InputDevice &sender);

    QPointF delta() const { return m_delta; }
    QPointF &deltaRef() { return m_delta; }
    void setDelta(QPointF value) { m_delta = value; }

    QPointF deltaUnaccelerated() const { return m_deltaUnaccelerated; }
    QPointF &deltaUnacceleratedRef() { return m_deltaUnaccelerated; }
    void setDeltaUnaccelerated(QPointF value) { m_deltaUnaccelerated = value; }

    bool operator==(const PointerMotionEvent &) const = default;

private:
    QPointF m_delta;
    QPointF m_deltaUnaccelerated;
};

class INPUTACTIONS_EXPORT PointerFrameEvent : public InputEvent
{
public:
    PointerFrameEvent(InputDevice &sender);

    bool operator==(const PointerFrameEvent &) const = default;
};

class INPUTACTIONS_EXPORT PointerScrollContinuousEvent : public InputEvent
{
public:
    PointerScrollContinuousEvent(InputDevice &sender);

    QPointF delta() const { return m_delta; }
    QPointF &deltaRef() { return m_delta; }
    void setDelta(QPointF value) { m_delta = value; }

    bool operator==(const PointerScrollContinuousEvent &) const = default;

private:
    QPointF m_delta;
};

class INPUTACTIONS_EXPORT PointerScrollFingerEvent : public InputEvent
{
public:
    PointerScrollFingerEvent(InputDevice &sender);

    QPointF delta() const { return m_delta; }
    QPointF &deltaRef() { return m_delta; }
    void setDelta(QPointF value) { m_delta = value; }

    bool operator==(const PointerScrollFingerEvent &) const = default;

private:
    QPointF m_delta;
};

class INPUTACTIONS_EXPORT PointerScrollWheelEvent : public InputEvent
{
public:
    PointerScrollWheelEvent(InputDevice &sender);

    QPointF delta() const { return m_delta; }
    QPointF &deltaRef() { return m_delta; }
    void setDelta(QPointF value) { m_delta = value; }

    QPointF deltaV120() const { return m_deltaV120; }
    QPointF &deltaV120Ref() { return m_deltaV120; }
    void setDeltaV120(QPointF value) { m_deltaV120 = value; }

    bool operator==(const PointerScrollWheelEvent &) const = default;

private:
    QPointF m_delta;
    QPointF m_deltaV120;
};

}