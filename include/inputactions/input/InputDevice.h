#pragma once

#include <QString>
#include <inputactions/inputactions_export.h>

namespace InputActions
{

class INPUTACTIONS_EXPORT InputDevice
{
public:
    /**
     * @param name Full name of the device.
     */
    InputDevice(QString name);
    virtual ~InputDevice();

    const QString &name() const { return m_name; }

private:
    QString m_name;
};

}