#ifndef TOOLS_HPP
#define TOOLS_HPP

struct Point2D
{
  float x, y;
};
struct Point3D
{
  float x, y, z;
};

Point2D project_point(float distance, Point3D point, float scale);
Point3D rotate_point_x(float rotation, Point3D point);
Point3D rotate_point_y(float rotation, Point3D point);
Point3D rotate_point_z(float rotation, Point3D point);

#endif