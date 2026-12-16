#pragma once

#include <QObject>
#include <QString>
#include <inputactions/inputactions_export.h>

namespace InputActions
{

class INPUTACTIONS_EXPORT InputDevice : public QObject
{
    Q_OBJECT

public:
    /**
     * @param name Full name of the device.
     */
    InputDevice(QString name);

    QString name() const { return m_name; }

private:
    QString m_name;
};

}