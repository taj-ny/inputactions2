#include "input/SyntheticInputEventEmitter.h"
#include <QObject>
#include <inputactions/input/Input.h>
#include <inputactions/input/InputEvent.h>
#include <inputactions/input/InputEventContext.h>
#include <inputactions/input/InputEventHandler.h>

namespace InputActions
{

Input::Input()
    : m_syntheticInputEventEmitter(std::make_unique<SyntheticInputEventEmitter>(*this))
{
    installInputEventHandler(*m_syntheticInputEventEmitter);
}

Input::~Input() = default;

void Input::installInputEventHandler(InputEventHandler &handler)
{
    auto it = std::upper_bound(m_eventHandlerChain.begin(), m_eventHandlerChain.end(), handler.position(), [](uint32_t position, const auto *handler) {
        return position < handler->position();
    });

    m_eventHandlerChain.insert(it, &handler);
}

void Input::uninstallInputEventHandler(InputEventHandler &handler)
{
    std::erase_if(m_eventHandlerChain, [&handler](const auto *installedHandler) {
        return installedHandler == &handler;
    });
}

std::vector<InputDevice *> Input::devices()
{
    return m_devices;
}

void Input::initialize()
{
    doInitialize();
    m_initialized = true;
}

void Input::reset()
{
    m_initialized = false;
    m_eventHandlerChain.clear();
}

void Input::addDevice(InputDevice &device)
{
    m_devices.push_back(&device);
    Q_EMIT deviceAdded(device);
}

void Input::removeDevice(InputDevice &device)
{
    Q_EMIT deviceRemoved(device);
    std::erase(m_devices, &device);
}

void Input::processEvent(const InputEvent &event)
{
    processEventInternal(event, true);
}

void Input::emitEvent(const InputEvent &event)
{
    m_ignoreEventsFromSource = true;
    doEmitSyntheticEvent(event);
    m_ignoreEventsFromSource = false;
}

bool Input::processEventInternal(const InputEvent &event, bool synthetic, InputEventHandler *start, bool omitStart)
{
#define MAKE_CALLER(_func, _event)           \
    [_event](auto &handler, auto &context) { \
        auto copy = *_event;                 \
        if (handler.event(copy, context)) {  \
            handler._func(copy, context);    \
        }                                    \
                                             \
        if (*_event != copy) {               \
            context.setBlock(true);          \
            context.processEvent(copy);      \
        }                                    \
    }

    std::function<void(InputEventHandler & handler, InputEventContext & context)> caller;
    if (const auto *gestureHoldBeginEvent = dynamic_cast<const GestureHoldBeginEvent *>(&event)) {
        caller = MAKE_CALLER(gestureHoldBegin, gestureHoldBeginEvent);
    } else if (const auto *gestureHoldEndEvent = dynamic_cast<const GestureHoldEndEvent *>(&event)) {
        caller = MAKE_CALLER(gestureHoldEnd, gestureHoldEndEvent);
    } else if (const auto *gesturePinchBeginEvent = dynamic_cast<const GesturePinchBeginEvent *>(&event)) {
        caller = MAKE_CALLER(gesturePinchBegin, gesturePinchBeginEvent);
    } else if (const auto *gesturePinchUpdateEvent = dynamic_cast<const GesturePinchUpdateEvent *>(&event)) {
        caller = MAKE_CALLER(gesturePinchUpdate, gesturePinchUpdateEvent);
    } else if (const auto *gesturePinchEndEvent = dynamic_cast<const GesturePinchEndEvent *>(&event)) {
        caller = MAKE_CALLER(gesturePinchEnd, gesturePinchEndEvent);
    } else if (const auto *gestureSwipeBeginEvent = dynamic_cast<const GestureSwipeBeginEvent *>(&event)) {
        caller = MAKE_CALLER(gestureSwipeBegin, gestureSwipeBeginEvent);
    } else if (const auto *gestureSwipeUpdateEvent = dynamic_cast<const GestureSwipeUpdateEvent *>(&event)) {
        caller = MAKE_CALLER(gestureSwipeUpdate, gestureSwipeUpdateEvent);
    } else if (const auto *gestureSwipeEndEvent = dynamic_cast<const GestureSwipeEndEvent *>(&event)) {
        caller = MAKE_CALLER(gestureSwipeEnd, gestureSwipeEndEvent);
    } else if (const auto *keyboardKeyEvent = dynamic_cast<const KeyboardKeyEvent *>(&event)) {
        caller = MAKE_CALLER(keyboardKey, keyboardKeyEvent);
    } else if (const auto *pointerButtonEvent = dynamic_cast<const PointerButtonEvent *>(&event)) {
        caller = MAKE_CALLER(pointerButton, pointerButtonEvent);
    } else if (const auto *pointerFrameEvent = dynamic_cast<const PointerFrameEvent *>(&event)) {
        caller = MAKE_CALLER(pointerFrame, pointerFrameEvent);
    } else if (const auto *pointerMotionEvent = dynamic_cast<const PointerMotionEvent *>(&event)) {
        caller = MAKE_CALLER(pointerMotion, pointerMotionEvent);
    } else if (const auto *pointerMotionAbsoluteEvent = dynamic_cast<const PointerMotionAbsoluteEvent *>(&event)) {
        caller = MAKE_CALLER(pointerMotionAbsolute, pointerMotionAbsoluteEvent);
    } else if (const auto *pointerScrollContinuousEvent = dynamic_cast<const PointerScrollContinuousEvent *>(&event)) {
        caller = MAKE_CALLER(pointerScrollContinuous, pointerScrollContinuousEvent);
    } else if (const auto *pointerScrollFingerEvent = dynamic_cast<const PointerScrollFingerEvent *>(&event)) {
        caller = MAKE_CALLER(pointerScrollFinger, pointerScrollFingerEvent);
    } else if (const auto *pointerScrollWheelEvent = dynamic_cast<const PointerScrollWheelEvent *>(&event)) {
        caller = MAKE_CALLER(pointerScrollWheel, pointerScrollWheelEvent);
    }

    bool reachedStart = start == nullptr;
    for (auto *handler : m_eventHandlerChain) {
        if (!reachedStart) {
            if (handler == start) {
                reachedStart = true;
                if (omitStart) {
                    continue;
                }
            } else {
                continue;
            }
        }

        InputEventContext context(*this, *handler, synthetic);
        caller(*handler, context);
        if (context.block()) {
            return true;
        }
    }
    return synthetic;
}

bool Input::gestureHoldBegin(InputDevice &sender, uint32_t fingerCount)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    const auto event = std::make_shared<GestureHoldBeginEvent>(sender);
    event->setFingerCount(fingerCount);
    return processEventInternal(*event);
}

