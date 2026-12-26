#include "circle.hpp"

Circle::Circle(const Point& center, double radius)
    : Ellipse(center, center, 2.0 * radius) {}

double Circle::Radius() const {
  return dist_sum_ / 2.0;
}
