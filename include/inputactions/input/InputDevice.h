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
    InputDevice(QString name, bool isKeyboard, bool isPointer, bool isSwitch, bool isTabletPad, bool isTabletTool, bool isTouch, bool isTouchpad);

    QString name() const { return m_name; }

    /**
     * A non-zero pointer if the device is a keyboard or nullptr if it is not.
     */
    void *keyboard() const { return reinterpret_cast<void *>(m_isKeyboard); }
    /**
     * A non-zero pointer if the device is a pointer or nullptr if it is not.
     */
    void *pointer() const { return reinterpret_cast<void *>(m_isPointer); }
    /**
     * A non-zero pointer if the device is a switch or nullptr if it is not.
     */
    void *switchDevice() const { return reinterpret_cast<void *>(m_isSwitch); }
    /**
     * A non-zero pointer if the device is a tablet pad or nullptr if it is not.
     */
    void *tabletPad() const { return reinterpret_cast<void *>(m_isTabletPad); }
    /**
     * A non-zero pointer if the device is a tablet tool or nullptr if it is not.
     */
    void *tabletTool() const { return reinterpret_cast<void *>(m_isTabletTool); }
    /**
     * A non-zero pointer if the device is a touch device or nullptr if it is not.
     */
    void *touch() const { return reinterpret_cast<void *>(m_isTouch); }
    /**
     * A non-zero pointer if the device is a touchpad or nullptr if it is not.
     */
    void *touchpad() const { return reinterpret_cast<void *>(m_isTouchpad); }

private:
    QString m_name;

    bool m_isKeyboard;
    bool m_isPointer;
    bool m_isSwitch;
    bool m_isTabletPad;
    bool m_isTabletTool;
    bool m_isTouch;
    bool m_isTouchpad;
};

}