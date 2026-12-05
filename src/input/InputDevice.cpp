#include <inputactions/input/InputDevice.h>

namespace InputActions
{

InputDevice::InputDevice(QString name)
    : m_name(std::move(name))
{
}

InputDevice::~InputDevice() = default;

}