bool Input::gestureHoldEnd(InputDevice &sender, bool cancelled)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    const auto event = std::make_shared<GestureHoldEndEvent>(sender);
    event->setCancelled(cancelled);
    return processEventInternal(*event);
}

bool Input::gesturePinchBegin(InputDevice &sender, uint32_t fingerCount)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    const auto event = std::make_shared<GesturePinchBeginEvent>(sender);
    event->setFingerCount(fingerCount);
    return processEventInternal(*event);
}

bool Input::gesturePinchUpdate(InputDevice &sender, double angleDelta, QPointF delta, double scale)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    const auto event = std::make_shared<GesturePinchUpdateEvent>(sender);
    event->setAngleDelta(angleDelta);
    event->setDelta(delta);
    event->setScale(scale);
    return processEventInternal(*event);
}

bool Input::gesturePinchEnd(InputDevice &sender, bool cancelled)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    const auto event = std::make_shared<GesturePinchEndEvent>(sender);
    event->setCancelled(cancelled);
    return processEventInternal(*event);
}

bool Input::gestureSwipeBegin(InputDevice &sender, uint32_t fingerCount)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    const auto event = std::make_shared<GestureSwipeBeginEvent>(sender);
    event->setFingerCount(fingerCount);
    return processEventInternal(*event);
}

bool Input::gestureSwipeUpdate(InputDevice &sender, QPointF delta, QPointF deltaUnaccelerated)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    const auto event = std::make_shared<GestureSwipeUpdateEvent>(sender);
    event->setDelta(delta);
    event->setDeltaUnaccelerated(deltaUnaccelerated);
    return processEventInternal(*event);
}

bool Input::gestureSwipeEnd(InputDevice &sender, bool cancelled)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    const auto event = std::make_shared<GestureSwipeEndEvent>(sender);
    event->setCancelled(cancelled);
    return processEventInternal(*event);
}

bool Input::keyboardKey(InputDevice &sender, uint32_t keySym, uint32_t scanCode, KeyboardKeyState state)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    const auto event = std::make_shared<KeyboardKeyEvent>(sender);
    event->setKeySym(keySym);
    event->setScanCode(scanCode);
    event->setState(state);
    return processEventInternal(*event);
}

bool Input::pointerButton(InputDevice &sender, uint32_t button, bool state)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    const auto event = std::make_shared<PointerButtonEvent>(sender);
    event->setButton(button);
    event->setState(state);
    return processEventInternal(*event);
}

bool Input::pointerFrame(InputDevice &sender)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    const auto event = std::make_shared<PointerFrameEvent>(sender);
    return processEventInternal(*event);
}

bool Input::pointerMotion(InputDevice &sender, QPointF delta, QPointF deltaUnaccelerated)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    const auto event = std::make_shared<PointerMotionEvent>(sender);
    event->setDelta(std::move(delta));
    event->setDeltaUnaccelerated(std::move(delta));
    return processEventInternal(*event);
}

bool Input::pointerMotionAbsolute(InputDevice &sender, QPointF position)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    const auto event = std::make_shared<PointerMotionAbsoluteEvent>(sender);
    event->setPosition(position);
    return processEventInternal(*event);
}

bool Input::pointerScrollContinuous(InputDevice &sender, QPointF delta)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    const auto event = std::make_shared<PointerScrollContinuousEvent>(sender);
    event->setDelta(delta);
    return processEventInternal(*event);
}

bool Input::pointerScrollFinger(InputDevice &sender, QPointF delta)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    const auto event = std::make_shared<PointerScrollFingerEvent>(sender);
    event->setDelta(delta);
    return processEventInternal(*event);
}

bool Input::pointerScrollWheel(InputDevice &sender, QPointF delta, QPointF deltaV120)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    const auto event = std::make_shared<PointerScrollWheelEvent>(sender);
    event->setDelta(delta);
    event->setDeltaV120(deltaV120);
    return processEventInternal(*event);
}

}