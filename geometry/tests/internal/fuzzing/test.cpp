#include "geometry.hpp"

#include <algorithm>
#include <cmath>
#include <map>
#include <memory>
#include <random>
#include <vector>

#include <gtest/gtest.h>

const char* image =
    "\n"
    "⣿⣿⣿⣿⣿⣿⣿⣿⡿⣇⣨⣭⣭⣯⣭⣽⣟⡻⢿⣿⣿⣿⣿⣿⣿⡇⠀⠀⣸\n"
    "⣿⣿⣿⣿⣿⣿⢟⡽⣪⣾⡟⡭⠭⠛⠛⠛⠭⢍⢳⣮⡻⣿⣿⣿⣿⣿⠀⠀⣸\n"
    "⣿⣿⣿⣿⡿⣵⢯⣾⣏⡟⡤⣒⡋⡥⣸⣧⢨⣐⣂⡛⣿⣎⢿⣿⣿⣿⠀⠀⣿\n"
    "⣿⣿⣿⣿⢹⡟⣾⣿⠙⣸⢳⣿⢷⠃⣿⣿⡇⣿⡟⣧⢻⣿⡞⣿⣿⣿⡀⠀⣿\n"
    "⣿⣿⣿⣿⣿⣷⣇⣿⣄⡏⠈⢿⠘⡰⣿⣿⡇⠹⠇⢽⠸⣿⡇⣿⣿⣿⠆⠀⣿\n"
    "⣿⣿⣿⣿⣿⢿⢻⣿⠸⠄⠂⠛⢠⡘⠈⢿⢗⠈⢿⣜⠇⣿⡇⣿⣿⣿⡄⠀⣿\n"
    "⣿⣿⣿⡿⣹⠸⣼⠟⡄⢃⠐⣦⠸⣿⣿⣿⣿⢠⣴⠙⠢⢻⡇⣿⣿⠉⠀⠀⣿\n"
    "⣿⣿⣿⡇⡇⣤⡿⣰⢳⣼⣿⣮⣜⣿⣿⣿⣿⣥⣶⣾⢻⡪⠃⣿⣿⠀⠀⠀⣿\n"
    "⣿⣿⣿⢻⢸⡇⣷⠘⣾⣷⣽⣻⢿⣿⣿⡿⣿⡿⣻⣵⣟⢠⡇⣿⡇⠀⠀⠀⣿\n"
    "⣿⣿⣏⡇⣼⠁⣿⡇⢮⢻⢿⣿⣷⣝⣿⣾⣻⣿⣿⠟⣁⢸⣳⠛⠀⠀⠀⠀⣿\n"
    "⣿⣿⣹⢱⡏⠇⣿⣧⡜⠸⠗⣽⣿⣿⢨⣅⣿⣿⣏⢾⣹⡼⣾⣿⣿⣿⣶⣶⣿\n"
    "⣿⣧⢃⣿⠁⠀⢿⣿⡞⡘⣽⣿⣿⡏⣿⡿⠸⣿⣿⣆⠃⠹⣿⣿⣿⣿⣷⣶⣮\n"
    "⣿⡌⣼⡏⠀⠀⠈⢿⡿⣴⣿⣿⡿⡘⠋⠙⢳⡹⣿⣿⣧⡀⠈⠻⣿⣿⣿⣿⠉\n"
    "⣿⢳⡿⡀⢀⡴⣛⢪⣾⣿⣿⡿⣹⣿⣦⠀⢸⣶⡹⣿⣿⣿⣮⡢⡘⣿⣿⣿⣀\n"
    "⡿⣼⡇⢣⢏⣞⣵⣿⣿⣿⡿⠑⣛⣩⠭⠥⠠⠭⢥⠙⠿⣿⣿⣿⣆⢸⣿⣿⠃\n";

