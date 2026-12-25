#include "circles.h"

#include <numbers>

double Ellipse::GetC() const {
    return Distance(focus1_, focus2_) / 2.0;
}

double Ellipse::GetB() const {
    double c = GetC();
    return std::sqrt(a_ * a_ - c * c);
}

std::pair<Point, Point> Ellipse::Focuses() const {
    return {focus1_, focus2_};
}

Point Ellipse::Center() const {
    return {
        (focus1_.x + focus2_.x) / 2.0,
        (focus1_.y + focus2_.y) / 2.0
    };
}

double Ellipse::Eccentricity() const {
    return GetC() / a_;
}

std::pair<Line, Line> Ellipse::Directrices() const {
    double e = Eccentricity();

    Point center = Center();

    double length = Distance(focus1_, focus2_);

    double ux = (focus2_.x - focus1_.x) / length;
    double uy = (focus2_.y - focus1_.y) / length;

    double d = a_ / e;

    Point p1 = {
        center.x + ux * d,
        center.y + uy * d
    };

    Point p2 = {
        center.x - ux * d,
        center.y - uy * d
    };

    return {
        Line(p1, Point{p1.x - uy, p1.y + ux}),
        Line(p2, Point{p2.x - uy, p2.y + ux})
    };
}

double Ellipse::Area() const {
    return std::numbers::pi * a_ * GetB();
}

double Ellipse::Perimeter() const {
    double b = GetB();

    double h = (a_ - b) / (a_ + b);
    h *= h;

    return std::numbers::pi * (a_ + b) *
        (1.0 + 3.0 * h /
            (10.0 + std::sqrt(4.0 - 3.0 * h)));
}

bool Ellipse::operator==(const Shape& another) const {
    const Ellipse* other = dynamic_cast<const Ellipse*>(&another);

    if (other == nullptr) {
        return false;
    }

    bool sameFocuses = (focus1_ == other->focus1_ && focus2_ == other->focus2_) 
        || (focus1_ == other->focus2_ && focus2_ == other->focus1_);

    return sameFocuses && std::abs(a_ - other->a_) <= 1e-8;
}

bool Ellipse::IsCongruentTo(const Shape& another) const {
    const Ellipse* other = dynamic_cast<const Ellipse*>(&another);

    if (other == nullptr) {
        return false;
    }

    return std::abs(a_ - other->a_) <= 1e-8 && std::abs(GetB() - other->GetB()) <= 1e-8;
}

bool Ellipse::IsSimilarTo(const Shape& another) const {
    const Ellipse* other = dynamic_cast<const Ellipse*>(&another);

    if (other == nullptr) {
        return false;
    }

    return std::abs(Eccentricity() - other->Eccentricity()) <= 1e-8;
}

bool Ellipse::ContainsPoint(const Point& point) const {
    return Distance(point, focus1_) + Distance(point, focus2_) <= 2.0 * a_ + 1e-8;
}

void Ellipse::Rotate(const Point& center, double angle) {
    double radians = angle * std::numbers::pi / 180.0;

    double cosA = std::cos(radians);
    double sinA = std::sin(radians);

    // чтобы не дублировать для двух фокусов
    auto rotatePoint = [&](Point& point) {
        double x = point.x - center.x;
        double y = point.y - center.y;

        point.x = center.x + x * cosA - y * sinA;
        point.y = center.y + x * sinA + y * cosA;
    };

    rotatePoint(focus1_);
    rotatePoint(focus2_);
}

void Ellipse::Reflect(const Point& center) {
    focus1_.x = 2.0 * center.x - focus1_.x;
    focus1_.y = 2.0 * center.y - focus1_.y;

    focus2_.x = 2.0 * center.x - focus2_.x;
    focus2_.y = 2.0 * center.y - focus2_.y;
}

void Ellipse::Reflect(const Line& axis) {
    auto reflectPoint = [&](Point& point) {
        double d = axis.GetLineA() * point.x + axis.GetLineB() * point.y + axis.GetLineC();

        point.x -= 2.0 * axis.GetLineA() * d;
        point.y -= 2.0 * axis.GetLineB() * d;
    };

    reflectPoint(focus1_);
    reflectPoint(focus2_);
}

void Ellipse::Scale(const Point& center, double coefficient) {
    auto scalePoint = [&](Point& point) {
        point.x = center.x + coefficient * (point.x - center.x);
        point.y = center.y + coefficient * (point.y - center.y);
    };

    scalePoint(focus1_);
    scalePoint(focus2_);

    a_ *= std::abs(coefficient);
}

double Circle::Radius() const
{
    return a_;
}
