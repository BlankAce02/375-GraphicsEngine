/// \file Primitives.hpp
/// \brief Declarations of functions that generate the geometry of basic 3-D
///   shapes.
/// \author Chad Hogg & Calvin Becker
/// \version A07

#ifndef PRIMITIVES_HPP
#define PRIMITIVES_HPP

#include <vector>

#include "Vector3.hpp"

/// \brief Generates the geometry of an axis-aligned cube.
/// \param[in] center The center of the cube, in world coordinates.
/// \param[in] size The length of each edge of the cube.
/// \param[in] color The color that will be applied to every vertex.
/// \return Interleaved (X, Y, Z, R, G, B) vertex data for the cube's 12
///   triangles (36 vertices), each wound counter-clockwise as seen from
///   outside the cube, suitable for passing directly to Mesh::addGeometry.
std::vector<float>
makeCube (const Vector3& center, float size, const Vector3& color);

/// \brief Generates the geometry of an axis-aligned, square-based pyramid.
/// \param[in] center The center of the pyramid's square base, in world
///   coordinates.  The base is axis-aligned: its edges are parallel to the
///   X and Z axes.
/// \param[in] size The length of each edge of the square base.  The
///   pyramid's height is also size: its apex is directly above center, at
///   height center.m_y + size.
/// \param[in] color The color that will be applied to every vertex.
/// \return Interleaved (X, Y, Z, R, G, B) vertex data for the pyramid's 6
///   triangles (18 vertices) -- 2 for the square base and 1 for each of the
///   4 triangular sides -- each wound counter-clockwise as seen from
///   outside the pyramid, suitable for passing directly to
///   Mesh::addGeometry.
std::vector<float>
makePyramid (const Vector3& center, float size, const Vector3& color);

#endif//PRIMITIVES_HPP
