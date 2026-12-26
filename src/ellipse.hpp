#pragma once

#include "shape.hpp"
#include "vector.hpp"
#include <utility>

class Ellipse : public Shape {
 protected:
  Point f1_;
  Point f2_;
  double dist_sum_ = 0.0;

  double SemiMajor() const;
  double SemiMinor() const;
  double FocalDist() const;
  Vector MainAxis() const;

 public:
  Ellipse(const Point& f1, const Point& f2, double dist_sum);

  std::pair<Point, Point> Focuses() const;
  std::pair<Line, Line> Directrices() const;
  double Eccentricity() const;
  Point Center() const;

  double Perimeter() const override;
  double Area() const override;

  bool operator==(const Shape& another) const override;
  bool IsCongruentTo(const Shape& another) const override;
  bool IsSimilarTo(const Shape& another) const override;
  bool ContainsPoint(const Point& point) const override;

  void Rotate(const Point& center, double angle) override;
  void Reflect(const Point& center) override;
  void Reflect(const Line& axis) override;
  void Scale(const Point& center, double coefficient) override;
};
