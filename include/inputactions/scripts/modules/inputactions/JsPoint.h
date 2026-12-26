#pragma once

#include <QObject>
#include <QPointF>
#include <inputactions/inputactions_export.h>
#include <variant>

namespace InputActions
{

class INPUTACTIONS_EXPORT JsPoint
{
    Q_GADGET

    Q_PROPERTY(double x READ x WRITE setX)
    Q_PROPERTY(double y READ y WRITE setY)

public:
    Q_INVOKABLE JsPoint() = default;
    Q_INVOKABLE JsPoint(double x, double y);
    JsPoint(QPointF point);

    static JsPoint proxy(std::function<QPointF &()> point);

    double x() const;
    void setX(double value);

    double y() const;
    void setY(double value);

    operator QPointF() const;

private:
    QPointF &point();
    const QPointF &point() const;

    std::variant<QPointF, std::function<QPointF &()>> m_point;
};

}

Q_DECLARE_METATYPE(InputActions::JsPoint)