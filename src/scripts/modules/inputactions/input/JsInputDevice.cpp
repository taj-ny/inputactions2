#include <inputactions/input/InputDevice.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputDevice.h>

namespace InputActions
{

JsInputDevice::JsInputDevice(std::shared_ptr<InputDevice> wrappee)
    : m_wrappee(wrappee)
{
}

QString JsInputDevice::name() const
{
    return m_wrappee->name();
}

}