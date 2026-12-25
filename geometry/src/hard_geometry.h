#pragma once

#include "basic_geometry.h"
#include <vector>
#include <initializer_list>

class Shape {
public:
    virtual ~Shape() = default;

    // Геометрические характеристики
    virtual double Perimeter() const = 0;
    virtual double Area() const = 0;

    // Сравнение фигур
    virtual bool operator==(const Shape& another) const = 0;
    bool operator!=(const Shape& another) const {
        return !this->operator==(another);
    }
    virtual bool IsCongruentTo(const Shape& another) const = 0;
    virtual bool IsSimilarTo(const Shape& another) const = 0;

    // Принадлежность точки
    virtual bool ContainsPoint(const Point& point) const = 0;

    // Геом преобразования
    virtual void Rotate(const Point& center, double angle) = 0;
    virtual void Reflect(const Point& center) = 0;
    virtual void Reflect(const Line& axis) = 0; 
    virtual void Scale(const Point& center, double coefficient) = 0;
};

class Polygon : public Shape {
public:
    // Конструкторы
    Polygon(const std::vector<Point>& vec_points)
        : vertices_(vec_points)
    {
    }

    Polygon(std::initializer_list<Point> points)
        : vertices_(points)
    {
    }

    // Свои методы
    long long VerticesCount() const;
    const std::vector<Point>& GetVertices() const;
    bool IsConvex() const;

    // Наследуемые методы
    double Perimeter() const override;
    double Area() const override;

    bool operator==(const Shape& another) const override;
    bool operator!=(const Shape& another) const{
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
    std::vector<Point> vertices_;
};