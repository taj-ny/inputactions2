#include <andromeda/Engine.h>
#include <inputactions/input/InputDevice.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputDevice.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputEvent.h>

namespace InputActions
{

JsInputEvent::JsInputEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : m_sender(sender)
    , m_engine(engine)
{
}

QJSValue JsInputEvent::sender() const
{
    return m_sender->jsValue();
}

void JsInputEvent::setSender(QJSValue value)
{
    const auto variant = value.toVariant();
    if (!variant.canConvert(QMetaType::fromType<JsInputDevice *>())) {
        m_engine->qtEngine().throwError(QJSValue::TypeError);
        return;
    }

    auto *sender = variant.value<JsInputDevice *>();
    wrappee().setSender(sender->wrappee());
    m_sender = sender;
}

JsKeyboardKeyEvent::JsKeyboardKeyEvent()
    : JsInputEvent({}, {})
{
}

JsKeyboardKeyEvent::JsKeyboardKeyEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
}

JsKeyboardKeyEvent::JsKeyboardKeyEvent(KeyboardKeyEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(std::move(wrappee))
{
}

uint32_t JsKeyboardKeyEvent::key() const
{
    return m_wrappee->key();
}

void JsKeyboardKeyEvent::setKey(uint32_t value)
{
    m_wrappee->setKey(value);
}

KeyboardKeyState JsKeyboardKeyEvent::state() const
{
    return m_wrappee->state();
}

void JsKeyboardKeyEvent::setState(KeyboardKeyState value)
{
    m_wrappee->setState(value);
}

JsGestureHoldBeginEvent::JsGestureHoldBeginEvent()
    : JsInputEvent({}, {})
{
}

JsGestureHoldBeginEvent::JsGestureHoldBeginEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
}

JsGestureHoldBeginEvent::JsGestureHoldBeginEvent(GestureHoldBeginEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(std::move(wrappee))
{
}

uint32_t JsGestureHoldBeginEvent::fingerCount() const
{
    return m_wrappee->fingerCount();
}

void JsGestureHoldBeginEvent::setFingerCount(uint32_t value)
{
    m_wrappee->setFingerCount(value);
}

JsGestureHoldEndEvent::JsGestureHoldEndEvent()
    : JsInputEvent({}, {})
{
}

JsGestureHoldEndEvent::JsGestureHoldEndEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
}

JsGestureHoldEndEvent::JsGestureHoldEndEvent(GestureHoldEndEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(std::move(wrappee))
{
}

bool JsGestureHoldEndEvent::cancelled() const
{
    return m_wrappee->cancelled();
}

void JsGestureHoldEndEvent::setCancelled(bool value)
{
    m_wrappee->setCancelled(value);
}

JsGestureSwipeBeginEvent::JsGestureSwipeBeginEvent()
    : JsInputEvent({}, {})
{
}

JsGestureSwipeBeginEvent::JsGestureSwipeBeginEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
}

JsGestureSwipeBeginEvent::JsGestureSwipeBeginEvent(GestureSwipeBeginEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(std::move(wrappee))
{
}

uint32_t JsGestureSwipeBeginEvent::fingerCount() const
{
    return m_wrappee->fingerCount();
}

void JsGestureSwipeBeginEvent::setFingerCount(uint32_t value)
{
    m_wrappee->setFingerCount(value);
}

JsGestureSwipeUpdateEvent::JsGestureSwipeUpdateEvent()
    : JsInputEvent({}, {})
{
}

JsGestureSwipeUpdateEvent::JsGestureSwipeUpdateEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
    setupPointWrappers();
}

