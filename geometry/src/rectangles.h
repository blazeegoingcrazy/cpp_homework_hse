#pragma once

#include "hard_geometry.h"
#include "circles.h"

class Rectangle : public Polygon {
public:
	// Конструктор
	Rectangle(const Point& point1, const Point& point2, double coefficient)
		: Polygon({})
	{
		if (coefficient < 1.0) {
			coefficient = 1.0 / coefficient;
		}

		double dx = point2.x - point1.x;
		double dy = point2.y - point1.y;

		double denominator = 1.0 + coefficient * coefficient;

		double x = (dx - coefficient * dy) / denominator;
		double y = (dy + coefficient * dx) / denominator;

		Point p2 = {point1.x + x, point1.y + y};
		Point p4 = {point2.x - x, point2.y - y};

		vertices_ = {point1, p2, point2, p4};
	}

	// Свои методы
	Point Center() const;
	std::pair<Line, Line> Diagonals() const;
};

class Square : public Rectangle {
public:
	// Конструктор
	Square(const Point& point1, const Point& point2)
		: Rectangle(point1, point2, 1.0)
	{
	}

	// Свои методы
	Circle CircumscribedCircle() const;
	Circle InscribedCircle() const;
};