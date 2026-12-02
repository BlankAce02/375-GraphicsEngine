/// \file ColorsMesh.hpp
/// \brief Declaration of ColorsMesh class and any associated global functions.
/// \author Chad Hogg
/// \version A08

#ifndef COLORS_MESH_HPP
#define COLORS_MESH_HPP

#include "Mesh.hpp"

/// \brief A Mesh in which the only attributes are position and color.
class ColorsMesh : public Mesh
{
public:

  /// \brief Constructs an empty ColorsMesh with no triangles.
  /// \param[in] context A pointer to an object through which the Mesh will be
  ///   able to make OpenGL calls.
  /// \param[in] shader A pointer to the shader program that should be used to
  ///   draw the mesh.
  /// \post A unique VAO, VBO, and IBO have been generated for this Mesh and
  ///   stored for later use.
  ColorsMesh (OpenGLContext* context, ShaderProgram* shader);

  /// \brief Destructs this ColorsMesh.
  /// \post The VAO, VBO, and IBO of this Mesh have been deleted.
  virtual ~ColorsMesh ();

  /// \brief Copy constructor removed because you shouldn't be copying Meshes.
  ColorsMesh (const ColorsMesh&) = delete;

  /// \brief Assignment operator removed because you shouldn't be assigning
  ///   Meshes.
  ColorsMesh&
  operator= (const ColorsMesh&) = delete;

  /// \brief Gets the number of floats used to represent each vertex.
  /// \return The number of floats used for each vertex.
  virtual unsigned int
  getFloatsPerVertex () const;

protected:
  
  /// \brief Enables VAO attributes.
  /// \pre This Mesh's VAO has been bound.
  /// \post Any attributes (positions, colors, normals, texture coordinates)
  ///   have been enabled and configured.
  /// This should only be called from the middle of prepareVao().
  virtual void
  enableAttributes();

};

#endif//COLORS_MESH_HPP
