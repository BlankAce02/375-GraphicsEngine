/// \file Mesh.hpp
/// \brief Declaration of Mesh class and any associated global functions.
/// \author Chad Hogg & Calvin Becker
/// \version A09

#ifndef MESH_HPP
#define MESH_HPP

#include <vector>

#include "Matrix4.hpp"

#include "OpenGLContext.hpp"
#include "ShaderProgram.hpp"
#include "Transform.hpp"
#include "Vector3.hpp"

/// \brief An object that exists in the world, which consists of one or more
///   3-D triangles.
class Mesh
{
public:

  /// \brief Constructs an empty Mesh with no triangles.
  /// \param context A pointer to an object through which the Mesh will be able
  ///   to make OpenGL calls.
  /// \param shader A pointer to the shader program that should be used to
  ///   draw this Mesh.
  /// \post A unique VAO, VBO, and IBO have been generated for this Mesh and
  ///   stored for later use.
  Mesh (OpenGLContext* context, ShaderProgram* shader);

  /// \brief Destructs this Mesh.
  /// \post The VAO, VBO, and IBO associated with this Mesh have been deleted.
  virtual
  ~Mesh ();

  /// \brief Copy constructor removed because you shouldn't be copying Meshes.
  Mesh (const Mesh&) = delete;

  /// \brief Assignment operator removed because you shouldn't be assigning
  ///   Meshes.
  Mesh&
  operator= (const Mesh&) = delete;

  /// \brief Adds [additional] vertices to this Mesh.
  /// \param[in] geometry A collection of vertex data for 1 or more vertices.
  ///   Each vertex must contain getFloatsPerVertex () interleaved floats, and
  ///   the vector must contain only complete vertices.  Which vertices form
  ///   each triangle is determined by the indices (see addIndices).
  /// \pre This Mesh has not yet been prepared.
  /// \pre geometry contains a whole number of vertices.  If not, nothing is
  ///   added.
  /// \post The geometry has been appended to this Mesh's internal geometry
  ///   store for future use.
  void
  addGeometry (const std::vector<float>& geometry);

  /// \brief Adds additional triangles to this Mesh.
  /// \param[in] indices A collection of indices into the vertex buffer for 1
  ///   or more triangles.  There must be 3 indices per triangle.
  /// \pre This Mesh has not yet been prepared.
  /// \post The indices have been appended to this Mesh's internal index store
  ///   for future use.
  void
  addIndices (const std::vector<unsigned int>& indices);

  /// \brief Gets the number of floats used to represent each vertex.
  /// \return The number of floats used for each vertex.
  virtual unsigned int
  getFloatsPerVertex () const;

  /// \brief Copies this Mesh's geometry into this Mesh's VBO, its indices
  ///   into its IBO, and sets up its VAO.
  /// \pre This Mesh has not yet been prepared.
  /// \post The vertex attributes have been enabled by enableAttributes.
  /// \post This Mesh's geometry has been copied to its VBO and its indices
  ///   have been copied to its IBO.
  void
  prepareVao ();

  /// \brief Draws this Mesh in OpenGL, using its own ShaderProgram.
  /// \param[in] viewMatrix The view matrix, which is combined with this
  ///   Mesh's world matrix to form the model-view matrix.
  /// \param[in] projectionMatrix The projection matrix that should be used.
  /// \pre This Mesh has been prepared.
  /// \post While the ShaderProgram was enabled, viewMatrix * world has been
  ///   set as the "uModelView" uniform matrix, the projectionMatrix has been
  ///   set as the "uProjection" uniform matrix, and the indexed geometry has
  ///   been drawn.
  void
  draw (const Transform& viewMatrix, const Matrix4& projectionMatrix);

  /// \brief Gets the mesh's world matrix.
  /// \return The world matrix.
  Transform
  getWorld () const;

  /// \brief Replaces the mesh's world matrix.
  /// \param[in] world The new world matrix.
  /// \post This mesh's world matrix is a copy of world.
  /// Used by hierarchical models, where a part's world matrix is computed
  ///   from its parent's every frame rather than moved incrementally.
  void
  setWorld (const Transform& world);

  /// \brief Moves the mesh right (locally).
  /// \param[in] distance The distance to move the mesh.
  /// \post The mesh has been moved.
  void
  moveRight (float distance);

