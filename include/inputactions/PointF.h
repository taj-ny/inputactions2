#pragma once

#include <QObject>
#include <QPointF>
#include <inputactions/inputactions_export.h>

namespace InputActions
{

class INPUTACTIONS_EXPORT PointF
{
public:
    PointF();
    PointF(double x, double y);
    PointF(QPointF point);

    double x() const { return m_x; }
    void setX(double value) { m_x = value; }

    double y() const { return m_y; }
    void setY(double value) { m_y = value; }

    bool isNull() const;

    bool operator==(const PointF &other) const;
    bool operator!=(const PointF &other) const;

    PointF operator+(const PointF &other) const;
    PointF operator-(const PointF &other) const;

    PointF &operator+=(const PointF &other);
    PointF &operator-=(const PointF &other);

    PointF operator*(double x) const;
    PointF operator/(double x) const;

    PointF &operator*=(double x);
    PointF &operator/=(double x);

    operator QPointF() const;

private:
    double m_x;
    double m_y;
};

}

Q_DECLARE_METATYPE(InputActions::PointF)