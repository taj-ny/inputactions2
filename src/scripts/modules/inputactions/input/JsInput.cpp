#include <andromeda/signals/Signal.h>
#include <inputactions/input/Input.h>
#include <inputactions/scripts/modules/inputactions/input/JsInput.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputDevice.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputEvent.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputEventHandler.h>

namespace InputActions
{

JsInput::JsInput(Input &wrappee, Andromeda::Engine &engine)
    : m_wrappee(wrappee)
    , m_deviceAddedSignal(new Andromeda::Signal(this, engine))
    , m_deviceRemovedSignal(new Andromeda::Signal(this, engine))
    , m_engine(engine)
{
    connect(&m_wrappee, &Input::deviceAdded, this, &JsInput::onDeviceAdded);
    connect(&m_wrappee, &Input::deviceRemoved, this, &JsInput::onDeviceRemoved);
}

JsInput::~JsInput() = default;

void JsInput::installInputEventHandler(const QJSValue &handler, uint32_t position)
{
    auto eventHandler = std::make_unique<JsInputEventHandler>(handler, *this, m_engine);
    eventHandler->initialize();
    m_wrappee.installInputEventHandler(*eventHandler, position);
    m_eventHandlers.push_back(std::move(eventHandler));
}

void JsInput::uninstallInputEventHandler(const QJSValue &handler)
{
    std::erase_if(m_eventHandlers, [this, handler](const auto &eventHandler) {
        if (eventHandler->object().strictlyEquals(handler)) {
            m_wrappee.uninstallInputEventHandler(*eventHandler);
            return true;
        }
        return false;
    });
}

void JsInput::processEvent(QJSValue event, QJSValue startObject, bool skipOne)
{
    InputEventHandler *start{};
    if (!startObject.isUndefined()) {
        for (const auto &handler : m_eventHandlers) {
            if (handler->object().strictlyEquals(startObject)) {
                start = handler.get();
            }
        }
    }

    const auto variant = event.toVariant();
    const auto &actualEvent = *static_cast<const JsInputEvent *>(variant.data());
    m_wrappee.processEvent(actualEvent.wrappee(), start, skipOne);
}

JsInputDevice *JsInput::wrapperForDevice(InputDevice &device)
{
    return m_devices[&device];
}

QJSValue JsInput::devices() const
{
    auto result = m_engine.qtEngine().newArray(m_devices.size());
    size_t i{};
    for (const auto &[_, device] : m_devices) {
        result.setProperty(i++, device->jsValue());
    }
    return result;
}

void JsInput::onDeviceAdded(InputDevice &device)
{
    auto *wrapper = new JsInputDevice(device, m_engine);
    m_devices[&device] = wrapper;
    m_deviceAddedSignal->emit(wrapper->jsValue());
}

void JsInput::onDeviceRemoved(InputDevice &device)
{
    auto *wrapper = m_devices[&device];
    m_devices.erase(&device);
    m_deviceRemovedSignal->emit(wrapper->jsValue());
    wrapper->deleteLater();
}

}