using TransformFunc = std::function<void(Shape&)>;
std::random_device rd;
std::mt19937 gen(rd());
std::uniform_real_distribution<> rand_coord(-10.0, 10.0);
std::uniform_real_distribution<> rand_angle(0.0, 360.0);
std::uniform_real_distribution<> rand_scale_factor(0.5, 2.0);
std::uniform_real_distribution<> rand_scale_more_1(2.0, 10.0);

enum class Action { Reflect, Rotate, Scale };
using TransformFunc = std::function<void(Shape&)>;

template <Action a>
struct TransformFuncFactory {
  template <typename... Args>
  static TransformFunc Create(Args&&... args) {
    return [... captured = std::forward<Args>(args)](Shape& shape) mutable {
      Apply(shape, std::forward<Args>(captured)...);
    };
  }

 private:
  template <typename... Args>
  static void Apply(Shape& shape, Args&&... args) {
    if constexpr (a == Action::Rotate) {
      shape.Rotate(std::forward<Args>(args)...);
    } else if constexpr (a == Action::Scale) {
      shape.Scale(std::forward<Args>(args)...);
    } else if constexpr (a == Action::Reflect) {
      shape.Reflect(std::forward<Args>(args)...);
    }
  }
};

using Rotf = TransformFuncFactory<Action::Rotate>;
using Reff = TransformFuncFactory<Action::Reflect>;
using Sf = TransformFuncFactory<Action::Scale>;

class RandomFuncManager {
 public:
  inline static std::vector<Action> possible_actions = {Action::Reflect,
                                                        Action::Rotate};

  static TransformFunc MakeRandomTransform(int module) {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> pick(0, 12);
    // 0=Rotate, 1=Reflect(p1,p2), 2=Reflect(Line), 3=Scale(p, k)

    std::uniform_real_distribution<double> rnd(-10.0, 10.0);
    std::uniform_real_distribution<double> rnd_k(-3.0, 3.0);
    std::uniform_real_distribution<double> rnd_b(-10.0, 10.0);
    std::uniform_real_distribution<double> rnd_pos(
        0.5, 2);  //(-10.0, 10.0); //(0.5, 2);

    auto rnd_point = [&]() {
      return Point{rand_coord(gen), rand_coord(gen)};
    };

    while (true) {
      switch ((pick(gen) % module)) {
        case 0: {  // Rotate
          if (std::find(possible_actions.begin(), possible_actions.end(),
                        Action::Rotate) == possible_actions.end()) {
            continue;
          }
          // std::cerr << "Rotate chosen\n";
          Point center = rnd_point();
          double angle = rand_angle(gen);
          return Rotf::Create(center, angle);
        }

        case 1: {  // Reflect by two points (direct line)
          if (std::find(possible_actions.begin(), possible_actions.end(),
                        Action::Reflect) == possible_actions.end()) {
            continue;
          }
          // std::cerr << "Reflect chosen\n";
          Point a = rnd_point();
          return Reff::Create(a);
        }

        case 2: {  // Reflect by Line
          if (std::find(possible_actions.begin(), possible_actions.end(),
                        Action::Reflect) == possible_actions.end()) {
            continue;
          }
          // std::cerr << "Reflect by Line chosen\n";
          int variant = std::uniform_int_distribution<int>(0, 2)(gen);
          Line line = [&]() {
            switch (variant) {
              case 0:
                return Line(rnd_point(), rnd_point());
              case 1:
                return Line(rnd_point(), rnd_k(gen));
              case 2:
                return Line(rnd_k(gen), rnd_b(gen));
            }
            return Line(rnd_point(), rnd_point());
          }();

          return Reff::Create(line);
        }

        case 3: {  // Scale
          if (std::find(possible_actions.begin(), possible_actions.end(),
                        Action::Scale) == possible_actions.end()) {
            continue;
          }
          // std::cerr << "Scale chosen\n";
          Point center = rnd_point();
          double coeff = rnd_pos(gen);
          while (std::abs(coeff) <= 0.999) {
            coeff = rnd_pos(gen);
          }
          return Sf::Create(center, coeff);
        }
      }
    }

    return Sf::Create(Point{}, 1.0);  // fallback
  }
};

