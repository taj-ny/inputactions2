#pragma once

#include <QObject>
#include <inputactions/inputactions_export.h>

namespace InputActions
{

class InputDevice;

class INPUTACTIONS_EXPORT JsInputDevice : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString name READ name)

public:
    JsInputDevice(InputDevice &wrappee);

    QString name() const;

    InputDevice &wrappee() const { return m_wrappee; }

private:
    InputDevice &m_wrappee;
};

}