JsGestureSwipeUpdateEvent::JsGestureSwipeUpdateEvent(GestureSwipeUpdateEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(wrappee)
{
    setupPointWrappers();
}

JsGestureSwipeUpdateEvent::JsGestureSwipeUpdateEvent(const JsGestureSwipeUpdateEvent &other)
    : JsGestureSwipeUpdateEvent()
{
    *this = other;
}

JsPoint JsGestureSwipeUpdateEvent::delta() const
{
    return m_delta;
}

void JsGestureSwipeUpdateEvent::setDelta(JsPoint value)
{
    m_delta.setX(value.x());
    m_delta.setY(value.y());
}

JsPoint JsGestureSwipeUpdateEvent::deltaUnaccelerated() const
{
    return m_deltaUnaccelerated;
}

void JsGestureSwipeUpdateEvent::setDeltaUnaccelerated(JsPoint value)
{
    m_deltaUnaccelerated.setX(value.x());
    m_deltaUnaccelerated.setY(value.y());
}

void JsGestureSwipeUpdateEvent::setupPointWrappers()
{
    m_delta = JsPoint::wrap(m_wrappee->deltaRef());
    m_deltaUnaccelerated = JsPoint::wrap(m_wrappee->deltaUnacceleratedRef());
}

JsGestureSwipeUpdateEvent &JsGestureSwipeUpdateEvent::operator=(const JsGestureSwipeUpdateEvent &other)
{
    *static_cast<JsInputEvent *>(this) = other;
    m_wrappee = other.m_wrappee;
    setupPointWrappers();
    return *this;
}

JsGestureSwipeEndEvent::JsGestureSwipeEndEvent()
    : JsInputEvent({}, {})
{
}

JsGestureSwipeEndEvent::JsGestureSwipeEndEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
}

JsGestureSwipeEndEvent::JsGestureSwipeEndEvent(GestureSwipeEndEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(std::move(wrappee))
{
}

bool JsGestureSwipeEndEvent::cancelled() const
{
    return m_wrappee->cancelled();
}

void JsGestureSwipeEndEvent::setCancelled(bool value)
{
    m_wrappee->setCancelled(value);
}

JsPointerButtonEvent::JsPointerButtonEvent()
    : JsInputEvent({}, {})
{
}

JsPointerButtonEvent::JsPointerButtonEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
}

JsPointerButtonEvent::JsPointerButtonEvent(PointerButtonEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(std::move(wrappee))
{
}

uint32_t JsPointerButtonEvent::button() const
{
    return m_wrappee->button();
}

void JsPointerButtonEvent::setButton(uint32_t value)
{
    m_wrappee->setButton(value);
}

bool JsPointerButtonEvent::state() const
{
    return m_wrappee->state();
}

void JsPointerButtonEvent::setState(bool value)
{
    m_wrappee->setState(value);
}

JsPointerMotionEvent::JsPointerMotionEvent()
    : JsInputEvent({}, {})
{
}

JsPointerMotionEvent::JsPointerMotionEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
    setupPointWrappers();
}

JsPointerMotionEvent::JsPointerMotionEvent(PointerMotionEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(wrappee)
{
    setupPointWrappers();
}

JsPointerMotionEvent::JsPointerMotionEvent(const JsPointerMotionEvent &other)
    : JsPointerMotionEvent()
{
    *this = other;
}

JsPoint JsPointerMotionEvent::delta() const
{
    return m_delta;
}

void JsPointerMotionEvent::setDelta(JsPoint value)
{
    m_delta.setX(value.x());
    m_delta.setY(value.y());
}

JsPoint JsPointerMotionEvent::deltaUnaccelerated() const
{
    return m_deltaUnaccelerated;
}

void JsPointerMotionEvent::setDeltaUnaccelerated(JsPoint value)
{
    m_deltaUnaccelerated.setX(value.x());
    m_deltaUnaccelerated.setY(value.y());
}

void JsPointerMotionEvent::setupPointWrappers()
{
    m_delta = JsPoint::wrap(m_wrappee->deltaRef());
    m_deltaUnaccelerated = JsPoint::wrap(m_wrappee->deltaUnacceleratedRef());
}

JsPointerMotionEvent &JsPointerMotionEvent::operator=(const JsPointerMotionEvent &other)
{
    *static_cast<JsInputEvent *>(this) = other;
    m_wrappee = other.m_wrappee;
    setupPointWrappers();
    return *this;
}

JsPointerFrameEvent::JsPointerFrameEvent()
    : JsInputEvent({}, {})
{
}

JsPointerFrameEvent::JsPointerFrameEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
}

JsPointerFrameEvent::JsPointerFrameEvent(PointerFrameEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(std::move(wrappee))
{
}

JsPointerScrollContinuousEvent::JsPointerScrollContinuousEvent()
    : JsInputEvent({}, {})
{
}

JsPointerScrollContinuousEvent::JsPointerScrollContinuousEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
    setupPointWrappers();
}

