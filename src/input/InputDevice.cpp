#include <inputactions/input/InputDevice.h>

namespace InputActions
{

InputDevice::InputDevice(QString name, bool isKeyboard, bool isPointer, bool isSwitch, bool isTabletPad, bool isTabletTool, bool isTouch, bool isTouchpad)
    : m_name(name)
    , m_isKeyboard(isKeyboard)
    , m_isPointer(isPointer)
    , m_isSwitch(isSwitch)
    , m_isTabletPad(isTabletPad)
    , m_isTabletTool(isTabletTool)
    , m_isTouch(isTouch)
    , m_isTouchpad(isTouchpad)
{
}

}