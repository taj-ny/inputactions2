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

    Q_PROPERTY(QJSValue keyboard READ keyboard)
    Q_PROPERTY(QJSValue pointer READ pointer)
    Q_PROPERTY(QJSValue switch READ switchDevice)
    Q_PROPERTY(QJSValue tabletPad READ tabletPad)
    Q_PROPERTY(QJSValue tabletTool READ tabletTool)
    Q_PROPERTY(QJSValue touch READ touch)
    Q_PROPERTY(QJSValue touchpad READ touchpad)

public:
    JsInputDevice(InputDevice &wrappee, Andromeda::Engine &engine);

    QString name() const;

    QJSValue keyboard() const;
    QJSValue pointer() const;
    QJSValue switchDevice() const;
    QJSValue tabletPad() const;
    QJSValue tabletTool() const;
    QJSValue touch() const;
    QJSValue touchpad() const;

    InputDevice &wrappee() const { return m_wrappee; }
    QJSValue jsValue() const { return m_jsValue; }

private:
    InputDevice &m_wrappee;
    QJSValue m_jsValue;
};

}