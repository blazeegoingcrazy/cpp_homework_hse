#include "geometry.hpp"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <numbers>
#include <sstream>
#include <type_traits>
#include <vector>

#include <gtest/gtest.h>

const char* image =
    "\nく__,.ヘヽ.　　　　/　,ー､ 〉\n"
    "　　　　　＼ ', !-─‐-i　/　/´\n"
    "　　　 　 ／｀ｰ'　　　 l/／｀ヽ､\n"
    "　　 　 /　 ／,　 /|　 ,　 ,　　　 ',\n"
    "　　　ｲ 　/ /-‐/　ｉ　L_ ﾊ ヽ!　 i\n"
    "　　　 ﾚ ﾍ 7ｲ｀ﾄ　 ﾚ'ｧ-ﾄ､!ハ|　 |\n"
    "　　　　 !,/7 '0'　　 ´0iソ| 　 |　　　\n"
    "　　　　 |.从\"　　_　　 ,,,, / |./ 　 |\n"
    "　　　　 ﾚ'| i＞.､,,__　_,.イ / 　.i 　|\n"
    "　　　　　 ﾚ'| | / k_７_/ﾚ'ヽ,　ﾊ.　|\n"
    "　　　　　　 | |/i 〈|/　 i　,.ﾍ |　i　|\n"
    "　　　　　　.|/ /　ｉ： 　 ﾍ!　　＼　|\n"
    "　　　 　 　 kヽ>､ﾊ 　 _,.ﾍ､ 　 /､!\n"
    "　　　　　　 !'〈//｀Ｔ´', ＼ ｀'7'ｰr'\n"
    "　　　　　　 ﾚ'ヽL__|___i,___,ンﾚ|ノ\n"
    "　　　　　 　　　ﾄ-,/　|___./\n"
    "　　　　　 　　　'ｰ'　　!_,.:\n";

const double kPi = std::numbers::pi;

namespace points {

Point a{-2, 2};
Point b{1, 2};
Point c(3, -1);
Point d(-1, -2);
Point e{1, -1};
Point f(6, 1);
Point k(3, 1);

}  // namespace points

namespace lines {

Line ae(points::a, points::e);
Line ea(points::e, points::a);
Line line1(3, 5);
Line line2(points::c, -1.5);

}  // namespace lines

