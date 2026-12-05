#include <inputactions/PointF.h>

namespace InputActions
{

PointF::PointF()
    : PointF(0, 0)
{
}

PointF::PointF(double x, double y)
    : m_x(x)
    , m_y(y)
{
}

PointF::PointF(QPointF point)
    : m_x(point.x())
    , m_y(point.y())
{
}

bool PointF::isNull() const
{
    return !m_x && !m_y;
}

bool PointF::operator==(const PointF &other) const
{
    return m_x == other.m_x && m_y == other.m_y;
}

bool PointF::operator!=(const PointF &other) const
{
    return m_x != other.m_x || m_y != other.m_y;
}

PointF PointF::operator+(const PointF &other) const
{
    return {m_x + other.m_x, m_y + other.m_y};
}

PointF PointF::operator-(const PointF &other) const
{
    return {m_x - other.m_x, m_y - other.m_y};
}

PointF &PointF::operator+=(const PointF &other)
{
    m_x += other.m_x;
    m_y += other.m_y;
    return *this;
}

PointF &PointF::operator-=(const PointF &other)
{
    m_x -= other.m_x;
    m_y -= other.m_y;
    return *this;
}

PointF PointF::operator*(double x) const
{
    return {m_x * x, m_y * x};
}

PointF PointF::operator/(double x) const
{
    return {m_x / x, m_y / x};
}

PointF &PointF::operator*=(double x)
{
    m_x *= x;
    m_y *= x;
    return *this;
}

PointF &PointF::operator/=(double x)
{
    m_x /= x;
    m_y /= x;
    return *this;
}

PointF::operator QPointF() const
{
    return QPointF(m_x, m_y);
}

}