#include <inputactions/scripts/modules/inputactions/JsPoint.h>

namespace InputActions
{

JsPoint::JsPoint(double x, double y)
    : m_point(QPointF(x, y))
{
}

JsPoint::JsPoint(QPointF point)
    : m_point(std::move(point))
{
}

JsPoint JsPoint::proxy(std::function<QPointF &()> point)
{
    JsPoint result;
    result.m_point = point;
    return result;
}

double JsPoint::x() const
{
    return point().x();
}

void JsPoint::setX(double value)
{
    point().setX(value);
}

double JsPoint::y() const
{
    return point().y();
}

void JsPoint::setY(double value)
{
    point().setY(value);
}

JsPoint::operator QPointF() const
{
    return point();
}

template<class... Ts>
struct overloads : Ts...
{
    using Ts::operator()...;
};

QPointF &JsPoint::point()
{
    return std::visit(overloads{[](QPointF &point) -> QPointF & {
                                    return point;
                                },
                                [](std::function<QPointF &()> func) -> QPointF & {
                                    return func();
                                }},
                      m_point);
}

const QPointF &JsPoint::point() const
{
    return std::visit(overloads{[](const QPointF &point) -> const QPointF & {
                                    return point;
                                },
                                [](std::function<QPointF &()> func) -> const QPointF & {
                                    return func();
                                }},
                      m_point);
}

}