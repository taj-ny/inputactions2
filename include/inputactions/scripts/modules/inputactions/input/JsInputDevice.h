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
    JsInputDevice(std::shared_ptr<InputDevice> wrappee);

    QString name() const;

    std::shared_ptr<InputDevice> wrappee() const { return m_wrappee; }

private:
    std::shared_ptr<InputDevice> m_wrappee;
};

}