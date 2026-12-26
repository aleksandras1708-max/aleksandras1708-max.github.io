#include "point.hpp"
#include <cmath>

bool AreEqual(double a, double b) {
  double diff = std::abs(a - b);
  double max_val = std::abs(a);
  if (std::abs(b) > max_val) {
    max_val = std::abs(b);
  }
  return diff <= kGeomEps * (1.0 + max_val);
}

Point::Point(double x_val, double y_val) {
  x = x_val;
  y = y_val;
}

bool operator==(const Point& lhs, const Point& rhs) {
  return std::abs(lhs.x - rhs.x) < kGeomEps && std::abs(lhs.y - rhs.y) < kGeomEps;
}

bool operator!=(const Point& lhs, const Point& rhs) {
  return !(lhs == rhs);
}

double Distance(const Point& lhs, const Point& rhs) {
  double dx = lhs.x - rhs.x;
  double dy = lhs.y - rhs.y;
  return std::sqrt(dx * dx + dy * dy);
}
