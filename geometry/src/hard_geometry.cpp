#include "hard_geometry.h"

// Векторное произведение
double CrossProduct(const Point& a, const Point& b, const Point& c)
{
	return (b.x - a.x) * (c.y - b.y)
		- (b.y - a.y) * (c.x - b.x);
}

long long Polygon::VerticesCount() const
{
	return static_cast<long long>(vertices_.size());
}

const std::vector<Point>& Polygon::GetVertices() const
{
	return vertices_;
}

bool Polygon::IsConvex() const
{
	long long n = static_cast<long long>(vertices_.size());

	if (n < 3) {
		return false;
	}

	bool flag = CrossProduct(vertices_[0], vertices_[1], vertices_[2]) > 0;

	for (long long i = 1; i < n; ++i) {
		const Point& a = vertices_[i];
		const Point& b = vertices_[(i + 1) % n];
		const Point& c = vertices_[(i + 2) % n];

		if ((CrossProduct(a, b, c) > 0) != flag) {
			return false;
		}
	}

	return true;
}

double Polygon::Perimeter() const
{
	double P = 0.0;

	for (long long i = 1; i < static_cast<long long>(vertices_.size()); ++i) {
		P += Distance(vertices_[i - 1], vertices_[i]);
	}
	P += Distance(vertices_[0], vertices_[static_cast<long long>(vertices_.size()) - 1]);

	return P;
}

double Polygon::Area() const
{
	double S = 0.0;

	for (long long i = 0; i < static_cast<long long>(vertices_.size()); ++i) {
		const Point& a = vertices_[i];
		const Point& b = vertices_[(i + 1) % vertices_.size()];

		S += a.x * b.y - b.x * a.y;
	}

	return std::abs(S) / 2.0;
}

bool Polygon::operator==(const Shape& another) const
{
	const Polygon* other = dynamic_cast<const Polygon*>(&another);

	if (!other || vertices_.size() != other->vertices_.size()) {
		return false;
	}

	long long n = static_cast<long long>(vertices_.size());

	for (long long i = 0; i < n; ++i) {
		bool forward = true;
		bool backward = true;

		for (long long j = 0; j < n; ++j) {
			if (Distance(vertices_[j], other->vertices_[(i + j) % n]) > 1e-9) {
				forward = false;
			}

			if (Distance(vertices_[j], other->vertices_[(i + n - j) % n]) > 1e-9) {
				backward = false;
			}
		}

		if (forward || backward) {
			return true;
		}
	}

	return n == 0;
}


bool Polygon::IsCongruentTo(const Shape& another) const
{
	const Polygon* other = dynamic_cast<const Polygon*>(&another);

	if (!other || vertices_.size() != other->vertices_.size()) {
		return false;
	}

	long long n = static_cast<long long>(vertices_.size());

	for (long long i = 0; i < n; ++i) {
		bool forward = true;
		bool backward = true;

		for (long long j = 0; j < n; ++j) {
			for (long long k = j + 1; k < n; ++k) {
				double d = Distance(vertices_[j], vertices_[k]);

				double d1 = Distance(
					other->vertices_[(i + j) % n],
					other->vertices_[(i + k) % n]
				);

				double d2 = Distance(
					other->vertices_[(i + n - j) % n],
					other->vertices_[(i + n - k) % n]
				);

				if (std::abs(d - d1) > 1e-9) {
					forward = false;
				}

				if (std::abs(d - d2) > 1e-9) {
					backward = false;
				}

				if (!forward && !backward) {
					break;
				}
			}

			if (!forward && !backward) {
				break;
			}
		}

		if (forward || backward) {
			return true;
		}
	}

	return n == 0;
}


bool Polygon::IsSimilarTo(const Shape& another) const
{
	const Polygon* other = dynamic_cast<const Polygon*>(&another);

	if (!other || vertices_.size() != other->vertices_.size()) {
		return false;
	}

	if (vertices_.size() < 3) {
		return false;
	}

	double p1 = Perimeter();
	double p2 = other->Perimeter();

	if (p1 == 0 || p2 == 0) {
		return false;
	}

	Polygon copy = *this;

	copy.Scale(Point{0, 0}, p2 / p1);

	return copy.IsCongruentTo(another);
}

bool Polygon::ContainsPoint(const Point& point) const
{
	bool inside = false;
	long long n = static_cast<long long>(vertices_.size());

	for (long long i = 0; i < n; ++i) {
		const Point& a = vertices_[i];
		const Point& b = vertices_[(i + 1) % n];

		if (std::abs(CrossProduct(a, b, point)) < 1e-9) {
			double dot = (point.x - a.x) * (point.x - b.x) + (point.y - a.y) * (point.y - b.y);

			if (dot <= 1e-9) {
				return true;
			}
		}

		if ((a.y > point.y) != (b.y > point.y)) {
			double x = a.x + (point.y - a.y) * (b.x - a.x) / (b.y - a.y);

			if (point.x < x) {
				inside = !inside;
			}
		}
	}

	return inside;
}

void Polygon::Rotate(const Point& center, double angle)
{
	double rad = angle * std::acos(-1.0) / 180.0;

	double cos_a = std::cos(rad);
	double sin_a = std::sin(rad);

	Point origin = center;

	for (Point& p : vertices_) {
		double x = p.x - origin.x;
		double y = p.y - origin.y;

		p.x = origin.x + x * cos_a - y * sin_a;
		p.y = origin.y + x * sin_a + y * cos_a;
	}
}

void Polygon::Reflect(const Point& center)
{
	Point origin = center;

	for (Point& p : vertices_) {
		p.x = 2 * origin.x - p.x;
		p.y = 2 * origin.y - p.y;
	}
}

void Polygon::Reflect(const Line& axis)
{
	double a = axis.GetLineA();
	double b = axis.GetLineB();
	double c = axis.GetLineC();

	for (Point& p : vertices_) {
		double d = a * p.x + b * p.y + c;

		p.x -= 2.0 * a * d;
		p.y -= 2.0 * b * d;
	}
}

void Polygon::Scale(const Point& center, double coefficient)
{
	Point origin = center;

	for (Point& p : vertices_) {
		p.x = origin.x + coefficient * (p.x - origin.x);
		p.y = origin.y + coefficient * (p.y - origin.y);
	}
}