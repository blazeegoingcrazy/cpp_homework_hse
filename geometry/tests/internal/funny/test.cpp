#include "geometry.hpp"

#include <cmath>
#include <limits>
#include <random>
#include <vector>

#include <gtest/gtest.h>

const char* achive_msg =
    "\n\nТы достиг такого уровня совершенства в коде, что само космическое "
    "сознание решило: «Такое "
    "невозможно, надо что-то придумать». И в последний момент случилось то, "
    "что не только не "
    "должно было случиться, но и противоречит самой концепции "
    "причинно-следственных "
    "связей.\nСерьезно, "
    "ты смог пройти все тесты, ошибившись в расстоянии точки до прямой, и это "
    "выстрелило только "
    "сейчас?)\nКоманда курса считает, что это абсолютно уникальная ачивка. "
    "Дорешай задачу до "
    "конца, затем пришли семинаристу в лс ссылку на этот пайплайн, на успешный "
    "пайплайн и скриншот "
    "этого сообщения. На последней лекции подойди к лектору за бонусной "
    "шоколадкой.\n";

namespace {

double RefDistancePP(const Point& a, const Point& b) {
  double dx = a.x - b.x;
  double dy = a.y - b.y;
  return std::sqrt(dx * dx + dy * dy);
}

enum class LineKind { TwoPoints, KB };

struct LineInfo {
  Line line;
  LineKind kind;

  // для варианта "две точки"
  Point a{}, b{};

  // для варианта "kx + b"
  double k = 0.0;
  double bb = 0.0;

  // конструктор для прямой, заданной двумя точками
  LineInfo(const Line& line, LineKind kind, const Point& a, const Point& b)
      : line(line),
        kind(kind),
        a(a),
        b(b) {
    // попытаться вывести k, b из двух точек
    double dx = b.x - a.x;
    if (std::abs(dx) > 1e-12) {
      k = (b.y - a.y) / dx;
      bb = a.y - k * a.x;
    } else {
      // вертикальная прямая: kx + b не существует
      k = std::numeric_limits<double>::infinity();
      bb = std::numeric_limits<double>::quiet_NaN();
    }
  }

  // конструктор для прямой вида y = kx + bb
  LineInfo(const Line& line, LineKind kind, double k, double bb)
      : line(line),
        kind(kind),
        k(k),
        bb(bb) {
    // выбираем две разные точки на этой прямой
    a = Point(0.0, bb);
    b = Point(1.0, k + bb);
  }
};

// случайная точка
Point RandomPoint(std::mt19937& gen,
                  std::uniform_real_distribution<double>& dist) {
  return Point(dist(gen), dist(gen));
}

// прямая через две разные точки
LineInfo RandomLineTwoPoints(std::mt19937& gen,
                             std::uniform_real_distribution<double>& dist) {
  Point a = RandomPoint(gen, dist);
  Point b;
  do {
    b = RandomPoint(gen, dist);
  } while (RefDistancePP(a, b) < 1e-6);  // не вырожденная

  Line l(a, b);
  return LineInfo(l, LineKind::TwoPoints, a, b);
}

// прямая вида y = kx + b
LineInfo RandomLineKB(std::mt19937& gen,
                      std::uniform_real_distribution<double>& dist) {
  double k = dist(gen);
  double bb = dist(gen);
  Line l(k, bb);
  return LineInfo(l, LineKind::KB, k, bb);
}

// прямая через точку и k : y - y0 = k (x - x0) => y = kx + (y0 - kx0)
LineInfo RandomLinePointK(std::mt19937& gen,
                          std::uniform_real_distribution<double>& dist) {
  Point p0 = RandomPoint(gen, dist);
  double k = dist(gen);
  double bb = p0.y - k * p0.x;
  Line l(p0, k);
  return LineInfo(l, LineKind::KB, k, bb);
}

// эталонное расстояние от точки до прямой
double RefDistancePL(const Point& p, const LineInfo& info) {
  if (info.kind == LineKind::TwoPoints) {
    const Point& a = info.a;
    const Point& b = info.b;
    double dx = b.x - a.x;
    double dy = b.y - a.y;
    double cross = dx * (p.y - a.y) - dy * (p.x - a.x);
    double len = std::sqrt(dx * dx + dy * dy);
    return std::abs(cross) / len;
  } else {  // LineKind::KB: y = kx + b
    double num = info.k * p.x - p.y + info.bb;
    double den = std::sqrt(info.k * info.k + 1.0);
    return std::abs(num) / den;
  }
}

}  // namespace

TEST(Geometry, FreeDistanceFunctions_BigRandom) {
  constexpr size_t kNumPoints = 1000;
  constexpr size_t kNumLines = 1000;
  constexpr double kEps = 1e-8;

  std::mt19937 gen(1337);
  std::uniform_real_distribution<double> dist(-1000.0, 1000.0);

  std::vector<Point> pts;
  pts.reserve(kNumPoints);
  for (size_t i = 0; i < kNumPoints; ++i) {
    pts.push_back(RandomPoint(gen, dist));
  }

  std::vector<LineInfo> lines;
  lines.reserve(kNumLines);
  for (size_t i = 0; i < kNumLines; ++i) {
    if (i % 3 == 0) {
      lines.push_back(RandomLineTwoPoints(gen, dist));
    } else if (i % 3 == 1) {
      lines.push_back(RandomLineKB(gen, dist));
    } else {
      lines.push_back(RandomLinePointK(gen, dist));
    }
  }

  // Point–Point
  for (size_t i = 0; i < kNumPoints; ++i) {
    for (size_t j = 0; j < kNumPoints; ++j) {
      const Point& a = pts[i];
      const Point& b = pts[j];

      double d1 = Distance(a, b);
      double d2 = Distance(b, a);
      double ref = RefDistancePP(a, b);

      ASSERT_NEAR(d1, d2, kEps) << "Asymmetry Distance(Point,Point) for i=" << i
                                << ", j=" << j << achive_msg;
      ASSERT_NEAR(d1, ref, kEps) << "Wrong Distance(Point,Point) for i=" << i
                                 << ", j=" << j << achive_msg;
    }
  }

  // Point–Line и Line–Point
  for (size_t i = 0; i < kNumPoints; ++i) {
    const Point& p = pts[i];
    for (size_t j = 0; j < kNumLines; ++j) {
      const LineInfo& info = lines[j];

      double d_pl = Distance(p, info.line);
      double d_lp = Distance(info.line, p);
      double ref = RefDistancePL(p, info);

      ASSERT_NEAR(d_pl, d_lp, kEps)
          << "Asymmetry Distance(Point,Line) for point " << i << ", line " << j
          << achive_msg;

      ASSERT_NEAR(d_pl, ref, kEps) << "Wrong Distance(Point,Line) for point "
                                   << i << ", line " << j << achive_msg;
    }
  }
}
