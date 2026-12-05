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

class INPUTACTIONS_EXPORT InputBackend : public QObject
{
    Q_OBJECT

public:
    InputBackend();
    ~InputBackend() override;

    void installInputEventHandler(InputEventHandler &handler, uint32_t position);
    void uninstallInputEventHandler(InputEventHandler &handler);

    void processEvent(const InputEvent &event, InputEventHandler *start = {}, bool omitStart = true);

    virtual void emitSyntheticEvent(const InputEvent &event) = 0;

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

    void addDevice(InputDevice *device);

protected:
    bool keyboardKey(std::shared_ptr<InputDevice> sender, uint32_t key, bool state);
    bool pointerButton(std::shared_ptr<InputDevice> sender, uint32_t button, bool state);
    bool pointerFrame(std::shared_ptr<InputDevice> sender);

    virtual void doInitialize() {}
    virtual void removeDevice(const InputDevice *device);

private:
    bool processEventInternal(const InputEvent &event, bool synthetic = false, InputEventHandler *start = {}, bool skipOne = false);

    bool m_initialized{};
    bool m_ignoreCompositorEvents{};
    std::vector<std::unique_ptr<InstalledInputEventHandler>> m_eventHandlerChain;
    std::vector<InputDevice *> m_devices;
    std::unique_ptr<SyntheticInputEventEmitter> m_syntheticInputEventEmitter;
};

}