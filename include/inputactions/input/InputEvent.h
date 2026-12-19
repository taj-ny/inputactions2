#pragma once

#include <QPointF>
#include <cstdint>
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

class INPUTACTIONS_EXPORT KeyboardKeyEvent : public InputEvent
{
public:
    KeyboardKeyEvent(InputDevice &sender);

    uint32_t key() const { return m_key; }
    void setKey(uint32_t value) { m_key = value; }

    bool state() const { return m_state; }
    void setState(bool value) { m_state = value; }

private:
    uint32_t m_key{};
    bool m_state{};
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

// class EvdevEvent
// {
// public:
//     EvdevEvent(uint16_t type, uint16_t code, int32_t value);

//     uint16_t type() const { return m_type; }
//     uint16_t code() const { return m_code; }
//     int32_t value() const { return m_value; }

// private:
//     uint16_t m_type;
//     uint16_t m_code;
//     int32_t m_value;
// };

// class EvdevFrameEvent : public InputEvent
// {
// public:
//     EvdevFrameEvent(InputDevice *sender, std::vector<EvdevEvent> events);

//     /**
//      * Always ends with {EV_SYN, SYN_REPORT, 0}.
//      */
//     const std::vector<EvdevEvent> &events() const { return m_events; }

// private:
//     std::vector<EvdevEvent> m_events;
// };

// class MotionEvent : public InputEvent
// {
// public:
//     MotionEvent(InputDevice *sender, InputEventType type, PointDelta delta, bool oneAxisPerEvent = false);

//     const PointDelta &delta() const { return m_delta; }
//     bool oneAxisPerEvent() const { return m_oneAxisPerEvent; }

// private:
//     PointDelta m_delta;
//     bool m_oneAxisPerEvent;
// };

// class PointerButtonEvent : public InputEvent
// {
// public:
//     PointerButtonEvent(InputDevice *sender, MouseButton button, bool state);

//     MouseButton button() const { return m_button; }
//     bool state() const { return m_state; }

// private:
//     MouseButton m_button;
//     bool m_state;
// };

// class TouchpadClickEvent : public InputEvent
// {
// public:
//     TouchpadClickEvent(InputDevice *sender, bool state);

//     bool state() const { return m_state; }

// private:
//     bool m_state;
// };

// class TouchpadPinchEvent : public InputEvent
// {
// public:
//     TouchpadPinchEvent(InputDevice *sender, qreal scale, qreal angleDelta);

//     qreal scale() const { return m_scale; }
//     qreal angleDelta() const { return m_angleDelta; }

// private:
//     qreal m_scale;
//     qreal m_angleDelta;
// };

// class TouchpadGestureLifecyclePhaseEvent : public InputEvent
// {
// public:
//     TouchpadGestureLifecyclePhaseEvent(InputDevice *sender, TouchpadGestureLifecyclePhase phase, TriggerTypes triggers, uint8_t fingers = 0);

//     TouchpadGestureLifecyclePhase phase() const { return m_phase; }
//     const TriggerTypes &triggers() const { return m_triggers; }
//     uint8_t fingers() const { return m_fingers; }

// private:
//     TouchpadGestureLifecyclePhase m_phase;
//     TriggerTypes m_triggers;
//     uint8_t m_fingers;
// };

// class TouchDownEvent : public InputEvent
// {
// public:
//     TouchDownEvent(InputDevice *sender, int32_t id, PointF position, PointF rawPosition, uint32_t pressure = 0);

//     int32_t id() const { return m_id; }
//     const PointF &position() const { return m_position; }
//     const PointF &rawPosition() const { return m_rawPosition; }
//     uint32_t pressure() const { return m_pressure; }

// private:
//     int32_t m_id;
//     PointF m_position;
//     PointF m_rawPosition;
//     uint32_t m_pressure;
// };

// class TouchMotionEvent : public InputEvent
// {
// public:
//     TouchMotionEvent(InputDevice *sender, int32_t id, PointF position, PointF rawPosition);

//     int32_t id() const { return m_id; }
//     const PointF &position() const { return m_position; }
//     const PointF &rawPosition() const { return m_rawPosition; }

// private:
//     int32_t m_id;
//     PointF m_position;
//     PointF m_rawPosition;
// };

// class TouchPressureChangeEvent : public InputEvent
// {
// public:
//     TouchPressureChangeEvent(InputDevice *sender, int32_t id, uint32_t pressure);

//     int32_t id() const { return m_id; }
//     uint32_t pressure() const { return m_pressure; }

// private:
//     int32_t m_id;
//     uint32_t m_pressure;
// };

// class TouchUpEvent : public InputEvent
// {
// public:
//     TouchUpEvent(InputDevice *sender, int32_t id);

//     int32_t id() const { return m_id; }

// private:
//     int32_t m_id;
// };

// class TouchCancelEvent : public InputEvent
// {
// public:
//     TouchCancelEvent(InputDevice *sender);
// };

// class TouchFrameEvent : public InputEvent
// {
// public:
//     TouchFrameEvent(InputDevice *sender);
// };

}