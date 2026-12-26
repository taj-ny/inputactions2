#pragma once

#include <QTimer>
#include <inputactions/inputactions_export.h>
#include <linux/input-event-codes.h>
#include <set>

namespace InputActions
{

class InputDevice;
class InputEvent;
class InputEventContext;
class InputEventHandler;
class SyntheticInputEventEmitter;

struct InstalledInputEventHandler;

enum class KeyboardKeyState;

class INPUTACTIONS_EXPORT Input : public QObject
{
    Q_OBJECT

public:
    Input();
    ~Input() override;

    void installInputEventHandler(InputEventHandler &handler);
    void uninstallInputEventHandler(InputEventHandler &handler);

    /**
     * Emits the specified input event without sending it through the handler chain.
     */
    void emitEvent(const InputEvent &event);
    /**
     * Sends the specified input event through the handler chain then emits it if not blocked.
     */
    void processEvent(const InputEvent &event);

    /**
     * Detects and adds devices.
     */
    void initialize();

    bool initialized() const { return m_initialized; }
    std::vector<InputDevice *> devices();

    /**
     * Removes all event handlers, devices and custom properties. Backend must be initialized in order to be used again.
     * @see initialize
     */
    virtual void reset();

Q_SIGNALS:
    void deviceAdded(InputDevice &device);
    void deviceRemoved(InputDevice &device);

protected:
    bool gestureHoldBegin(InputDevice &sender, uint32_t fingerCount);
    bool gestureHoldEnd(InputDevice &sender, bool cancelled);

    bool gesturePinchBegin(InputDevice &sender, uint32_t fingerCount);
    bool gesturePinchUpdate(InputDevice &sender, double angleDelta, QPointF delta, double scale);
    bool gesturePinchEnd(InputDevice &sender, bool cancelled);

    bool gestureSwipeBegin(InputDevice &sender, uint32_t fingerCount);
    bool gestureSwipeUpdate(InputDevice &sender, QPointF delta, QPointF deltaUnaccelerated);
    bool gestureSwipeEnd(InputDevice &sender, bool cancelled);

    bool keyboardKey(InputDevice &sender, uint32_t keySym, uint32_t scanCode, KeyboardKeyState state);

    bool pointerButton(InputDevice &sender, uint32_t button, bool state);
    bool pointerFrame(InputDevice &sender);
    bool pointerMotion(InputDevice &sender, QPointF delta, QPointF deltaUnaccelerated);
    bool pointerMotionAbsolute(InputDevice &sender, QPointF position);
    bool pointerScrollContinuous(InputDevice &sender, QPointF delta);
    bool pointerScrollFinger(InputDevice &sender, QPointF delta);
    bool pointerScrollWheel(InputDevice &sender, QPointF delta, QPointF deltaV120);

    virtual void doEmitSyntheticEvent(const InputEvent &event) = 0;

    virtual void doInitialize() {}

    void addDevice(InputDevice &device);
    void removeDevice(InputDevice &device);

private:
    bool processEventInternal(const InputEvent &event, bool synthetic = false, InputEventHandler *start = {}, bool skipOne = true);

    bool m_initialized{};
    bool m_ignoreEventsFromSource{};
    std::vector<InputEventHandler *> m_eventHandlerChain;
    std::vector<InputDevice *> m_devices;
    std::unique_ptr<SyntheticInputEventEmitter> m_syntheticInputEventEmitter;

    friend class InputEventContext;
};

}