JsPointerScrollContinuousEvent::JsPointerScrollContinuousEvent(PointerScrollContinuousEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(wrappee)
{
    setupPointWrappers();
}

JsPointerScrollContinuousEvent::JsPointerScrollContinuousEvent(const JsPointerScrollContinuousEvent &other)
    : JsPointerScrollContinuousEvent()
{
    *this = other;
}

JsPoint JsPointerScrollContinuousEvent::delta() const
{
    return m_delta;
}

void JsPointerScrollContinuousEvent::setDelta(JsPoint value)
{
    m_delta.setX(value.x());
    m_delta.setY(value.y());
}

void JsPointerScrollContinuousEvent::setupPointWrappers()
{
    m_delta = JsPoint::wrap(m_wrappee->deltaRef());
}

JsPointerScrollContinuousEvent &JsPointerScrollContinuousEvent::operator=(const JsPointerScrollContinuousEvent &other)
{
    *static_cast<JsInputEvent *>(this) = other;
    m_wrappee = other.m_wrappee;
    setupPointWrappers();
    return *this;
}

JsPointerScrollFingerEvent::JsPointerScrollFingerEvent()
    : JsInputEvent({}, {})
{
}

JsPointerScrollFingerEvent::JsPointerScrollFingerEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
    setupPointWrappers();
}

JsPointerScrollFingerEvent::JsPointerScrollFingerEvent(PointerScrollFingerEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(wrappee)
{
    setupPointWrappers();
}

JsPointerScrollFingerEvent::JsPointerScrollFingerEvent(const JsPointerScrollFingerEvent &other)
    : JsPointerScrollFingerEvent()
{
    *this = other;
}

JsPoint JsPointerScrollFingerEvent::delta() const
{
    return m_delta;
}

void JsPointerScrollFingerEvent::setDelta(JsPoint value)
{
    m_delta.setX(value.x());
    m_delta.setY(value.y());
}

void JsPointerScrollFingerEvent::setupPointWrappers()
{
    m_delta = JsPoint::wrap(m_wrappee->deltaRef());
}

JsPointerScrollFingerEvent &JsPointerScrollFingerEvent::operator=(const JsPointerScrollFingerEvent &other)
{
    *static_cast<JsInputEvent *>(this) = other;
    m_wrappee = other.m_wrappee;
    setupPointWrappers();
    return *this;
}

JsPointerScrollWheelEvent::JsPointerScrollWheelEvent()
    : JsInputEvent({}, {})
{
}

JsPointerScrollWheelEvent::JsPointerScrollWheelEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
    setupPointWrappers();
}

JsPointerScrollWheelEvent::JsPointerScrollWheelEvent(PointerScrollWheelEvent wrappee, JsInputDevice *sender, Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(wrappee)
{
    setupPointWrappers();
}

JsPointerScrollWheelEvent::JsPointerScrollWheelEvent(const JsPointerScrollWheelEvent &other)
    : JsPointerScrollWheelEvent()
{
    *this = other;
}

JsPoint JsPointerScrollWheelEvent::delta() const
{
    return m_delta;
}

void JsPointerScrollWheelEvent::setDelta(JsPoint value)
{
    m_delta.setX(value.x());
    m_delta.setY(value.y());
}

JsPoint JsPointerScrollWheelEvent::deltaV120() const
{
    return m_deltaV120;
}

void JsPointerScrollWheelEvent::setDeltaV120(JsPoint value)
{
    m_deltaV120.setX(value.x());
    m_deltaV120.setY(value.y());
}

void JsPointerScrollWheelEvent::setupPointWrappers()
{
    m_delta = JsPoint::wrap(m_wrappee->deltaRef());
    m_deltaV120 = JsPoint::wrap(m_wrappee->deltaV120Ref());
}

JsPointerScrollWheelEvent &JsPointerScrollWheelEvent::operator=(const JsPointerScrollWheelEvent &other)
{
    *static_cast<JsInputEvent *>(this) = other;
    m_wrappee = other.m_wrappee;
    setupPointWrappers();
    return *this;
}

}