auto rnd_f = RandomFuncManager::MakeRandomTransform;
const double kEps = 1e-4;

template <typename T>
struct TypeToIndex {};

template <>
struct TypeToIndex<Triangle*> {
  static constexpr size_t kValue = 0;
};

template <>
struct TypeToIndex<Polygon*> {
  static constexpr size_t kValue = 1;
};

template <>
struct TypeToIndex<Ellipse*> {
  static constexpr size_t kValue = 2;
};

template <>
struct TypeToIndex<Circle*> {
  static constexpr size_t kValue = 3;
};

template <>
struct TypeToIndex<Rectangle*> {
  static constexpr size_t kValue = 4;
};

template <>
struct TypeToIndex<Square*> {
  static constexpr size_t kValue = 5;
};

template <typename T>
const T* GetShape(const std::vector<std::shared_ptr<Shape>>& shapes) {
  return dynamic_cast<const T*>(shapes[TypeToIndex<T*>::kValue].get());
}

class GeometryTest : public ::testing::Test {
 protected:
  std::vector<Point> random_base_points;

  std::shared_ptr<Triangle> original_triangle;
  std::shared_ptr<Polygon> original_polygon;
  bool is_polygon_convex;
  std::shared_ptr<Ellipse> original_ellipse;
  double original_eccentricity;
  std::shared_ptr<Circle> original_circle;
  std::shared_ptr<Rectangle> original_rectangle;
  std::shared_ptr<Square> original_square;

  std::vector<std::shared_ptr<Shape>> original_fig;
  std::vector<std::shared_ptr<Shape>> current_fig;
  std::map<size_t, std::string> fig_name;

  void RegenerateBasePoints() {
    random_base_points.clear();
    random_base_points.reserve(7);
    for (int i = 0; i < 7; ++i) {
      random_base_points.emplace_back(rand_coord(gen), rand_coord(gen));
    }
  }

  void SetUp() override {
    const double k_min_area = 1e-4;

    do {
      RegenerateBasePoints();

      const Point& v1 = random_base_points[0];
      const Point& v2 = random_base_points[1];
      const Point& v3 = random_base_points[2];
      const Point& v4 = random_base_points[3];
      const Point& v5 = random_base_points[4];
      const Point& v6 = random_base_points[5];
      const Point& v7 = random_base_points[6];

      original_triangle = std::make_shared<Triangle>(v1, v2, v3);
      auto current_triangle = std::make_shared<Triangle>(*original_triangle);

      original_polygon = std::make_shared<Polygon>(
          std::initializer_list<Point>{v1, v2, v3, v4, v5, v6, v7});
      auto current_polygon = std::make_shared<Polygon>(
          std::initializer_list<Point>{v5, v6, v7, v1, v2, v3, v4});
      is_polygon_convex = current_polygon->IsConvex();

      original_ellipse = std::make_shared<Ellipse>(
          v1, v2,
          rand_scale_more_1(gen) *
              std::pow(std::pow(v2.x - v1.x, 2.0) + std::pow(v2.y - v1.y, 2.0),
                       0.5));
      auto current_ellipse = std::make_shared<Ellipse>(*original_ellipse);
      original_eccentricity = original_ellipse->Eccentricity();

      original_circle = std::make_shared<Circle>(
          v3, std::abs(rand_scale_factor(gen) * rand_scale_factor(gen)));
      auto current_circle = std::make_shared<Circle>(*original_circle);

      original_rectangle =
          std::make_shared<Rectangle>(v6, v2, rand_scale_factor(gen));
      auto current_rectangle = std::make_shared<Rectangle>(*original_rectangle);

      original_square = std::make_shared<Square>(v4, v7);
      auto current_square = std::make_shared<Square>(*original_square);

      original_fig = {original_triangle, original_polygon,   original_ellipse,
                      original_circle,   original_rectangle, original_square};

      current_fig = {current_triangle, current_polygon,   current_ellipse,
                     current_circle,   current_rectangle, current_square};

      fig_name = {{0, "triangle"}, {1, "polygon"},   {2, "ellipse"},
                  {3, "circle"},   {4, "rectangle"}, {5, "square"}};

    } while (original_triangle->Area() <= k_min_area ||
             original_polygon->Area() <= k_min_area ||
             original_ellipse->Area() <= k_min_area ||
             original_circle->Area() <= k_min_area ||
             original_rectangle->Area() <= k_min_area ||
             original_square->Area() <= k_min_area);
  }
};

