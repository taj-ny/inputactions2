#pragma once

#include <QObject>
#include <inputactions/inputactions_export.h>

namespace InputActions
{

Q_NAMESPACE
Q_NAMESPACE_EXPORT(INPUTACTIONS_EXPORT)

enum class KeyboardKeyState
{
    Released = 0,
    Pressed = 1,
    Repeated = 2,
};
Q_ENUM_NS(KeyboardKeyState)

}