double RefDistance(const Point& a, const Point& b) {
  return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

bool Equals(double a, double b) {
  return a - b <= 1e-6 && b - a <= 1e-6;
}

TEST(Basic, Distance) {
  double dist_ab = RefDistance(points::a, points::b);
  ASSERT_TRUE(Equals(dist_ab, 3));

  double dist_ae = RefDistance(points::a, points::e);
  ASSERT_TRUE(Equals(dist_ae, 3 * sqrt(2)));
}

TEST(Basic, SanityCheck) {
  for (size_t i = 0; i < 1000000; ++i) {
    Shape* square = new Square(points::a, points::e);
    delete square;
  }
}

TEST(Basic, Shape) {
  static_assert(std::is_abstract_v<Shape>, "Shape must be an abstract type!");
}

TEST(Polygon, Equality) {
  Polygon abfcd{points::a, points::b, points::f, points::c, points::d};
  std::vector<Point> vec = {
      points::c, points::f, points::b, points::a, points::d,
  };
  Polygon cfbad(vec);

  bool are_equal = abfcd == cfbad;
  ASSERT_TRUE(are_equal);
}

TEST(Polygon, Convexity) {
  Polygon poly1{points::a, points::b, points::f, points::c, points::d};
  bool poly1_convexity = poly1.IsConvex();
  ASSERT_TRUE(poly1_convexity);

  Polygon poly2{points::b, points::f, points::c, points::e, points::d};
  bool poly2_convexity = poly2.IsConvex();
  ASSERT_FALSE(poly2_convexity);
}

TEST(Polygon, Area) {
  Polygon bfced{points::b, points::f, points::c, points::e, points::d};
  Triangle abd(points::a, points::b, points::d);
  double area1 = bfced.Area() + abd.Area();

  Polygon abfced{points::a, points::b, points::f,
                 points::c, points::e, points::d};
  double area2 = abfced.Area();

  ASSERT_TRUE(Equals(area1, area2));
}

TEST(Polygon, SimilarityCongruency) {
  Triangle abd(points::a, points::b, points::d);
  Polygon abfced{points::a, points::b, points::f,
                 points::c, points::e, points::d};
  bool is_similar = abd.IsSimilarTo(abfced);
  ASSERT_FALSE(is_similar);

  bool is_congruent = abfced.IsCongruentTo(abd);
  ASSERT_FALSE(is_congruent);
}

TEST(Polygon, Transform) {
  Polygon abfced{points::a, points::b, points::f,
                 points::c, points::e, points::d};
  double perimeter = abfced.Perimeter();
  double area = abfced.Area();

  Polygon transformed = abfced;
  transformed.Rotate(Point(0, 0), 50);
  transformed.Scale(Point(0, 0), 3);
  double new_perimeter = transformed.Perimeter();
  double new_area = transformed.Area();

  ASSERT_TRUE(Equals(3 * perimeter, new_perimeter));
  ASSERT_TRUE(Equals(9 * area, new_area));

  auto ve = transformed.GetVertices();
  std::reverse(ve.begin(), ve.end());
  std::rotate(ve.begin(), ve.begin() + 3, ve.end());
  transformed = Polygon(ve);

  bool is_similar = abfced.IsSimilarTo(transformed);
  ASSERT_TRUE(is_similar);

  transformed.Scale(points::a, 1. / 3);
  transformed.Reflect(lines::line1);
  bool is_congruent = abfced.IsCongruentTo(transformed);
  ASSERT_TRUE(is_congruent);

  bool are_equal = transformed == abfced;
  ASSERT_FALSE(are_equal);
}

TEST(Inheritance, Equality) {
  Rectangle rec_ae1 = Rectangle(points::e, points::a, 1);
  Square sq_ae = Square(points::a, points::e);

  const Shape& rec_ae1_shape = rec_ae1;
  const Shape& sq_ae_shape = sq_ae;

  bool are_not_equal =
      !(rec_ae1_shape == sq_ae_shape) || rec_ae1_shape != sq_ae_shape;
  ASSERT_FALSE(are_not_equal);

  Ellipse ellipse(points::a, points::a, 4);
  Circle circle(points::a, 2);

  const Shape& ellipse_shape = ellipse;
  const Shape& circle_shape = circle;

  bool are_not_equal2 =
      !(ellipse_shape == circle_shape) || ellipse_shape != circle_shape;
  ASSERT_FALSE(are_not_equal2);
}

TEST(Inheritance, Inequality) {
  Polygon polygon{points::a, points::b, points::c};
  Rectangle rectangle(points::d, points::e, 2);
  Square square(points::a, points::b);
  Triangle triangle(points::d, points::e, points::f);
  Ellipse ellipse(points::b, points::c, 2);
  Circle circle(points::a, 2);

  std::array<const Shape*, 6> shapes = {&polygon,  &rectangle, &square,
                                        &triangle, &ellipse,   &circle};
  for (size_t i = 0; i < shapes.size(); ++i) {
    for (size_t j = i + 1; j < shapes.size(); ++j) {
      ASSERT_FALSE((*shapes[i] == *shapes[j]));
      ASSERT_TRUE((*shapes[i] != *shapes[j]));
      ASSERT_FALSE((shapes[i]->IsCongruentTo(*shapes[j])));
      ASSERT_FALSE((shapes[i]->IsSimilarTo(*shapes[j])));
    }
  }
}

TEST(Stress, ContaintsPoint) {
  Polygon abfced{points::a, points::b, points::f,
                 points::c, points::e, points::d};
  Triangle abd(points::a, points::b, points::d);
  Square sq_ae = Square(points::a, points::e);
  Rectangle rec_ae1 = Rectangle(points::e, points::a, 1);
  Polygon bfkce{points::c, points::k, points::f, points::b, points::e};
  Circle b3(points::b, 3);
  Ellipse cf5(points::c, points::f, 5);
  bool contains_point;

  contains_point = abfced.ContainsPoint(Point(1, -1.1));
  ASSERT_FALSE(contains_point);

  contains_point = abd.ContainsPoint(Point(0, 1));
  ASSERT_TRUE(contains_point);

  std::vector<Shape*> shapes;
  shapes.push_back(&abfced);
  shapes.push_back(&abd);
  shapes.push_back(&sq_ae);
  shapes.push_back(&rec_ae1);
  shapes.push_back(&bfkce);
  shapes.push_back(&b3);
  shapes.push_back(&cf5);

  std::ostringstream oss;
  for (size_t i = 0; i < shapes.size(); ++i) {
    oss << shapes[i]->ContainsPoint(Point(2, 1));
  }
  ASSERT_EQ(oss.str(), "1000110");

  for (size_t i = 0; i < shapes.size(); ++i) {
    shapes[i]->Scale(Point(5, 5), 0.5);
  }
}

TEST(Rectangle, ConstructFromRatio) {
  Point a(0, 0);
  Point b(1, 1);
  Point c(2, 0);
  Point d(1, -1);

  Polygon abcd{a, b, c, d};
  Rectangle rec_abcd(a, c, 1.0);
  ASSERT_TRUE((abcd == rec_abcd));

  Point e(0, 0);
  Point f(2, 1);
  Point g(5, -5);
  Point h(3, -6);

  Polygon efgh{e, f, g, h};
  Rectangle rec_efgh(e, g, 3.0);
  ASSERT_TRUE((efgh == rec_efgh));
}

TEST(Ellipse, Basic) {
  Ellipse cf5(points::f, points::c, 5);

  double c = sqrt(13) / 2;
  double a = 5. / 2;
  double e = c / a;
  double per =
      4 * a *
      std::comp_ellint_2(sqrt(13) / 5);  // comp_ellint_2 with k=sqrt(13)/5
  double b = a * sqrt(1 - e * e);
  double ar = kPi * a * b;

  double eccentricity = cf5.Eccentricity();
  double perimeter = cf5.Perimeter();
  double area = cf5.Area();

  ASSERT_TRUE(Equals(e, eccentricity));
  ASSERT_TRUE(Equals(per, perimeter));
  ASSERT_TRUE(Equals(ar, area));
}

TEST(Triangle, Basic) {
  Triangle abd(points::d, points::b, points::a);

  bool equals;
  Circle incircle = abd.InscribedCircle();
  Circle circumcircle = abd.CircumscribedCircle();
  Point inc = incircle.Center();
  Point circ = circumcircle.Center();
  double in_r = incircle.Radius();
  double out_r = circumcircle.Radius();

  // Euler theorem
  equals =
      Equals(RefDistance(inc, circ), sqrt(out_r * out_r - 2 * out_r * in_r));
  ASSERT_TRUE(equals)
      << "Check this: https://en.wikipedia.org/wiki/Euler's_theorem_in_geometry"
      << image;

  Circle euler_circle = abd.NinePointsCircle();
  Line euler_line = abd.EulerLine();
  Point orc = abd.Orthocenter();

  // euler circle center lies in the middle of segment between orthocenter and
  // circumcenter
  equals = Equals(RefDistance(orc, euler_circle.Center()),
                  RefDistance(circ, euler_circle.Center()));
  ASSERT_TRUE(equals) << "Nine-point circle center" << image;

  // Радиус окружности девяти точек равен половине радиуса описанной окружности
  equals = Equals(circumcircle.Radius() / 2, euler_circle.Radius());
  ASSERT_TRUE(equals)
      << "Radius of the nine-point circle is half of the circumcircle radius"
      << image;

  // Описанная окружность есть образ окружности девяти точек
  // относительно гомотетии с центром в ортоцентре и коэффициентом 2
  Circle another_circle = euler_circle;
  another_circle.Scale(orc, 2);
  equals = circumcircle == another_circle;
  ASSERT_TRUE(equals) << "Homothety of nine-points circle wrt orthocenter with "
                         "k=2 gives circumcircle"
                      << image;

  // прямая Эйлера проходит через центроид и центр окружности девяти точек
  equals = Line(euler_circle.Center(), abd.Centroid()) == euler_line;
  ASSERT_TRUE(equals)
      << "Centroid and nine-points circle center lie on Euler line" << image;
}

namespace {

Point MidpointLocal(const Point& a, const Point& b) {
  return Point((a.x + b.x) / 2.0, (a.y + b.y) / 2.0);
}

Point LineIntersectionLocal(const Point& a, const Point& b, const Point& c,
                            const Point& d) {
  double v1x = b.x - a.x;
  double v1y = b.y - a.y;
  double v2x = d.x - c.x;
  double v2y = d.y - c.y;
  double v3x = c.x - a.x;
  double v3y = c.y - a.y;

  double cross = v1x * v2y - v1y * v2x;
  if (Equals(cross, 0.0)) {
    return Point(-1000.0, -1000.0);
  }

  double t = (v3x * v2y - v3y * v2x) / cross;
  return Point(a.x + v1x * t, a.y + v1y * t);
}

Point ProjectPointToLineLocal(const Point& p, const Point& a, const Point& b) {
  double abx = b.x - a.x;
  double aby = b.y - a.y;
  double apx = p.x - a.x;
  double apy = p.y - a.y;

  double len_sq = abx * abx + aby * aby;
  if (Equals(len_sq, 0.0)) {
    return a;
  }

  double t = (apx * abx + apy * aby) / len_sq;
  return Point(a.x + abx * t, a.y + aby * t);
}

}  // namespace

TEST(PolygonExtra, EqualityVariants) {
  Point p1(0, 0), p2(1, 0), p3(1, 1), p4(0, 1);

  Polygon poly1{p1, p2, p3, p4};
  Polygon poly2{p1, p2, p3, p4};
  Polygon poly3{p4, p3, p2, p1};
  Polygon poly4{p1, p2, p3};
  Polygon poly5{Point(p1.x + 5, p1.y + 5), Point(p2.x + 5, p2.y + 5),
                Point(p3.x + 5, p3.y + 5), Point(p4.x + 5, p4.y + 5)};

  ASSERT_TRUE(poly1 == poly2);
  ASSERT_TRUE(poly1 == poly3);
  ASSERT_FALSE(poly1 == poly4);
  ASSERT_FALSE(poly1 == poly5);
}

TEST(PolygonExtra, CongruentSquares) {
  Point p1(0, 0), p2(2, 0), p3(2, 2), p4(0, 2);
  Polygon base_square{p1, p2, p3, p4};

  Point q1(5, 5), q2(7, 5), q3(7, 7), q4(5, 7);
  Polygon congruent_square{q1, q2, q3, q4};

  Polygon rotated_square = base_square;
  rotated_square.Rotate(Point(1, 1), 90);

  Polygon reflected_square = base_square;
  reflected_square.Reflect(Point(3, 3));

  Point r1(0, 0), r2(1, 0), r3(1, 1), r4(0, 1);
  Polygon smaller_square{r1, r2, r3, r4};

  ASSERT_TRUE(base_square.IsCongruentTo(congruent_square));
  ASSERT_TRUE(base_square.IsCongruentTo(rotated_square));
  ASSERT_TRUE(base_square.IsCongruentTo(reflected_square));
  ASSERT_FALSE(base_square.IsCongruentTo(smaller_square));
}

TEST(PolygonExtra, SimilarSquaresAndRectangle) {
  Point p1(0, 0), p2(2, 0), p3(2, 2), p4(0, 2);
  Polygon base_square{p1, p2, p3, p4};

  Point l1(0, 0), l2(4, 0), l3(4, 4), l4(0, 4);
  Polygon larger_square{l1, l2, l3, l4};

  Point s1(0, 0), s2(1, 0), s3(1, 1), s4(0, 1);
  Polygon smaller_square{s1, s2, s3, s4};

  Polygon scaled_square = base_square;
  scaled_square.Scale(Point(0, 0), 3.0);

  Polygon scaled_rotated_square = base_square;
  scaled_rotated_square.Scale(Point(0, 0), 0.5);
  scaled_rotated_square.Rotate(Point(0, 0), 45.0);

  Point r1(0, 0), r2(4, 0), r3(4, 2), r4(0, 2);
  Polygon rectangle{r1, r2, r3, r4};

  ASSERT_TRUE(base_square.IsSimilarTo(larger_square));
  ASSERT_TRUE(base_square.IsSimilarTo(smaller_square));
  ASSERT_TRUE(base_square.IsSimilarTo(scaled_square));
  ASSERT_TRUE(base_square.IsSimilarTo(scaled_rotated_square));
  ASSERT_FALSE(base_square.IsSimilarTo(rectangle));
}

TEST(PolygonExtra, DerivedShapesSimilarityAndCongruence) {
  Triangle t1(Point(0, 0), Point(3, 0), Point(0, 4));
  Triangle t2(Point(0, 0), Point(6, 0), Point(0, 8));
  Triangle t3 = t1;
  t3.Rotate(Point(0, 0), 180.0);

  ASSERT_TRUE(t1.IsSimilarTo(t2));
  ASSERT_TRUE(t1.IsCongruentTo(t3));

  Rectangle r1(Point(0, 0), Point(4, 2), 0.5);
  Rectangle r2(Point(0, 0), Point(8, 4), 0.5);
  Square s1(Point(0, 0), Point(2, 2));
  Square s2(Point(0, 0), Point(4, 4));

  ASSERT_TRUE(r1.IsSimilarTo(r2));
  ASSERT_TRUE(s1.IsSimilarTo(s2));
  ASSERT_FALSE(r1.IsSimilarTo(s1));
}

TEST(Transformations, RotationKeepsPerimeterAndArea) {
  Triangle t(Point(0, 0), Point(4, 0), Point(0, 3));

  double per_before = t.Perimeter();
  double area_before = t.Area();

  t.Rotate(Point(0, 0), 90.0);

  double per_after = t.Perimeter();
  double area_after = t.Area();

  ASSERT_TRUE(Equals(per_before, per_after));
  ASSERT_TRUE(Equals(area_before, area_after));
}

TEST(Transformations, ScalingChangesPerimeterAndArea) {
  Polygon poly({Point(0, 0), Point(2, 0), Point(2, 2), Point(0, 2)});

  double per_before = poly.Perimeter();
  double area_before = poly.Area();
  double k = 2.5;

  poly.Scale(Point(0, 0), k);

  double per_after = poly.Perimeter();
  double area_after = poly.Area();

  ASSERT_TRUE(Equals(per_after, per_before * std::abs(k)));
  ASSERT_TRUE(Equals(area_after, area_before * k * k));
}

TEST(Transformations, ScalingWithNegativeCoefficient) {
  Polygon poly({Point(1, 1), Point(4, 1), Point(4, 2), Point(1, 2)});

  double per_before = poly.Perimeter();
  double area_before = poly.Area();
  double k = -2.0;

  poly.Scale(Point(0, 0), k);

  double per_after = poly.Perimeter();
  double area_after = poly.Area();

  ASSERT_TRUE(Equals(per_after, per_before * std::abs(k)));
  ASSERT_TRUE(Equals(area_after, area_before * k * k));
}

TEST(GeometryTheorems, ButterflyLemma) {
  Point p(-6.0, 8.0);
  Point q(6.0, 8.0);
  Point m = MidpointLocal(p, q);

  Point a(10.0, 0.0);
  Point b(-2.195121951219512, 9.75609756097561);
  Point c(-10.0, 0.0);
  Point d(2.195121951219512, 9.75609756097561);

  Point x = LineIntersectionLocal(a, d, p, q);
  Point y = LineIntersectionLocal(b, c, p, q);

  double mx = RefDistance(m, x);
  double my = RefDistance(m, y);

  ASSERT_TRUE(Equals(mx, my));
}

TEST(GeometryTheorems, PtolemyForCyclicQuadrilateral) {
  Point a(5.0, 0.0);
  Point b(3.0, 4.0);
  Point c(-4.0, 3.0);
  Point d(0.0, -5.0);

  double ad = RefDistance(a, b);
  double bd = RefDistance(b, c);
  double cd = RefDistance(c, d);
  double dd = RefDistance(d, a);
  double pd = RefDistance(a, c);
  double qd = RefDistance(b, d);

  double lhs = pd * qd;
  double rhs = ad * cd + bd * dd;

  ASSERT_TRUE(Equals(lhs, rhs));
}

TEST(GeometryTheorems, GeometricMeanInRightTriangle) {
  Point a(0, 0);
  Point b(15, 0);
  Point c(0, 20);

  Triangle t(a, b, c);

  double ad = RefDistance(a, c);
  double bd = RefDistance(a, b);
  double cd = RefDistance(b, c);

  double area = t.Area();
  double h = 2.0 * area / cd;

  double c_a = ad * ad / cd;
  double c_b = bd * bd / cd;

  ASSERT_TRUE(Equals(cd, c_a + c_b));

  double h2 = h * h;
  double proj_prod = c_a * c_b;
  ASSERT_TRUE(Equals(h2, proj_prod));

  double a2 = ad * ad;
  double prod_c_ca = cd * c_a;
  ASSERT_TRUE(Equals(a2, prod_c_ca));
}

TEST(GeometryTheorems, EGEParallelogramTrapezoidArea) {
  double ad = 8.0 / std::sqrt(3.0);
  double bd = 4.0;

  double h_par = bd * std::sin(kPi / 3.0);

  Point a(0, 0);
  Point b(ad, 0);
  Point d(bd * std::cos(kPi / 3.0), h_par);
  Point c(b.x + d.x, b.y + d.y);

  double lambda = 0.6;
  Point p(a.x + (c.x - a.x) * lambda, a.y + (c.y - a.y) * lambda);

  Point k = ProjectPointToLineLocal(p, a, b);
  Point l = ProjectPointToLineLocal(p, b, c);
  Point m = ProjectPointToLineLocal(p, c, d);
  Point n = ProjectPointToLineLocal(p, d, a);

  Polygon klmn({k, l, m, n});

  double area = klmn.Area();
  double expected = 6.0;

  ASSERT_TRUE(Equals(area, expected));
}

TEST(PolymorphismExtra, VirtualAreaAndPerimeter) {
  Triangle t(Point(0, 0), Point(4, 0), Point(0, 3));  // area 6, per 12
  Square s(Point(0, 0), Point(4, 4));                 // area 16, per 16
  Polygon p(
      {Point(0, 0), Point(5, 0), Point(5, 5), Point(0, 5)});  // area 25, per 20

  std::vector<Shape*> shapes = {&t, &s, &p};

  double expected_area[] = {6.0, 16.0, 25.0};
  double expected_per[] = {12.0, 16.0, 20.0};

  double sum_area = 0.0;
  double sum_per = 0.0;

  for (size_t i = 0; i < shapes.size(); ++i) {
    double a = shapes[i]->Area();
    double per = shapes[i]->Perimeter();
    sum_area += a;
    sum_per += per;

    ASSERT_TRUE(Equals(a, expected_area[i]));
    ASSERT_TRUE(Equals(per, expected_per[i]));
  }

  ASSERT_TRUE(Equals(sum_area, 47.0));
  ASSERT_TRUE(Equals(sum_per, 48.0));
}

TEST(PolymorphismExtra, HeterogeneousPolygonComparison) {
  Point a(10, 10), b(14, 10), c(14, 13), d(10, 13);
  Polygon rect({a, b, c, d});  // area 12

  Point t1(0, 0), t2(3, 0), t3(0, 4);
  Triangle tri(t1, t2, t3);  // area 6

  std::vector<Shape*> shapes = {&rect, &tri};

  ASSERT_TRUE(Equals(shapes[0]->Area(), 12.0));
  ASSERT_TRUE(Equals(shapes[1]->Area(), 6.0));

  ASSERT_FALSE(rect.IsSimilarTo(tri));
  ASSERT_FALSE(tri.IsSimilarTo(rect));
  ASSERT_FALSE(rect.IsCongruentTo(tri));
}

TEST(TriangleExtra, InscribedAndCircumscribedCircleRight345) {
  Triangle t(Point(0, 0), Point(4, 0), Point(0, 3));

  Circle c_in = t.InscribedCircle();
  Circle c_circ = t.CircumscribedCircle();

  double r_in = c_in.Radius();
  double s_in = c_in.Area();
  double r_in_expected = 1.0;
  double s_in_expected = kPi * r_in_expected * r_in_expected;

  ASSERT_TRUE(Equals(r_in, r_in_expected));
  ASSERT_TRUE(Equals(s_in, s_in_expected));

  double r = c_circ.Radius();
  double s_circ = c_circ.Area();
  double r_expected = 2.5;
  double s_circ_expected = kPi * r_expected * r_expected;

  ASSERT_TRUE(Equals(r, r_expected));
  ASSERT_TRUE(Equals(s_circ, s_circ_expected));

  double ratio = s_circ / s_in;
  ASSERT_TRUE(Equals(ratio, 6.25));
}

TEST(TriangleExtra, InscribedAndCircumscribedCircleEquilateral) {
  double side = 6.0;
  double h = side * std::sqrt(3.0) / 2.0;

  Triangle t(Point(0, 0), Point(side, 0), Point(side / 2.0, h));

  Circle c_in = t.InscribedCircle();
  Circle c_circ = t.CircumscribedCircle();

  double r_in = c_in.Radius();
  double s_in = c_in.Area();
  double r_in_expected = std::sqrt(3.0);
  double s_in_expected = 3.0 * kPi;

  ASSERT_TRUE(Equals(r_in, r_in_expected));
  ASSERT_TRUE(Equals(s_in, s_in_expected));

  double r = c_circ.Radius();
  double s_circ = c_circ.Area();
  double r_expected = 2.0 * std::sqrt(3.0);
  double s_circ_expected = 12.0 * kPi;

  ASSERT_TRUE(Equals(r, r_expected));
  ASSERT_TRUE(Equals(s_circ, s_circ_expected));

  double ratio = s_circ / s_in;
  ASSERT_TRUE(Equals(ratio, 4.0));
}

TEST(InheritanceExtra, DynamicCastingRelationships) {
  Ellipse e(Point(0, 0), Point(1, 0), 3.0);
  Circle c(Point(10, 10), 4.0);
  Triangle t(Point(0, 0), Point(3, 0), Point(0, 4));
  Rectangle r(Point(0, 0), Point(5, 3), 0.0);
  Square s(Point(0, 0), Point(4, 4));
  Polygon p_poly({Point(0, 0), Point(1, 1), Point(0, 2)});

  // upcast
  ASSERT_NE(dynamic_cast<Shape*>(&c), nullptr);
  ASSERT_NE(dynamic_cast<Shape*>(&e), nullptr);
  ASSERT_NE(dynamic_cast<Shape*>(&t), nullptr);
  ASSERT_NE(dynamic_cast<Shape*>(&r), nullptr);
  ASSERT_NE(dynamic_cast<Shape*>(&s), nullptr);
  ASSERT_NE(dynamic_cast<Shape*>(&p_poly), nullptr);

  // допустимые вниз по иерархии
  ASSERT_NE(dynamic_cast<Ellipse*>(&c), nullptr);
  ASSERT_NE(dynamic_cast<Polygon*>(&t), nullptr);
  ASSERT_NE(dynamic_cast<Rectangle*>(&s), nullptr);
  ASSERT_NE(dynamic_cast<Polygon*>(&r), nullptr);
  ASSERT_NE(dynamic_cast<Polygon*>(&s), nullptr);

  // заведомо неверные кросс-касты - -Werr => CE
  // ASSERT_EQ(dynamic_cast<Polygon*>(&e), nullptr);
  // ASSERT_EQ(dynamic_cast<Ellipse*>(&p_poly), nullptr);
  // ASSERT_EQ(dynamic_cast<Polygon*>(&c), nullptr);
  // ASSERT_EQ(dynamic_cast<Square*>(&t), nullptr);
  // ASSERT_EQ(dynamic_cast<Ellipse*>(&s), nullptr);
}

TEST(Transformations, TriangleTransformComposition_FuzzPreview) {
  Triangle original(Point(0, 0), Point(3, 1), Point(-2, 4));
  Triangle t = original;
  Point center(1.5, -0.5);

  double angle = 137.0;
  t.Rotate(center, angle);
  t.Rotate(center, -angle);

  t.Reflect(center);
  t.Reflect(center);

  double k = 2.3;
  t.Scale(center, k);
  t.Scale(center, 1.0 / k);

  ASSERT_TRUE(t == original);
}

TEST(Transformations, ShapeTransformCompositionForDifferentTypes_FuzzPreview) {
  Point p1(0, 0), p2(3, 0), p3(0, 4);
  Triangle tri_orig(p1, p2, p3);
  Triangle tri = tri_orig;

  Square sq_orig(Point(-1, -1), Point(1, 1));
  Square sq = sq_orig;

  Polygon poly_orig({Point(0, 0), Point(2, 0), Point(2, 1), Point(0, 1)});
  Polygon poly = poly_orig;

  Circle circ_orig(Point(1, 2), 3.0);
  Circle circ = circ_orig;

  Ellipse ell_orig(Point(-2, 0), Point(2, 0), 8.0);
  Ellipse ell = ell_orig;

  std::vector<std::pair<Shape*, Shape*>> pairs = {
      {&tri_orig, &tri},   {&sq_orig, &sq},   {&poly_orig, &poly},
      {&circ_orig, &circ}, {&ell_orig, &ell},
  };

  Point center(0.5, -1.0);
  double angle = 73.0;
  double k = 1.7;

  for (auto& pr : pairs) {
    Shape& orig = *pr.first;
    Shape& cur = *pr.second;

    cur.Rotate(center, angle);
    cur.Rotate(center, -angle);

    cur.Scale(center, k);
    cur.Scale(center, 1.0 / k);

    cur.Reflect(center);
    cur.Reflect(center);

    ASSERT_TRUE(cur == orig);
  }
}

TEST(LineExtra, ConstructionFormsEquivalent) {
  Point p1(0, 1);
  Point p2(1, 3);

  Line l_points(p1, p2);
  Line l_equation(2.0, 1.0);
  Line l_point_k(p1, 2.0);

  ASSERT_TRUE(l_points == l_equation);
  ASSERT_TRUE(l_points == l_point_k);
}

TEST(EllipseExtra, PropertiesFociEccentricityAndContainment) {
  Point f1(-4, 0);
  Point f2(4, 0);
  double dist = 10.0;

  Ellipse e(f1, f2, dist);

  double ed = e.Eccentricity();
  ASSERT_TRUE(Equals(ed, 0.8));

  auto foci = e.Focuses();
  bool f_ok = (foci.first == f1 && foci.second == f2) ||
              (foci.first == f2 && foci.second == f1);
  ASSERT_TRUE(f_ok);

  Point inside(0, 2.9);
  Point outside(0, 3.1);
  Point boundary(5, 0);

  ASSERT_TRUE(e.ContainsPoint(inside));
  ASSERT_FALSE(e.ContainsPoint(outside));
  ASSERT_TRUE(e.ContainsPoint(boundary));
}

TEST(PolygonExtra, ConcavityAndPointInclusion) {
  Polygon arrow({Point(0, 0), Point(4, 2), Point(0, 4), Point(1, 2)});
  ASSERT_FALSE(arrow.IsConvex());

  Point inside(2, 2);
  Point outside_cavity(0.5, 2);
  Point outside_far(5, 5);

  ASSERT_TRUE(arrow.ContainsPoint(inside));
  ASSERT_FALSE(arrow.ContainsPoint(outside_cavity));
  ASSERT_FALSE(arrow.ContainsPoint(outside_far));

  Square sq(Point(0, 0), Point(2, 2));
  ASSERT_TRUE(sq.IsConvex());
}

TEST(TriangleExtra, EulerLineCollinearityProperty) {
  Triangle t(Point(0, 0), Point(6, 0), Point(0, 8));

  Point g = t.Centroid();
  Point h = t.Orthocenter();
  Circle circum = t.CircumscribedCircle();
  Point o = circum.Center();

  double v1x = h.x - g.x;
  double v1y = h.y - g.y;
  double v2x = o.x - g.x;
  double v2y = o.y - g.y;

  double cross = std::abs(v1x * v2y - v1y * v2x);
  ASSERT_TRUE(Equals(cross, 0.0));

  Line euler = t.EulerLine();
  Line go_line(g, o);
  Line gh_line(g, h);

  ASSERT_TRUE(euler == go_line);
  ASSERT_TRUE(euler == gh_line);
}

TEST(Transformations, ReflectionByLine) {
  Point p1(1, 1), p2(3, 1), p3(2, 3);
  Triangle t(p1, p2, p3);

  Line x_axis(Point(0, 0), Point(1, 0));
  Triangle t_reflected = t;
  t_reflected.Reflect(x_axis);
  const auto& verts_x = t_reflected.GetVertices();
  ASSERT_TRUE(Equals(verts_x[2].x, 2.0));
  ASSERT_TRUE(Equals(verts_x[2].y, -3.0));

  Line diag(Point(0, 0), Point(1, 1));
  t_reflected = t;
  t_reflected.Reflect(diag);
  const auto& verts_diag = t_reflected.GetVertices();
  ASSERT_TRUE(Equals(verts_diag[2].x, 3.0));
  ASSERT_TRUE(Equals(verts_diag[2].y, 2.0));

  t_reflected.Reflect(diag);
  ASSERT_TRUE(t_reflected == t);
}

TEST(RectangleExtra, DiagonalsAndCenter) {
  Rectangle rect(Point(0, 0), Point(4, 3), 0.75);

  const auto& verts = rect.GetVertices();
  ASSERT_EQ(verts.size(), 4u);

  double len1 = RefDistance(verts[0], verts[2]);
  double len2 = RefDistance(verts[1], verts[3]);

  ASSERT_TRUE(Equals(len1, len2));
  ASSERT_TRUE(Equals(len1, 5.0));

  Point center = rect.Center();
  Point mid_d1((verts[0].x + verts[2].x) / 2.0,
               (verts[0].y + verts[2].y) / 2.0);

  ASSERT_TRUE(Equals(center.x, mid_d1.x));
  ASSERT_TRUE(Equals(center.y, mid_d1.y));

  auto diags = rect.Diagonals();
  Line d1_expected(verts[0], verts[2]);
  Line d2_expected(verts[1], verts[3]);

  bool diag_ok = (diags.first == d1_expected && diags.second == d2_expected) ||
                 (diags.first == d2_expected && diags.second == d1_expected);

  ASSERT_TRUE(diag_ok);
}

TEST(AlgoFiles, PointInside_All) {
  namespace fs = std::filesystem;
  fs::path dir(GEOMETRY_ALGO_TESTS_DIR "/point_inside");
  bool env_initialized = fs::exists(dir);
  ASSERT_TRUE(env_initialized) << "cannot initialize environment\n" << image;

  for (const auto& e : fs::directory_iterator(dir)) {
    if (!e.is_regular_file()) {
      continue;
    }
    fs::path in_path = e.path();
    if (in_path.extension() == ".ans") {
      continue;  // берём только n, не n.a
    }

    std::ifstream in(in_path);
    bool env_initialized = static_cast<bool>(in);
    ASSERT_TRUE(env_initialized) << "cannot initialize environment\n" << image;

    int n;
    int64_t px, py;
    in >> n >> px >> py;

    std::vector<Point> v;
    v.reserve(n);
    int64_t x, y;
    for (int i = 0; i < n; ++i) {
      in >> x >> y;
      v.emplace_back(static_cast<double>(x), static_cast<double>(y));
    }

    Polygon poly(v);
    Point pt(static_cast<double>(px), static_cast<double>(py));
    bool inside = poly.ContainsPoint(pt);

    fs::path ans_path = in_path;
    ans_path += ".ans";
    std::ifstream ans(ans_path);

    std::string s;
    ans >> s;
    bool expected = (s == "YES");

    ASSERT_EQ(inside, expected) << image;
  }
}

TEST(AlgoFiles, Convex_All) {
  namespace fs = std::filesystem;
  fs::path dir(GEOMETRY_ALGO_TESTS_DIR "/convex");
  bool env_initialized = fs::exists(dir);
  ASSERT_TRUE(env_initialized) << "cannot initialize environment\n" << image;

  for (const auto& e : fs::directory_iterator(dir)) {
    if (!e.is_regular_file()) {
      continue;
    }
    fs::path in_path = e.path();
    if (in_path.extension() == ".ans") {
      continue;  // берём только входы
    }

    std::ifstream in(in_path);
    bool env_initialized = static_cast<bool>(in);
    ASSERT_TRUE(env_initialized) << "cannot initialize environment\n" << image;

    int n;
    in >> n;

    std::vector<Point> v;
    v.reserve(n);
    int64_t x, y;
    std::string copy{};
    for (int i = 0; i < n; ++i) {
      in >> x >> y;
      v.emplace_back(static_cast<double>(x), static_cast<double>(y));
    }

    Polygon poly(v);
    bool is_convex = poly.IsConvex();

    fs::path ans_path = in_path;
    ans_path += ".ans";
    std::ifstream ans(ans_path);

    std::string s;
    ans >> s;
    bool expected = (s == "YES");

    // if (is_convex != expected) {
    //     std::cerr << "Points :\n";
    //     for (auto& p : v) {
    //         std::cerr << p.x << "  " << p.y << "\n";
    //     }
    // }
    ASSERT_EQ(is_convex, expected) << image;
  }
}
