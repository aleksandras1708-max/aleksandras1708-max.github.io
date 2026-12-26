#include "numeric.hpp"
#include <cmath>

bool AreEqual(double a, double b) {
  double diff = std::abs(a - b);
  double max_val = std::abs(a);
  if (std::abs(b) > max_val) {
    max_val = std::abs(b);
  }
  return diff <= kGeomEps * (1.0 + max_val);
}
