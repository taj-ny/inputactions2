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

private:
    uint32_t m_fingerCount;
};

class INPUTACTIONS_EXPORT GestureHoldEndEvent : public InputEvent
{
public:
    GestureHoldEndEvent(InputDevice &sender);

    bool cancelled() const { return m_cancelled; }
    void setCancelled(bool value) { m_cancelled = value; }

private:
    bool m_cancelled{};
};

class INPUTACTIONS_EXPORT GestureSwipeBeginEvent : public InputEvent
{
public:
    GestureSwipeBeginEvent(InputDevice &sender);

    uint32_t fingerCount() const { return m_fingerCount; }
    void setFingerCount(uint32_t value) { m_fingerCount = value; }

private:
    uint32_t m_fingerCount;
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

private:
    bool m_cancelled{};
};

class INPUTACTIONS_EXPORT KeyboardKeyEvent : public InputEvent
{
public:
    KeyboardKeyEvent(InputDevice &sender);

    uint32_t key() const { return m_key; }
    void setKey(uint32_t value) { m_key = value; }

    KeyboardKeyState state() const { return m_state; }
    void setState(KeyboardKeyState value) { m_state = value; }

private:
    uint32_t m_key{};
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

private:
    uint32_t m_button{};
    bool m_state{};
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

private:
    QPointF m_delta;
    QPointF m_deltaUnaccelerated;
};

class INPUTACTIONS_EXPORT PointerFrameEvent : public InputEvent
{
public:
    PointerFrameEvent(InputDevice &sender);
};

class INPUTACTIONS_EXPORT PointerScrollContinuousEvent : public InputEvent
{
public:
    PointerScrollContinuousEvent(InputDevice &sender);

    QPointF delta() const { return m_delta; }
    QPointF &deltaRef() { return m_delta; }
    void setDelta(QPointF value) { m_delta = value; }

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

private:
    QPointF m_delta;
    QPointF m_deltaV120;
};

}