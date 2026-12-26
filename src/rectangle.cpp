#include "rectangle.hpp"
#include "numeric.hpp"
#include "vector.hpp"
#include <algorithm>
#include <cmath>

Rectangle::Rectangle(const Point& first, const Point& second, double ratio) {
  Vector diag = second - first;
  double len = diag.Length();
  if (len < kGeomEps) {
    vertices_ = {first, first, first, first};
    return;
  }

  Vector along = diag.Normalized();
  Vector left = along.Normal();

  double side1 = len * ratio / std::sqrt(ratio * ratio + 1.0);
  double side2 = len / std::sqrt(ratio * ratio + 1.0);
  double short_side = std::min(side1, side2);
  double long_side = std::max(side1, side2);

  Vector v_short = (short_side * short_side / len) * along + (short_side * long_side / len) * left;
  Vector v_long = (long_side * long_side / len) * along - (short_side * long_side / len) * left;

  Point p_left = first + v_short;
  Point p_right = first + v_long;
  vertices_ = {first, p_left, second, p_right};
}

Point Rectangle::Center() const {
  return Point((vertices_[0].x + vertices_[2].x) / 2.0,
               (vertices_[0].y + vertices_[2].y) / 2.0);
}

std::pair<Line, Line> Rectangle::Diagonals() const {
  return {Line(vertices_[0], vertices_[2]), Line(vertices_[1], vertices_[3])};
}
