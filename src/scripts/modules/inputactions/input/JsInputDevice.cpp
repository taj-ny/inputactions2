#include "JsInputDevice.h"
#include <inputactions/input/InputDevice.h>

namespace InputActions
{

JsInputDevice::JsInputDevice(std::shared_ptr<InputDevice> parent)
    : m_parent(std::move(parent))
{
}

const QString &JsInputDevice::name() const
{
    return m_parent->name();
}

}