template <typename T1, typename T2>
bool Ap(T1 a, T2 b) {
  return std::abs(static_cast<double>(a) - static_cast<double>(b)) <= kEps;
}

void CheckTriangle(const Triangle* shape) {
  const auto& v = shape->GetVertices();
  Point a = v[0], b = v[1], c = v[2];

  Point centroid = shape->Centroid();
  Point h = shape->Orthocenter();
  Circle csc = shape->CircumscribedCircle();
  Circle icc = shape->InscribedCircle();
  Circle npc = shape->NinePointsCircle();
  Line euler = shape->EulerLine();
  Polygon poly(*shape);

  ASSERT_TRUE(poly.ContainsPoint(icc.Center()));
  ASSERT_TRUE(poly.ContainsPoint(centroid));
  ASSERT_TRUE(csc.Area() > icc.Area());
  ASSERT_TRUE(poly.IsConvex());

  {
    long double rb = csc.Radius();
    long double r = icc.Radius();
    long double rhs = Distance(csc.Center(), icc.Center());
    long double lhs = rb * rb - 2 * r * rb;
    lhs /= rhs;

    ASSERT_NEAR(lhs, rhs, static_cast<long double>(kEps))
        << "|OI|^2 = r^2 - 2rR" << image;
  }

  {
    long double ad = Distance(b, c);
    long double bd = Distance(a, c);
    long double cd = Distance(a, b);

    long double rb = csc.Radius();
    long double r = icc.Radius();
    long double p = (ad + bd + cd) / 2.0;

    long double area1 = poly.Area();
    long double area2 = p * r;
    long double area3 = ad * bd * cd / (4 * rb);

    ASSERT_NEAR(area1, area2, static_cast<long double>(kEps))
        << "S = p*r = abc/(4R)" << image;
    ASSERT_NEAR(area1, area3, static_cast<long double>(kEps))
        << "S = p*r = abc/(4R)" << image;
    ;
  }

  {
    Point o = csc.Center();

    ASSERT_NEAR(Distance(centroid, euler), 0.0, kEps)
        << "Прямая Эйлера: G, o, h должны лежать на ней.\nЦентр 9-точечной "
           "окружности — "
           "середина OH."
        << image;
    ASSERT_NEAR(Distance(o, euler), 0.0, kEps)
        << "Прямая Эйлера: G, o, h должны лежать на ней.\nЦентр 9-точечной "
           "окружности — "
           "середина OH."
        << image;
    ASSERT_NEAR(Distance(h, euler), 0.0, kEps)
        << "Прямая Эйлера: G, o, h должны лежать на ней.\nЦентр 9-точечной "
           "окружности — "
           "середина OH."
        << image;

    Point mid_oh{(o.x + h.x) / 2, (o.y + h.y) / 2};
    ASSERT_NEAR(Distance(mid_oh, npc.Center()), 0.0, kEps)
        << "Прямая Эйлера: G, o, h должны лежать на ней.\nЦентр 9-точечной "
           "окружности — "
           "середина OH."
        << image;
  }

  Point gergonne{
      (Distance(b, c) * Distance(b, c) * a.x +
       Distance(a, c) * Distance(a, c) * b.x +
       Distance(a, b) * Distance(a, b) * c.x) /
          (Distance(b, c) * Distance(b, c) + Distance(a, c) * Distance(a, c) +
           Distance(a, b) * Distance(a, b)),

      (Distance(b, c) * Distance(b, c) * a.y +
       Distance(a, c) * Distance(a, c) * b.y +
       Distance(a, b) * Distance(a, b) * c.y) /
          (Distance(b, c) * Distance(b, c) + Distance(a, c) * Distance(a, c) +
           Distance(a, b) * Distance(a, b))};

  ASSERT_TRUE(poly.ContainsPoint(gergonne)) << "Точка Жергона" << image;

  {
    double ad = Distance(b, c);
    double bd = Distance(a, c);
    double cd = Distance(a, b);

    Point nagel{(ad * a.x + bd * b.x + cd * c.x) / (ad + bd + cd),
                (ad * a.y + bd * b.y + cd * c.y) / (ad + bd + cd)};

    // Точка Нагеля всегда лежит внутри треугольника
    ASSERT_TRUE(poly.ContainsPoint(nagel)) << "Точка Нагеля" << image;
  }

  auto foot = [](Point p, Point a, Point b) -> Point {
    Line ab(a, b);
    Line perp(p, -1.0 / ((b.y - a.y) / (b.x - a.x)));  // перпендикуляр
    // Пересечение прямых ab и perp
    // Решаем через параметрическую форму
    double dx1 = b.x - a.x, dy1 = b.y - a.y;
    double dx2 = a.y - b.y, dy2 = b.x - a.x;
    // Перпендикуляр: (dx2, dy2)
    double det = dx1 * dy2 - dy1 * dx2;
    double t = ((p.x - a.x) * dy2 - (p.y - a.y) * dx2) / det;
    return {a.x + t * dx1, a.y + t * dy1};
  };

  // Берём точку на описанной окружности: midpoint(o, a) вращённая немного
  Point o = csc.Center();
  double r = csc.Radius();
  Point p = {o.x + r * 0.7,
             o.y + r * 0.714285};  // просто любая точка на окружности
  // нормируем на окружность
  double k = r / Distance(o, p);
  p = {o.x + (p.x - o.x) * k, o.y + (p.y - o.y) * k};

  Point h1 = foot(p, a, b);
  Point h2 = foot(p, b, c);
  Point h3 = foot(p, c, a);

  // Проверяем коллинеарность: площадь треугольника H1H2H3 = 0
  auto area = [](Point p, Point q, Point r) {
    return fabs((q.x - p.x) * (r.y - p.y) - (q.y - p.y) * (r.x - p.x)) / 2.0;
  };

  ASSERT_NEAR(area(h1, h2, h3), 0.0, kEps) << "Прямая Симсона" << image;
}

