/// \file Primitives.cpp
/// \brief Definitions of functions that generate the geometry of basic 3-D
///   shapes.
/// \author Chad Hogg & Calvin Becker
/// \version A07

#include "Primitives.hpp"

std::vector<float>
makeCube (const Vector3& center, float size, const Vector3& color)
{
  const float s = size / 2.0f;

  // The eight corners of the cube.
  const Vector3 leftBottomBack (center.m_x - s, center.m_y - s, center.m_z - s);
  const Vector3 leftBottomFront (center.m_x - s, center.m_y - s, center.m_z + s);
  const Vector3 leftTopBack (center.m_x - s, center.m_y + s, center.m_z - s);
  const Vector3 leftTopFront (center.m_x - s, center.m_y + s, center.m_z + s);
  const Vector3 rightBottomBack (center.m_x + s, center.m_y - s, center.m_z - s);
  const Vector3 rightBottomFront (center.m_x + s, center.m_y - s, center.m_z + s);
  const Vector3 rightTopBack (center.m_x + s, center.m_y + s, center.m_z - s);
  const Vector3 rightTopFront (center.m_x + s, center.m_y + s, center.m_z + s);

  // Each of the cube's 6 faces is made of 2 triangles.  Every triangle is
  // wound counter-clockwise as seen from outside the cube (i.e. from the
  // direction that face's normal points), so that back-face culling works
  // correctly no matter which face the camera is looking at.
  const std::vector<Vector3> corners {
    // front (+Z)
    leftBottomFront, rightBottomFront, rightTopFront,
    leftBottomFront, rightTopFront, leftTopFront,
    // back (-Z)
    leftBottomBack, rightTopBack, rightBottomBack,
    leftBottomBack, leftTopBack, rightTopBack,
    // right (+X)
    rightBottomBack, rightTopFront, rightBottomFront,
    rightBottomBack, rightTopBack, rightTopFront,
    // left (-X)
    leftBottomBack, leftBottomFront, leftTopFront,
    leftBottomBack, leftTopFront, leftTopBack,
    // top (+Y)
    leftTopBack, leftTopFront, rightTopFront,
    leftTopBack, rightTopFront, rightTopBack,
    // bottom (-Y)
    leftBottomBack, rightBottomFront, leftBottomFront,
    leftBottomBack, rightBottomBack, rightBottomFront,
  };

  std::vector<float> geometry;
  geometry.reserve (corners.size () * 6);
  for (const Vector3& corner : corners) {
    geometry.push_back (corner.m_x);
    geometry.push_back (corner.m_y);
    geometry.push_back (corner.m_z);
    geometry.push_back (color.m_x);
    geometry.push_back (color.m_y);
    geometry.push_back (color.m_z);
  }
  return geometry;
}

std::vector<float>
makePyramid (const Vector3& center, float size, const Vector3& color)
{
  // TODO: Compute the 5 corners of a square-based pyramid: the 4 corners of
  //   a square base centered on `center` with edge length `size` (compare
  //   to the 4 "Back" or "Front" corners of the cube above), plus 1 apex
  //   directly above the center of the base at height `size`.
  const float s = size / 2.0f;

  // The four corners of the square base.
  const Vector3 leftBottomBack (center.m_x - s, center.m_y, center.m_z - s);
  const Vector3 leftBottomFront (center.m_x - s, center.m_y, center.m_z + s);
  const Vector3 rightBottomBack (center.m_x + s, center.m_y, center.m_z - s);
  const Vector3 rightBottomFront (center.m_x + s, center.m_y, center.m_z + s);
  // The apex
  const Vector3 apex (center.m_x, center.m_y + size, center.m_z);

  //
  // TODO: Build a std::vector of those corners describing the pyramid's 6
  //   triangles -- 2 for the base, 1 for each of the 4 sides -- each wound
  //   counter-clockwise as seen from outside the pyramid.  See makeCube
  //   above for the technique (and for how to check your winding: the
  //   cross product of the first two edges of a correctly-wound triangle
  //   points in the direction of that face's outward normal).
  const std::vector<Vector3> corners {
    //Bottom Square
    leftBottomBack, rightBottomFront, leftBottomFront,
    leftBottomBack, rightBottomBack, rightBottomFront,
    //Front Tri 
    leftBottomFront, rightBottomFront, apex,
    //Back Tri
    rightBottomBack, leftBottomBack, apex,
    //Right Tri
    rightBottomFront, rightBottomBack, apex,
    //Left Tri
    leftBottomBack, leftBottomFront, apex
  };

  // TODO: Turn that vector of corners into interleaved (X, Y, Z, R, G, B)
  //   floats and return it, exactly as makeCube does above.
  std::vector<float> geometry;
  geometry.reserve (corners.size () * 6);
  for (const Vector3& corner : corners) {
    geometry.push_back (corner.m_x);
    geometry.push_back (corner.m_y);
    geometry.push_back (corner.m_z);
    geometry.push_back (color.m_x);
    geometry.push_back (color.m_y);
    geometry.push_back (color.m_z);
  }

  return geometry;
}
