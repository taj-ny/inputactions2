#pragma once

#include <QJSValue>
#include <QObject>
#include <inputactions/inputactions_export.h>

namespace Andromeda
{
class Engine;
}

namespace InputActions
{

class InputDevice;

/**
 * This type has exactly one JS wrapper to allow for object comparison.
 */
class INPUTACTIONS_EXPORT JsInputDevice : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString name READ name)

public:
    JsInputDevice(InputDevice &wrappee, Andromeda::Engine &engine);

    QString name() const;

    InputDevice &wrappee() const { return m_wrappee; }
    QJSValue jsValue() const { return m_jsValue; }

private:
    InputDevice &m_wrappee;
    QJSValue m_jsValue;
};

}