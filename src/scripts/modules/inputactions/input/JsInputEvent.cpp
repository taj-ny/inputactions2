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

JsKeyboardKeyEvent::JsKeyboardKeyEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
}

JsKeyboardKeyEvent::JsKeyboardKeyEvent(Andromeda::CopyOnDeleteRef<KeyboardKeyEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(wrappee)
{
}

uint32_t JsKeyboardKeyEvent::keySym() const
{
    return m_wrappee->keySym();
}

void JsKeyboardKeyEvent::setKeySym(uint32_t value)
{
    m_wrappee->setKeySym(value);
}

uint32_t JsKeyboardKeyEvent::scanCode() const
{
    return m_wrappee->scanCode();
}

void JsKeyboardKeyEvent::setScanCode(uint32_t value)
{
    m_wrappee->setScanCode(value);
}

KeyboardKeyState JsKeyboardKeyEvent::state() const
{
    return m_wrappee->state();
}

void JsKeyboardKeyEvent::setState(KeyboardKeyState value)
{
    m_wrappee->setState(value);
}

JsGestureHoldBeginEvent::JsGestureHoldBeginEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
}

JsGestureHoldBeginEvent::JsGestureHoldBeginEvent(Andromeda::CopyOnDeleteRef<GestureHoldBeginEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(wrappee)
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

JsGestureHoldEndEvent::JsGestureHoldEndEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
}

JsGestureHoldEndEvent::JsGestureHoldEndEvent(Andromeda::CopyOnDeleteRef<GestureHoldEndEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(wrappee)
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

JsGesturePinchBeginEvent::JsGesturePinchBeginEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
}

JsGesturePinchBeginEvent::JsGesturePinchBeginEvent(Andromeda::CopyOnDeleteRef<GesturePinchBeginEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(wrappee)
{
}

uint32_t JsGesturePinchBeginEvent::fingerCount() const
{
    return m_wrappee->fingerCount();
}

void JsGesturePinchBeginEvent::setFingerCount(uint32_t value)
{
    m_wrappee->setFingerCount(value);
}

JsGesturePinchUpdateEvent::JsGesturePinchUpdateEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
    setupPointProxies();
}

JsGesturePinchUpdateEvent::JsGesturePinchUpdateEvent(Andromeda::CopyOnDeleteRef<GesturePinchUpdateEvent> wrappee, JsInputDevice *sender,
                                                     Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(wrappee)
{
    setupPointProxies();
}

void JsGesturePinchUpdateEvent::setupPointProxies()
{
    m_delta = JsPoint::proxy([this]() -> QPointF & {
        return m_wrappee->deltaRef();
    });
}

double JsGesturePinchUpdateEvent::angleDelta() const
{
    return m_wrappee->angleDelta();
}

void JsGesturePinchUpdateEvent::setAngleDelta(double value)
{
    m_wrappee->setAngleDelta(value);
}

JsPoint JsGesturePinchUpdateEvent::delta() const
{
    return m_delta;
}

void JsGesturePinchUpdateEvent::setDelta(JsPoint value)
{
    m_delta.setX(value.x());
    m_delta.setY(value.y());
}

double JsGesturePinchUpdateEvent::scale() const
{
    return m_wrappee->scale();
}

void JsGesturePinchUpdateEvent::setScale(double value)
{
    m_wrappee->setScale(value);
}

JsGesturePinchEndEvent::JsGesturePinchEndEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
}

JsGesturePinchEndEvent::JsGesturePinchEndEvent(Andromeda::CopyOnDeleteRef<GesturePinchEndEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(wrappee)
{
}

bool JsGesturePinchEndEvent::cancelled() const
{
    return m_wrappee->cancelled();
}

void JsGesturePinchEndEvent::setCancelled(bool value)
{
    m_wrappee->setCancelled(value);
}

JsGestureSwipeBeginEvent::JsGestureSwipeBeginEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
}

JsGestureSwipeBeginEvent::JsGestureSwipeBeginEvent(Andromeda::CopyOnDeleteRef<GestureSwipeBeginEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(wrappee)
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

JsGestureSwipeUpdateEvent::JsGestureSwipeUpdateEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
    setupPointProxies();
}

