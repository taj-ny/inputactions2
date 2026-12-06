#include <inputactions/input/InputDevice.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputDevice.h>

namespace InputActions
{

JsInputDevice::JsInputDevice(std::shared_ptr<InputDevice> parent)
    : m_parent(parent)
{
}

QString JsInputDevice::name() const
{
    return m_parent->name();
}

}