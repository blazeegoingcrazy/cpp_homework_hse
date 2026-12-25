#pragma once

#include "hard_geometry.h"

class Ellipse : public Shape {
public:
    // Конструктор
    Ellipse(const Point& focus1, const Point& focus2, double sumka)
        : focus1_(focus1), focus2_(focus2), a_(sumka / 2.0)
    {
    }

    // Свои методы
	std::pair<Point, Point> Focuses() const;
	std::pair<Line, Line> Directrices() const;
	double Eccentricity() const;
	Point Center() const;

    // Наследуемые методы
    double Perimeter() const override;
    double Area() const override;

    bool operator==(const Shape& another) const override;
    bool operator!=(const Shape& another) const {
        return !this->operator==(another);
    }
    bool IsCongruentTo(const Shape& another) const override;
    bool IsSimilarTo(const Shape& another) const override;

    bool ContainsPoint(const Point& point) const override;

    void Rotate(const Point& center, double angle) override;
    void Reflect(const Point& center) override;
    void Reflect(const Line& axis) override;
    void Scale(const Point& center, double coefficient) override;

protected:
    Point focus1_;
    Point focus2_;
    double a_;

private:
    double GetC() const;
    double GetB() const;
};

class Circle : public Ellipse {
public:
    // Конструктор
    Circle(const Point& point, double radius)
        : Ellipse(point, point, 2.0 * radius)
    {
    }

    // Свои методы
    double Radius() const;
};