#include "ellipse.hpp"
#include "numeric.hpp"
#include "transform.hpp"
#include <cmath>

Ellipse::Ellipse(const Point& f1, const Point& f2, double dist_sum) {
  f1_ = f1;
  f2_ = f2;
  dist_sum_ = dist_sum;
}

double Ellipse::SemiMajor() const {
  return dist_sum_ / 2.0;
}

double Ellipse::FocalDist() const {
  return Distance(f1_, f2_) / 2.0;
}

double Ellipse::SemiMinor() const {
  double a = SemiMajor();
  double c = FocalDist();
  double diff = a * a - c * c;
  if (diff <= 0.0) {
    return 0.0;
  }
  return std::sqrt(diff);
}

Point Ellipse::Center() const {
  return Point((f1_.x + f2_.x) / 2.0, (f1_.y + f2_.y) / 2.0);
}

Vector Ellipse::MainAxis() const {
  return (f2_ - f1_).Normalized();
}

double Ellipse::Eccentricity() const {
  double a = SemiMajor();
  if (a == 0.0) {
    return 0.0;
  }
  return FocalDist() / a;
}

std::pair<Point, Point> Ellipse::Focuses() const {
  return {f1_, f2_};
}

std::pair<Line, Line> Ellipse::Directrices() const {
  Point center = Center();
  Vector axis = MainAxis();
  double a = SemiMajor();
  double c = FocalDist();

  if (c < kGeomEps) {
    Point far_pt = center + Vector(1.0, 0.0) * 1e18;
    Line d(far_pt, far_pt + Vector(0.0, 1.0));
    return {d, d};
  }

  double shift = (a * a) / c;
  Point p1 = center + axis * shift;
  Point p2 = center - axis * shift;
  Vector perp = axis.Normal();

  Line d1(p1, p1 + perp);
  Line d2(p2, p2 + perp);
  return {d1, d2};
}

double Ellipse::Perimeter() const {
  return 4.0 * SemiMajor() * std::comp_ellint_2(Eccentricity());
}

double Ellipse::Area() const {
  return kGeomPi * SemiMajor() * SemiMinor();
}

bool Ellipse::operator==(const Shape& another) const {
  const Ellipse* other = dynamic_cast<const Ellipse*>(&another);
  if (other == nullptr) {
    return false;
  }
  if (!AreEqual(dist_sum_, other->dist_sum_)) {
    return false;
  }
  bool direct = (f1_ == other->f1_ && f2_ == other->f2_);
  bool swapped = (f1_ == other->f2_ && f2_ == other->f1_);
  return direct || swapped;
}

bool Ellipse::IsCongruentTo(const Shape& another) const {
  const Ellipse* other = dynamic_cast<const Ellipse*>(&another);
  if (other == nullptr) {
    return false;
  }
  double a1 = SemiMajor();
  double b1 = SemiMinor();
  double a2 = other->SemiMajor();
  double b2 = other->SemiMinor();
  bool direct = AreEqual(a1, a2) && AreEqual(b1, b2);
  bool swapped = AreEqual(a1, b2) && AreEqual(b1, a2);
  return direct || swapped;
}

bool Ellipse::IsSimilarTo(const Shape& another) const {
  const Ellipse* other = dynamic_cast<const Ellipse*>(&another);
  if (other == nullptr) {
    return false;
  }
  return AreEqual(Eccentricity(), other->Eccentricity());
}

bool Ellipse::ContainsPoint(const Point& point) const {
  Point center = Center();
  Vector axis = MainAxis();
  Vector v = point - center;
  double a = SemiMajor();
  double b = SemiMinor();

  if (a < kGeomEps || b < kGeomEps) {
    return false;
  }
  if (axis.Length() < kGeomEps) {
    return v.Length() <= a + kGeomEps;
  }
  double x_proj = v.Dot(axis) / a;
  double y_proj = v.Dot(axis.Normal()) / b;
  return x_proj * x_proj + y_proj * y_proj <= 1.0 + kGeomEps;
}

void Ellipse::Rotate(const Point& center, double angle) {
  f1_ = RotatePoint(f1_, center, angle);
  f2_ = RotatePoint(f2_, center, angle);
}

void Ellipse::Reflect(const Point& center) {
  f1_ = ReflectPoint(f1_, center);
  f2_ = ReflectPoint(f2_, center);
}

void Ellipse::Reflect(const Line& axis) {
  f1_ = ReflectPoint(f1_, axis);
  f2_ = ReflectPoint(f2_, axis);
}

void Ellipse::Scale(const Point& center, double coefficient) {
  f1_ = ScalePoint(f1_, center, coefficient);
  f2_ = ScalePoint(f2_, center, coefficient);
  dist_sum_ *= std::abs(coefficient);
}
