#pragma once

#include "point.hpp"

class Line {
 private:
  double a_;
  double b_;
  double c_;

 public:
  Line(const Point& p1, const Point& p2);
  Line(double k, double b);
  Line(const Point& p, double k);

  double GetA() const;
  double GetB() const;
  double GetC() const;
};

bool operator==(const Line& lhs, const Line& rhs);
bool operator!=(const Line& lhs, const Line& rhs);
double Distance(const Point& p, const Line& line);
double Distance(const Line& line, const Point& p);
