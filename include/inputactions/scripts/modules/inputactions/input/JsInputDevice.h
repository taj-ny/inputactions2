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
    JsInputDevice(std::shared_ptr<InputDevice> parent);

    const QString &name() const;

    const std::shared_ptr<InputDevice> &parent() const { return m_parent; }

private:
    std::shared_ptr<InputDevice> m_parent;
};

}