TEST(Geometry, TestTransformationComposition) {
  Point v1(rand_coord(gen), rand_coord(gen));
  Point v2(rand_coord(gen), rand_coord(gen));
  Point v3(rand_coord(gen), rand_coord(gen));
  Triangle original_triangle(v1, v2, v3);
  Triangle current_triangle = original_triangle;
  Point center(rand_coord(gen), rand_coord(gen));
  const int num_pairs = 10;
  std::vector<TransformFunc> transformations;
  for (int i = 0; i < num_pairs; ++i) {
    double angle = rand_angle(gen);
    transformations.push_back(Rotf::Create(center, angle));
    transformations.push_back(Rotf::Create(center, -angle));
    transformations.push_back(Reff::Create(center));
    transformations.push_back(Reff::Create(center));
    double k = rand_scale_factor(gen);
    transformations.push_back(Sf::Create(center, k));
    transformations.push_back(Sf::Create(center, 1.0 / k));
  }
  std::shuffle(transformations.begin(), transformations.end(), gen);
  for (size_t i = 0; i < transformations.size(); ++i) {
    transformations[i](current_triangle);
  }
  bool passed = (current_triangle == original_triangle);
  ASSERT_TRUE(passed) << "bad transformation operations, pls report";
}

TEST_F(GeometryTest, RoundTransformation) {
  for (size_t idx = 0; idx < current_fig.size(); ++idx) {
    ASSERT_TRUE(*(original_fig[idx]) == *(current_fig[idx]))
        << "повращали и хватит " << fig_name[idx] << " на итерации " << 0
        << image;
  }
  for (size_t n = 1; n < 5'000; ++n) {
    Point center(rand_coord(gen), rand_coord(gen));
    auto rotate_by_n_deg = Rotf::Create(center, 360.0 / n);
    for (size_t i = 0; i < n; ++i) {
      for (auto& fig : current_fig) {
        rotate_by_n_deg(*fig);
      }
    }
    for (size_t idx = 0; idx < current_fig.size(); ++idx) {
      ASSERT_TRUE(*(original_fig[idx]) == *(current_fig[idx]))
          << "повращали и хватит " << fig_name[idx] << " на итерации " << n
          << image;
      ASSERT_TRUE(Ap(original_fig[idx]->Area(), current_fig[idx]->Area()))
          << "повращали и площадь изменилась??? " << fig_name[idx]
          << " на итерации " << n << image;
      ASSERT_TRUE(
          Ap(original_fig[idx]->Perimeter(), current_fig[idx]->Perimeter()))
          << "повращали и периметр изменился??? " << fig_name[idx]
          << " на итерации " << n << image;
    }
    ASSERT_TRUE(GetShape<Polygon>(current_fig)->IsConvex() == is_polygon_convex)
        << "а как это многоугольник уже " << (is_polygon_convex ? "не " : "")
        << "выпуклый?" << image;
    ASSERT_TRUE(Ap(GetShape<Ellipse>(current_fig)->Eccentricity(),
                   original_eccentricity))
        << "а как это эксцентриситет поменялся?" << image;
    CheckTriangle(GetShape<Triangle>(current_fig));
  }
}

