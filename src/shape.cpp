#include "shape.hpp"

bool Shape::operator!=(const Shape& another) const {
  return !(*this == another);
}
