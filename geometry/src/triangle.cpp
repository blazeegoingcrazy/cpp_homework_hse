#include "triangle.h"

Circle Triangle::CircumscribedCircle() const
{
    Point a = vertices_[0];
    Point b = vertices_[1];
    Point c = vertices_[2];

    double d = 2.0 * (a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y));

    double a2 = a.x * a.x + a.y * a.y;
    double b2 = b.x * b.x + b.y * b.y;
    double c2 = c.x * c.x + c.y * c.y;

    Point center{
        (a2 * (b.y - c.y) +
         b2 * (c.y - a.y) +
         c2 * (a.y - b.y)) / d,

        (a2 * (c.x - b.x) +
         b2 * (a.x - c.x) +
         c2 * (b.x - a.x)) / d
    };

    double radius = Distance(center, a);

    return Circle(center, radius);
}

Circle Triangle::InscribedCircle() const
{
    Point a = vertices_[0];
    Point b = vertices_[1];
    Point c = vertices_[2];

    double sideA = Distance(b, c);
    double sideB = Distance(a, c);
    double sideC = Distance(a, b);

    double perimeter = sideA + sideB + sideC;

    Point center{
        (sideA * a.x +
         sideB * b.x +
         sideC * c.x) / perimeter,

        (sideA * a.y +
         sideB * b.y +
         sideC * c.y) / perimeter
    };

    double radius = 2.0 * Area() / perimeter;

    return Circle(center, radius);
}

Point Triangle::Centroid() const
{
    return Point{
        (vertices_[0].x + vertices_[1].x +
         vertices_[2].x) / 3.0,

        (vertices_[0].y + vertices_[1].y +
         vertices_[2].y) / 3.0
    };
}

Point Triangle::Orthocenter() const
{
    Point center = CircumscribedCircle().Center();

    return Point{
        vertices_[0].x + vertices_[1].x +
        vertices_[2].x - 2.0 * center.x,

        vertices_[0].y + vertices_[1].y +
        vertices_[2].y - 2.0 * center.y
    };
}

Line Triangle::EulerLine() const
{
    Point center = CircumscribedCircle().Center();
    Point orthocenter = Orthocenter();

    return Line(center, orthocenter);
}

Circle Triangle::NinePointsCircle() const
{
    Circle circumscribed = CircumscribedCircle();

    Point o = circumscribed.Center();
    Point h = Orthocenter();

    Point center{
        (o.x + h.x) / 2.0,
        (o.y + h.y) / 2.0
    };

    return Circle(center, circumscribed.Radius() / 2.0);
}
