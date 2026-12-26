#include "square.hpp"

Square::Square(const Point& first, const Point& second) : Rectangle(first, second, 1.0) {}

Circle Square::CircumscribedCircle() const {
  Point center = Center();
  return Circle(center, Distance(center, vertices_[0]));
}

Circle Square::InscribedCircle() const {
  Point center = Center();
  double side = Distance(vertices_[0], vertices_[1]);
  return Circle(center, side / 2.0);
}
