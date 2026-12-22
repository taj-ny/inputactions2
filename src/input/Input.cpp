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

void Input::processEvent(const InputEvent &event, InputEventHandler *start, bool skipOne)
{
    processEventInternal(event, true, start, skipOne);
}

bool Input::processEventInternal(const InputEvent &event, bool synthetic, InputEventHandler *start, bool omitStart)
{
    std::function<void(InputEventHandler & handler, InputEventContext & context)> caller;
    if (const auto *gestureHoldBeginEvent = dynamic_cast<const GestureHoldBeginEvent *>(&event)) {
        caller = [gestureHoldBeginEvent](auto &handler, auto &context) {
            handler.gestureHoldBegin(*gestureHoldBeginEvent, context);
        };
    } else if (const auto *gestureSwipeEndEvent = dynamic_cast<const GestureHoldEndEvent *>(&event)) {
        caller = [gestureSwipeEndEvent](auto &handler, auto &context) {
            handler.gestureHoldEnd(*gestureSwipeEndEvent, context);
        };
    } else if (const auto *gestureSwipeBeginEvent = dynamic_cast<const GestureSwipeBeginEvent *>(&event)) {
        caller = [gestureSwipeBeginEvent](auto &handler, auto &context) {
            handler.gestureSwipeBegin(*gestureSwipeBeginEvent, context);
        };
    } else if (const auto *gestureSwipeUpdateEvent = dynamic_cast<const GestureSwipeUpdateEvent *>(&event)) {
        caller = [gestureSwipeUpdateEvent](auto &handler, auto &context) {
            handler.gestureSwipeUpdate(*gestureSwipeUpdateEvent, context);
        };
    } else if (const auto *gestureSwipeEndEvent = dynamic_cast<const GestureSwipeEndEvent *>(&event)) {
        caller = [gestureSwipeEndEvent](auto &handler, auto &context) {
            handler.gestureSwipeEnd(*gestureSwipeEndEvent, context);
        };
    } else if (const auto *keyboardKeyEvent = dynamic_cast<const KeyboardKeyEvent *>(&event)) {
        caller = [keyboardKeyEvent](auto &handler, auto &context) {
            handler.keyboardKey(*keyboardKeyEvent, context);
        };
    } else if (const auto *pointerButtonEvent = dynamic_cast<const PointerButtonEvent *>(&event)) {
        caller = [pointerButtonEvent](auto &handler, auto &context) {
            handler.pointerButton(*pointerButtonEvent, context);
        };
    } else if (const auto *pointerFrameEvent = dynamic_cast<const PointerFrameEvent *>(&event)) {
        caller = [pointerFrameEvent](auto &handler, auto &context) {
            handler.pointerFrame(*pointerFrameEvent, context);
        };
    } else if (const auto *pointerMotionEvent = dynamic_cast<const PointerMotionEvent *>(&event)) {
        caller = [pointerMotionEvent](auto &handler, auto &context) {
            handler.pointerMotion(*pointerMotionEvent, context);
        };
    } else if (const auto *pointerScrollContinuousEvent = dynamic_cast<const PointerScrollContinuousEvent *>(&event)) {
        caller = [pointerScrollContinuousEvent](auto &handler, auto &context) {
            handler.pointerScrollContinuous(*pointerScrollContinuousEvent, context);
        };
    } else if (const auto *pointerScrollFingerEvent = dynamic_cast<const PointerScrollFingerEvent *>(&event)) {
        caller = [pointerScrollFingerEvent](auto &handler, auto &context) {
            handler.pointerScrollFinger(*pointerScrollFingerEvent, context);
        };
    } else if (const auto *pointerScrollWheelEvent = dynamic_cast<const PointerScrollWheelEvent *>(&event)) {
        caller = [pointerScrollWheelEvent](auto &handler, auto &context) {
            handler.pointerScrollWheel(*pointerScrollWheelEvent, context);
        };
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

        InputEventContext context(synthetic);
        handler->event(event, context);
        caller(*handler, context);
        if (context.block()) {
            return true;
        }
    }
    return false;
}

void Input::emitSyntheticEvent(const InputEvent &event)
{
    m_ignoreEventsFromSource = true;
    doEmitSyntheticEvent(event);
    m_ignoreEventsFromSource = false;
}

bool Input::gestureHoldBegin(InputDevice &sender, uint32_t fingerCount)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    GestureHoldBeginEvent event(sender);
    event.setFingerCount(fingerCount);
    return processEventInternal(event);
}

bool Input::gestureHoldEnd(InputDevice &sender, bool cancelled)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    GestureHoldEndEvent event(sender);
    event.setCancelled(cancelled);
    return processEventInternal(event);
}

bool Input::gestureSwipeBegin(InputDevice &sender, uint32_t fingerCount)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    GestureSwipeBeginEvent event(sender);
    event.setFingerCount(fingerCount);
    return processEventInternal(event);
}

bool Input::gestureSwipeUpdate(InputDevice &sender, QPointF delta, QPointF deltaUnaccelerated)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    GestureSwipeUpdateEvent event(sender);
    event.setDelta(delta);
    event.setDeltaUnaccelerated(deltaUnaccelerated);
    return processEventInternal(event);
}

bool Input::gestureSwipeEnd(InputDevice &sender, bool cancelled)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    GestureSwipeEndEvent event(sender);
    event.setCancelled(cancelled);
    return processEventInternal(event);
}

bool Input::keyboardKey(InputDevice &sender, uint32_t key, KeyboardKeyState state)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    KeyboardKeyEvent event(sender);
    event.setKey(key);
    event.setState(state);
    return processEventInternal(event);
}

bool Input::pointerButton(InputDevice &sender, uint32_t button, bool state)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    PointerButtonEvent event(sender);
    event.setButton(button);
    event.setState(state);
    return processEventInternal(event);
}

bool Input::pointerFrame(InputDevice &sender)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    PointerFrameEvent event(sender);
    return processEventInternal(event);
}

bool Input::pointerMotion(InputDevice &sender, QPointF delta, QPointF deltaUnaccelerated)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    PointerMotionEvent event(sender);
    event.setDelta(std::move(delta));
    event.setDeltaUnaccelerated(std::move(delta));
    return processEventInternal(event);
}

bool Input::pointerScrollContinuous(InputDevice &sender, QPointF delta)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    PointerScrollContinuousEvent event(sender);
    event.setDelta(delta);
    return processEventInternal(event);
}

bool Input::pointerScrollFinger(InputDevice &sender, QPointF delta)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    PointerScrollFingerEvent event(sender);
    event.setDelta(delta);
    return processEventInternal(event);
}

bool Input::pointerScrollWheel(InputDevice &sender, QPointF delta, QPointF deltaV120)
{
    if (m_ignoreEventsFromSource) {
        return false;
    }

    PointerScrollWheelEvent event(sender);
    event.setDelta(delta);
    event.setDeltaV120(deltaV120);
    return processEventInternal(event);
}

}