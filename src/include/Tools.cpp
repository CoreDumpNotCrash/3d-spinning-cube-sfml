#include "Tools.hpp"
#include <cmath>

struct Point2D
{
  float x, y;
};
struct Point3D
{
  float x, y, z;
};

Point2D project_point(float distance, Point3D point, float scale)
{
  return {
    (point.x * scale ) / (point.z + distance),
    (point.y * scale ) / (point.z + distance)
  };
}

Point3D rotate_point_x(float rotation, Point3D point)
{
  return {
    point.x,
    point.y * std::cos(rotation) - point.z * std::sin(rotation),
    point.y * std::sin(rotation) + point.z * std::cos(rotation)
  };
}

Point3D rotate_point_y(float rotation, Point3D point)
{
  return {
    point.x * std::cos(rotation) + point.z * std::sin(rotation),
    point.y,
    -point.x * std::sin(rotation) + point.z * std::cos(rotation)
  };
}

Point3D rotate_point_z(float rotation, Point3D point)
{
  return {
    point.x * std::cos(rotation) - point.y * std::sin(rotation),
    point.x * std::sin(rotation) + point.y * std::cos(rotation),
    point.z
  };
}