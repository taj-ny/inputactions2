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

}