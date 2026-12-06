#include "input/SyntheticInputEventEmitter.h"
#include <QObject>
#include <inputactions/input/InputBackend.h>
#include <inputactions/input/InputEvent.h>
#include <inputactions/input/InputEventContext.h>
#include <inputactions/input/InputEventHandler.h>

namespace InputActions
{

struct InstalledInputEventHandler
{
    InputEventHandler &handler;
    uint32_t position;
};

InputBackend::InputBackend()
    : m_syntheticInputEventEmitter(std::make_unique<SyntheticInputEventEmitter>(*this))
{
    installInputEventHandler(*m_syntheticInputEventEmitter, UINT32_MAX);
}

InputBackend::~InputBackend() = default;

void InputBackend::installInputEventHandler(InputEventHandler &handler, uint32_t position)
{
    auto it = std::upper_bound(m_eventHandlerChain.begin(), m_eventHandlerChain.end(), position, [](uint32_t position, const auto &handler) {
        return handler->position < position;
    });

    m_eventHandlerChain.insert(it, std::make_unique<InstalledInputEventHandler>(InstalledInputEventHandler{.handler = handler, .position = position}));
}

void InputBackend::uninstallInputEventHandler(InputEventHandler &handler)
{
    std::erase_if(m_eventHandlerChain, [handler](const auto &installedHandler) {
        return &installedHandler->handler == &handler;
    });
}

std::vector<InputDevice *> InputBackend::devices()
{
    return m_devices;
}

void InputBackend::initialize()
{
    doInitialize();
    m_initialized = true;
}

void InputBackend::reset()
{
    m_initialized = false;
    m_eventHandlerChain.clear();
}

void InputBackend::addDevice(InputDevice *device)
{
    m_devices.push_back(device);
}

void InputBackend::removeDevice(const InputDevice *device)
{
    std::erase(m_devices, device);
}

void InputBackend::processEvent(const InputEvent &event, InputEventHandler *start, bool skipOne)
{
    processEventInternal(event, true, start, skipOne);
}

bool InputBackend::processEventInternal(const InputEvent &event, bool synthetic, InputEventHandler *start, bool omitStart)
{
    std::function<void(InputEventHandler & handler, InputEventContext & context)> caller;
    if (const auto *keyboardKeyEvent = dynamic_cast<const KeyboardKeyEvent *>(&event)) {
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
    }

    bool reachedStart = start == nullptr;
    for (const auto &installedHandler : m_eventHandlerChain) {
        if (!reachedStart) {
            if (&installedHandler->handler == start) {
                reachedStart = true;
                if (omitStart) {
                    continue;
                }
            } else {
                continue;
            }
        }

        InputEventContext context(synthetic);
        installedHandler->handler.event(event, context);
        caller(installedHandler->handler, context);
        if (context.block()) {
            return true;
        }
    }
    return false;
}

void InputBackend::emitSyntheticEvent(const InputEvent &event)
{
    m_ignoreEventsFromSource = true;
    doEmitSyntheticEvent(event);
    m_ignoreEventsFromSource = false;
}

bool InputBackend::keyboardKey(std::shared_ptr<InputDevice> sender, uint32_t key, bool state)
{
    if (shouldIgnoreEvent(sender)) {
        return false;
    }

    KeyboardKeyEvent event(sender);
    event.setKey(key);
    event.setState(state);
    return processEventInternal(event);
}

bool InputBackend::pointerButton(std::shared_ptr<InputDevice> sender, uint32_t button, bool state)
{
    if (shouldIgnoreEvent(sender)) {
        return false;
    }

    PointerButtonEvent event(sender);
    event.setButton(button);
    event.setState(state);
    return processEventInternal(event);
}

bool InputBackend::pointerFrame(std::shared_ptr<InputDevice> sender)
{
    if (shouldIgnoreEvent(sender)) {
        return false;
    }

    PointerFrameEvent event(sender);
    return processEventInternal(event);
}

bool InputBackend::pointerMotion(std::shared_ptr<InputDevice> sender, QPointF delta, QPointF deltaUnaccelerated)
{
    if (shouldIgnoreEvent(sender)) {
        return false;
    }

    PointerMotionEvent event(sender);
    event.setDelta(std::move(delta));
    event.setDeltaUnaccelerated(std::move(delta));
    return processEventInternal(event);
}

bool InputBackend::shouldIgnoreEvent(std::shared_ptr<InputDevice> sender)
{
    return m_ignoreEventsFromSource || !sender;
}

}