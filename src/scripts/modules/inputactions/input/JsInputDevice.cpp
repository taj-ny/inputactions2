#include <andromeda/Engine.h>
#include <inputactions/input/InputDevice.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputDevice.h>

namespace InputActions
{

JsInputDevice::JsInputDevice(InputDevice &wrappee, Andromeda::Engine &engine)
    : m_wrappee(wrappee)
{
    QJSEngine::setObjectOwnership(this, QJSEngine::CppOwnership);
    m_jsValue = engine.qtEngine().newQObject(this);
}

QString JsInputDevice::name() const
{
    return m_wrappee.name();
}

QJSValue JsInputDevice::keyboard() const
{
    return m_wrappee.keyboard() ? QJSValue(true) : QJSValue::SpecialValue::NullValue;
}

QJSValue JsInputDevice::pointer() const
{
    return m_wrappee.pointer() ? QJSValue(true) : QJSValue::SpecialValue::NullValue;
}

QJSValue JsInputDevice::switchDevice() const
{
    return m_wrappee.switchDevice() ? QJSValue(true) : QJSValue::SpecialValue::NullValue;
}

QJSValue JsInputDevice::tabletPad() const
{
    return m_wrappee.tabletPad() ? QJSValue(true) : QJSValue::SpecialValue::NullValue;
}

QJSValue JsInputDevice::tabletTool() const
{
    return m_wrappee.tabletTool() ? QJSValue(true) : QJSValue::SpecialValue::NullValue;
}

QJSValue JsInputDevice::touch() const
{
    return m_wrappee.touch() ? QJSValue(true) : QJSValue::SpecialValue::NullValue;
}

QJSValue JsInputDevice::touchpad() const
{
    return m_wrappee.touchpad() ? QJSValue(true) : QJSValue::SpecialValue::NullValue;
}

}