/// \file Mesh.hpp
/// \brief Declaration of Mesh class and any associated global functions.
/// \author Chad Hogg & Calvin Becker
/// \version A02

#ifndef MESH_HPP
#define MESH_HPP

#include <vector>

#include <glm/mat4x4.hpp>

#include "OpenGLContext.hpp"
#include "ShaderProgram.hpp"

/// \brief An object that exists in the world, which consists of one or more
///   3-D triangles.
class Mesh
{
public:

  /// \brief Constructs an empty Mesh with no triangles.
  /// \param context A pointer to an object through which the Mesh will be able
  ///   to make OpenGL calls.
  /// \post A unique VAO and VBO have been generated for this Mesh and stored
  ///   for later use.
  Mesh (OpenGLContext* context);

  /// \brief Destructs this Mesh.
  /// \post The VAO and VBO associated with this Mesh have been deleted.
  ~Mesh ();

  /// \brief Copy constructor removed because you shouldn't be copying Meshes.
  Mesh (const Mesh&) = delete;

  /// \brief Assignment operator removed because you shouldn't be assigning
  ///   Meshes.
  Mesh&
  operator= (const Mesh&) = delete;

  /// \brief Adds the geometry of [additional] triangles to this Mesh.
  /// \param[in] geometry A collection of vertex data for 1 or more triangles.
  ///   Each vertex must contain interleaved 3-D position and 3-D color data
  ///   (X, Y, Z, R, G, B) and the vector must contain complete triangles (3
  ///   vertices each).
  /// \pre This Mesh has not yet been prepared.
  /// \post The geometry has been appended to this Mesh's internal geometry
  ///   store for future use.
  void
  addGeometry (const std::vector<float>& geometry);

  /// \brief Copies this Mesh's geometry into this Mesh's VBO and sets up its
  ///   VAO.
  /// \pre This Mesh has not yet been prepared.
  /// \post The first two vertex attributes have been enabled, with
  ///   interleaved 3-part positions and 3-part colors.
  /// \post This Mesh's geometry has been copied to its VBO.
  void
  prepareVao ();

  /// \brief Draws this Mesh in OpenGL.
  /// \param[in] viewMatrix The view matrix that should be used by itself as
  ///   the model-view matrix (there is not yet any model part).
  /// \param[in] projectionMatrix The projection matrix that should be used.
  /// \pre This Mesh has been prepared.
  /// \post While the ShaderProgram was enabled, the viewMatrix has been set as
  ///   the "uModelView" uniform matrix, the projectionMatrix has been set as
  ///   the "uProjection" uniform matrix, and the geometry has been drawn.
  void
  draw (ShaderProgram* shaderProgram, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix);
  
private:

  /// A pointer to the object through which this Mesh will make OpenGL calls.
  OpenGLContext* m_context;

  // TODO: Add the other data members you think you will need here.
  /// The OpenGL ID for the Vertex Array Object.
  unsigned int m_vao;
  
  /// The OpenGL ID for the Vertex Buffer Object.
  unsigned int m_vbo;
  
  /// Temporarily stores geometry data before it is sent to the GPU.
  std::vector<float> m_geometry;
  
  /// The number of vertices to draw.
  unsigned int m_vertexCount;
  
  /// Keeps track of whether prepareVao() has been called yet.
  bool m_isPrepared;

};

#endif//MESH_HPP