void ResetOriginalFromCurrent(
    std::vector<std::shared_ptr<Shape>>& originals,
    const std::vector<std::shared_ptr<Shape>>& currents) {
  for (size_t idx = 0; idx < originals.size(); ++idx) {
    Shape* o = originals[idx].get();
    Shape* c = currents[idx].get();

    // Порядок важен: сначала самые "глубокие" наследники
    if (auto* tri = dynamic_cast<Triangle*>(o)) {
      auto* cur = dynamic_cast<Triangle*>(c);
      ASSERT_NE(cur, nullptr);
      *cur = *tri;
      // std::cout << tri->Area() << "      " << cur->Area() << "\n";
    } else if (auto* sq = dynamic_cast<Square*>(o)) {
      auto* cur = dynamic_cast<Square*>(c);
      ASSERT_NE(cur, nullptr);
      *cur = *sq;
    } else if (auto* rect = dynamic_cast<Rectangle*>(o)) {
      auto* cur = dynamic_cast<Rectangle*>(c);
      ASSERT_NE(cur, nullptr);
      *cur = *rect;
    } else if (auto* circ = dynamic_cast<Circle*>(o)) {
      auto* cur = dynamic_cast<Circle*>(c);
      ASSERT_NE(cur, nullptr);
      *cur = *circ;
      // std::cout << circ->Center().x << " " << circ->Center().y << "      " <<
      // cur->Center().x << " " << cur->Center().y << "\n";
    } else if (auto* ell = dynamic_cast<Ellipse*>(o)) {
      auto* cur = dynamic_cast<Ellipse*>(c);
      ASSERT_NE(cur, nullptr);
      *cur = *ell;
    } else if (auto* poly = dynamic_cast<Polygon*>(o)) {
      auto* cur = dynamic_cast<Polygon*>(c);
      ASSERT_NE(cur, nullptr);
      *cur = *poly;
    } else {
      FAIL() << "Ты мне чё скормил?" << image;
    }
  }
}

