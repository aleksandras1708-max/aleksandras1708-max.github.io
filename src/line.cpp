#include "line.hpp"
#include "numeric.hpp"
#include <cmath>

Line::Line(const Point& p1, const Point& p2) {
  a_ = p1.y - p2.y;
  b_ = p2.x - p1.x;
  c_ = p1.x * p2.y - p2.x * p1.y;
}

Line::Line(double k, double b) {
  a_ = -k;
  b_ = 1.0;
  c_ = -b;
}

Line::Line(const Point& p, double k) {
  a_ = -k;
  b_ = 1.0;
  c_ = k * p.x - p.y;
}

double Line::GetA() const {
  return a_;
}

double Line::GetB() const {
  return b_;
}

double Line::GetC() const {
  return c_;
}

bool operator==(const Line& lhs, const Line& rhs) {
  bool ab = std::abs(lhs.GetA() * rhs.GetB() - lhs.GetB() * rhs.GetA()) < kGeomEps;
  bool ac = std::abs(lhs.GetA() * rhs.GetC() - lhs.GetC() * rhs.GetA()) < kGeomEps;
  bool bc = std::abs(lhs.GetB() * rhs.GetC() - lhs.GetC() * rhs.GetB()) < kGeomEps;
  return ab && ac && bc;
}

bool operator!=(const Line& lhs, const Line& rhs) {
  return !(lhs == rhs);
}

double Distance(const Point& p, const Line& line) {
  double num = std::abs(line.GetA() * p.x + line.GetB() * p.y + line.GetC());
  double den = std::sqrt(line.GetA() * line.GetA() + line.GetB() * line.GetB());
  return num / den;
}

double Distance(const Line& line, const Point& p) {
  return Distance(p, line);
}
