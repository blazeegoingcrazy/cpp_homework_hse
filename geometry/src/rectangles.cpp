#include "rectangles.h"

Point Rectangle::Center() const
{
    return Point{
        (vertices_[0].x + vertices_[2].x) / 2.0,
        (vertices_[0].y + vertices_[2].y) / 2.0
    };
}

std::pair<Line, Line> Rectangle::Diagonals() const
{
    return {
        Line(vertices_[0], vertices_[2]),
        Line(vertices_[1], vertices_[3])
    };
}

Circle Square::CircumscribedCircle() const
{
    double radius = Distance(vertices_[0], vertices_[2]) / 2.0;

    return Circle(Center(), radius);
}

Circle Square::InscribedCircle() const
{
    double radius = Distance(vertices_[0], vertices_[1]) / 2.0;

    return Circle(Center(), radius);
}
