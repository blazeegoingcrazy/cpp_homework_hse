#pragma once

#include <cmath>

struct Point {
	double x;
	double y;

	bool operator==(const Point& other) const;
	bool operator!=(const Point& other) const;
};

class Line {
public:
	// Конструкторы Line
	Line(const Point& first, const Point& second)
		: a_(first.y - second.y), b_(second.x - first.x),
		c_(first.x* second.y - second.x * first.y)
	{
		Normalize();
	}

	Line(double k, double b)
		: a_(k), b_(-1), c_(b)
	{
		Normalize();
	}

	Line(const Point& point, double k)
		: a_(k), b_(-1), c_(point.y - k * point.x)
	{
		Normalize();
	}

	Line(double a, double b, double c)
		: a_(a), b_(b), c_(c)
	{
		Normalize();
	}

	// Getters
	double GetLineA() const;
	double GetLineB() const;
	double GetLineC() const;

	// Операторы
	bool operator==(const Line& other) const;
	bool operator!=(const Line& other) const;
	friend double Distance(const Point& point, const Line& line);
private:
	// ax + by + c = 0
	double a_ = 0.0;
	double b_ = 0.0;
	double c_ = 0.0;

	// Нормализация коэффициентов прямой
	void Normalize();
};

double Distance(const Point& first, const Point& second);

double Distance(const Point& point, const Line& line);

double Distance(const Line& line, const Point& point);