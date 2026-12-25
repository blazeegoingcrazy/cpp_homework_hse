#pragma once

#include "hard_geometry.h"
#include "circles.h"

class Triangle : public Polygon {
public:
	// Коснтруктор
	Triangle(const Point& a,
		const Point& b,
		const Point& c)
		: Polygon({a, b, c})
	{
	}

	// Свои методы
	Circle CircumscribedCircle() const;
	Circle InscribedCircle() const;
	Point Centroid() const;
	Point Orthocenter() const;
	Line EulerLine() const;
	Circle NinePointsCircle() const;
};