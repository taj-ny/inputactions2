#pragma once

#include <QJSValue>
#include <QObject>
#include <inputactions/inputactions_export.h>

namespace Andromeda
{
class Engine;
class Signal;
}

namespace InputActions
{

class Input;
class InputDevice;
class JsInputDevice;
class JsInputEvent;
class JsInputEventHandler;

class INPUTACTIONS_EXPORT JsInput : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QJSValue devices READ devices)

    Q_PROPERTY(Andromeda::Signal *deviceAdded READ deviceAddedSignal)
    Q_PROPERTY(Andromeda::Signal *deviceRemoved READ deviceRemovedSignal)

public:
    JsInput(Input &wrappee, Andromeda::Engine &engine);
    ~JsInput();

    QJSValue devices() const;

    Andromeda::Signal *deviceAddedSignal() const { return m_deviceAddedSignal; }
    Andromeda::Signal *deviceRemovedSignal() const { return m_deviceRemovedSignal; }

    Q_INVOKABLE void installInputEventHandler(const QJSValue &handler, uint32_t position);
    Q_INVOKABLE void uninstallInputEventHandler(const QJSValue &handler);

    Q_INVOKABLE void processEvent(QJSValue event, QJSValue startObject = QJSValue::UndefinedValue, bool skipOne = false);

    JsInputDevice *wrapperForDevice(InputDevice &device);

private:
    void onDeviceAdded(InputDevice &device);
    void onDeviceRemoved(InputDevice &device);

    std::vector<std::unique_ptr<JsInputEventHandler>> m_eventHandlers;
    Input &m_wrappee;

    std::map<InputDevice *, JsInputDevice *> m_devices;
    Andromeda::Signal *m_deviceAddedSignal;
    Andromeda::Signal *m_deviceRemovedSignal;

    Andromeda::Engine &m_engine;
};

}

Q_MOC_INCLUDE("andromeda/signals/Signal.h")