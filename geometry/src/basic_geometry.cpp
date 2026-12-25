#include "basic_geometry.h"

bool Point::operator==(const Point& other) const
{
	return std::abs(x - other.x) <= 1e-8 && std::abs(y - other.y) <= 1e-8;
}

bool Point::operator!=(const Point& other) const {
	return !(*this == other);
}

void Line::Normalize() {
	double length = std::sqrt(a_ * a_ + b_ * b_);

	a_ /= length;
	b_ /= length;
	c_ /= length;

	if (a_ < 0 || (a_ == 0 && b_ < 0)) {
		a_ = -a_;
		b_ = -b_;
		c_ = -c_;
	}
}

double Line::GetLineA() const {
	return a_;
}
double Line::GetLineB() const {
	return b_;
}
double Line::GetLineC() const {
	return c_;
}

bool Line::operator==(const Line& other) const
{
	return std::abs(a_ - other.a_) <= 1e-8 && std::abs(b_ - other.b_) <= 1e-8 
		&& std::abs(c_ - other.c_) <= 1e-8;
}

bool Line::operator!=(const Line& other) const {
	return !(*this == other);
}

double Distance(const Point& first, const Point& second) {
	return std::sqrt(std::pow(first.x - second.x, 2) + std::pow(first.y - second.y, 2));
}

double Distance(const Point& point, const Line& line) {
	return std::abs(line.a_ * point.x + line.b_ * point.y + line.c_);
}

double Distance(const Line& line, const Point& point) {
	return Distance(point, line);
}