TEST_F(GeometryTest, RandomRotateReflect) {
  RandomFuncManager::possible_actions = {Action::Reflect, Action::Rotate};

  for (size_t idx = 0; idx < current_fig.size(); ++idx) {
    ASSERT_TRUE(*(original_fig[idx]) == *(current_fig[idx]));
    ASSERT_TRUE(original_fig[idx]->IsCongruentTo(*(current_fig[idx])))
        << "повертели и хватит " << fig_name[idx] << " на итерации " << 0
        << image;
  }
  for (size_t i = 1; i < 1'000'000; ++i) {
    auto changer = rnd_f(3);
    for (auto& fig : current_fig) {
      changer(*fig);
    }
    for (size_t idx = 0; idx < current_fig.size(); ++idx) {
      ASSERT_TRUE(original_fig[idx]->IsCongruentTo(*(current_fig[idx])))
          << "повертели и хватит " << fig_name[idx] << " на итерации " << i
          << image;
      ASSERT_TRUE(Ap(original_fig[idx]->Area(), current_fig[idx]->Area()))
          << "повертели и площадь изменилась??? " << fig_name[idx]
          << " на итерации " << i << image;
      ASSERT_TRUE(
          Ap(original_fig[idx]->Perimeter(), current_fig[idx]->Perimeter()))
          << "повертели и периметр изменился??? " << fig_name[idx]
          << " на итерации " << i << image;
    }
    ASSERT_TRUE(GetShape<Polygon>(current_fig)->IsConvex() == is_polygon_convex)
        << "а как это многоугольник уже " << (is_polygon_convex ? "не " : "")
        << "выпуклый?" << image;
    ASSERT_TRUE(Ap(GetShape<Ellipse>(current_fig)->Eccentricity(),
                   original_eccentricity))
        << "а как это эксцентриситет поменялся?" << image;
    CheckTriangle(GetShape<Triangle>(current_fig));

    if (i % 30 == 0) {
      ResetOriginalFromCurrent(original_fig, current_fig);
      // std::cerr << "resetted originalzzz\n";
    }
  }
}

TEST_F(GeometryTest, RandomRotateReflectScale) {
  RandomFuncManager::possible_actions = {Action::Reflect, Action::Rotate,
                                         Action::Scale};

  for (size_t idx = 0; idx < current_fig.size(); ++idx) {
    ASSERT_TRUE(original_fig[idx]->IsSimilarTo(*(current_fig[idx])))
        << "покрутили и хватит " << fig_name[idx] << " на итерации " << 0
        << image;
  }
  for (size_t i = 1; i < 1'000'000; ++i) {
    auto changer = rnd_f(4);
    for (auto& fig : current_fig) {
      changer(*fig);
    }
    for (size_t idx = 0; idx < current_fig.size(); ++idx) {
      ASSERT_TRUE(original_fig[idx]->IsSimilarTo(*(current_fig[idx])))
          << "покрутили и хватит " << fig_name[idx] << " на итерации " << i
          << image;
    }
    ASSERT_TRUE(GetShape<Polygon>(current_fig)->IsConvex() == is_polygon_convex)
        << "а как это многоугольник уже " << (is_polygon_convex ? "не " : "")
        << "выпуклый?" << image;
    ASSERT_TRUE(Ap(GetShape<Ellipse>(current_fig)->Eccentricity(),
                   original_eccentricity))
        << "а как это эксцентриситет поменялся?" << image;
    CheckTriangle(GetShape<Triangle>(current_fig));

    if (i % 30 == 0) {
      ResetOriginalFromCurrent(original_fig, current_fig);
      // std::cerr << "resetted originalzzz\n";
    }
  }
}