JsGestureSwipeUpdateEvent::JsGestureSwipeUpdateEvent(Andromeda::CopyOnDeleteRef<GestureSwipeUpdateEvent> wrappee, JsInputDevice *sender,
                                                     Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(wrappee)
{
    setupPointProxies();
}

void JsGestureSwipeUpdateEvent::setupPointProxies()
{
    m_delta = JsPoint::proxy([this]() -> QPointF & {
        return m_wrappee->deltaRef();
    });
    m_deltaUnaccelerated = JsPoint::proxy([this]() -> QPointF & {
        return m_wrappee->deltaUnacceleratedRef();
    });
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

JsGestureSwipeEndEvent::JsGestureSwipeEndEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
}

JsGestureSwipeEndEvent::JsGestureSwipeEndEvent(Andromeda::CopyOnDeleteRef<GestureSwipeEndEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(wrappee)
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

JsPointerButtonEvent::JsPointerButtonEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
}

JsPointerButtonEvent::JsPointerButtonEvent(Andromeda::CopyOnDeleteRef<PointerButtonEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(wrappee)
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

JsPointerMotionAbsoluteEvent::JsPointerMotionAbsoluteEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
    setupPointProxies();
}

JsPointerMotionAbsoluteEvent::JsPointerMotionAbsoluteEvent(Andromeda::CopyOnDeleteRef<PointerMotionAbsoluteEvent> wrappee, JsInputDevice *sender,
                                                           Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(wrappee)
{
    setupPointProxies();
}

JsPoint JsPointerMotionAbsoluteEvent::position() const
{
    return m_position;
}

void JsPointerMotionAbsoluteEvent::setPosition(JsPoint value)
{
    m_position.setX(value.x());
    m_position.setY(value.y());
}

void JsPointerMotionAbsoluteEvent::setupPointProxies()
{
    m_position = JsPoint::proxy([this]() -> QPointF & {
        return m_wrappee->positionRef();
    });
}

JsPointerMotionEvent::JsPointerMotionEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
    setupPointProxies();
}

JsPointerMotionEvent::JsPointerMotionEvent(Andromeda::CopyOnDeleteRef<PointerMotionEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(wrappee)
{
    setupPointProxies();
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

void JsPointerMotionEvent::setupPointProxies()
{
    m_delta = JsPoint::proxy([this]() -> QPointF & {
        return m_wrappee->deltaRef();
    });
    m_deltaUnaccelerated = JsPoint::proxy([this]() -> QPointF & {
        return m_wrappee->deltaUnacceleratedRef();
    });
}

JsPointerFrameEvent::JsPointerFrameEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
}

JsPointerFrameEvent::JsPointerFrameEvent(Andromeda::CopyOnDeleteRef<PointerFrameEvent> wrappee, JsInputDevice *sender, Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(wrappee)
{
}

JsPointerScrollContinuousEvent::JsPointerScrollContinuousEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
    setupPointProxies();
}

JsPointerScrollContinuousEvent::JsPointerScrollContinuousEvent(Andromeda::CopyOnDeleteRef<PointerScrollContinuousEvent> wrappee, JsInputDevice *sender,
                                                               Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(wrappee)
{
    setupPointProxies();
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

void JsPointerScrollContinuousEvent::setupPointProxies()
{
    m_delta = JsPoint::proxy([this]() -> QPointF & {
        return m_wrappee->deltaRef();
    });
}

JsPointerScrollFingerEvent::JsPointerScrollFingerEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
    setupPointProxies();
}

JsPointerScrollFingerEvent::JsPointerScrollFingerEvent(Andromeda::CopyOnDeleteRef<PointerScrollFingerEvent> wrappee, JsInputDevice *sender,
                                                       Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(wrappee)
{
    setupPointProxies();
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

void JsPointerScrollFingerEvent::setupPointProxies()
{
    m_delta = JsPoint::proxy([this]() -> QPointF & {
        return m_wrappee->deltaRef();
    });
}

JsPointerScrollWheelEvent::JsPointerScrollWheelEvent(JsInputDevice *sender, Andromeda::Engine *engine)
    : JsInputEvent(sender, engine)
    , m_wrappee(sender->wrappee())
{
    setupPointProxies();
}

JsPointerScrollWheelEvent::JsPointerScrollWheelEvent(Andromeda::CopyOnDeleteRef<PointerScrollWheelEvent> wrappee, JsInputDevice *sender,
                                                     Andromeda::Engine &engine)
    : JsInputEvent(sender, &engine)
    , m_wrappee(wrappee)
{
    setupPointProxies();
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

void JsPointerScrollWheelEvent::setupPointProxies()
{
    m_delta = JsPoint::proxy([this]() -> QPointF & {
        return m_wrappee->deltaRef();
    });
    m_deltaV120 = JsPoint::proxy([this]() -> QPointF & {
        return m_wrappee->deltaV120Ref();
    });
}

}