  /// \brief Moves the mesh up (locally).
  /// \param[in] distance The distance to move the mesh.
  /// \post The mesh has been moved.
  void
  moveUp (float distance);

  /// \brief Moves the mesh back (locally).
  /// \param[in] distance The distance to move the mesh.
  /// \post The mesh has been moved.
  void
  moveBack (float distance);

  /// \brief Moves the mesh in some world direction.
  /// \param[in] distance How far to move the mesh.
  /// \param[in] worldDirection The (world) direction to move the mesh in.
  /// \post The mesh has been moved.
  void
  moveWorld (float distance, const Vector3& worldDirection);

  /// \brief Rotates the mesh around its own local right axis.
  /// \param[in] angleDegrees How much to rotate.
  /// \post The mesh has been rotated.
  void
  pitch (float angleDegrees);

  /// \brief Rotates the mesh around its own local up axis.
  /// \param[in] angleDegrees How much to rotate.
  /// \post The mesh has been rotated.
  void
  yaw (float angleDegrees);

  /// \brief Rotates the mesh around its own local back axis.
  /// \param[in] angleDegrees How much to rotate.
  /// \post The mesh has been rotated.
  void
  roll (float angleDegrees);

  /// \brief Rotates the mesh around some local direction.
  /// \param[in] angleDegrees How much to rotate.
  /// \param[in] axis The (local) direction to rotate around.
  /// \post The mesh has been rotated.
  void
  rotateLocal (float angleDegrees, const Vector3& axis);

  /// \brief Rotates the mesh around some world direction, through the world
  ///   origin.  (A mesh that is not at the origin will orbit it.)
  /// \param[in] angleDegrees How much to rotate.
  /// \param[in] axis The (world) direction to rotate around.
  /// \post The mesh has been rotated, and its position has moved around the
  ///   world origin.
  void
  rotateWorld (float angleDegrees, const Vector3& axis);

  /// \brief Aligns the mesh with the world Y axis.
  /// \post The mesh's local up axis is (0, 1, 0).
  /// \post The mesh's local right and back axes are perpendicular to each other
  ///   and to its local up axis.
  void
  alignWithWorldY ();

  /// \brief Scales the mesh (locally).
  /// \param[in] scale The amount to scale.
  /// \post The mesh has been scaled.
  void
  scaleLocal (float scale);

  /// \brief Scales the mesh (locally).
  /// \param[in] scaleX the amount to scale in the local right direction.
  /// \param[in] scaleY The amount to scale in the local up direction.
  /// \param[in] scaleZ The amount to scale in the local back direction.
  /// \post The mesh has been scaled.
  void
  scaleLocal (float scaleX, float scaleY, float scaleZ);
  
protected:

  /// \brief Enables VAO attributes.
  /// \pre This Mesh's VAO has been bound.
  /// \post Any attributes (positions, colors, normals, texture coordinates)
  ///   have been enabled and configured.
  /// This should only be called from the middle of prepareVao().
  virtual void
  enableAttributes();

  /// \brief Sets any uniforms that are specific to this kind of Mesh.
  /// \param[in] shader The ShaderProgram that this Mesh is drawn with.
  /// \pre shader is enabled.
  /// \post A plain Mesh has no uniforms of its own, so nothing has happened.
  ///   Subclasses may override this to set their own uniforms.
  /// This should only be called from the middle of draw().
  virtual void
  setUniforms (ShaderProgram* shader);

  /// A pointer to the object through which this Mesh will make OpenGL calls.
  OpenGLContext* m_context;

private:

  /// The ShaderProgram used to draw this Mesh.
  ShaderProgram* m_shaderProgram;

  /// The OpenGL ID for the Vertex Array Object.
  unsigned int m_vao;
  
  /// The OpenGL ID for the Vertex Buffer Object.
  unsigned int m_vbo;
  
  /// The OpenGL ID for the Index Buffer Object.
  unsigned int m_ibo;

  /// Temporarily stores geometry data before it is sent to the GPU.
  std::vector<float> m_geometry;

  /// Temporarily stores index data before it is sent to the GPU.
  std::vector<unsigned int> m_indices;

  /// The number of indices to draw.
  unsigned int m_indexCount;
  
  /// Keeps track of whether prepareVao() has been called yet.
  bool m_isPrepared;

  /// Transforms from this Mesh's local coordinates to world coordinates.
  Transform m_world;

};

#endif//MESH_HPP
