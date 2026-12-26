#pragma once

struct Point {
  double x = 0.0;
  double y = 0.0;

  Point() = default;
  Point(double x_val, double y_val);
};

bool operator==(const Point& lhs, const Point& rhs);
bool operator!=(const Point& lhs, const Point& rhs);
double Distance(const Point& lhs, const Point& rhs);
