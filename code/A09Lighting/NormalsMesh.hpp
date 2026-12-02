/// \file NormalsMesh.hpp
/// \brief Declaration of NormalsMesh class and any associated global functions.
/// \author Chad Hogg & Calvin Becker
/// \version A09

#ifndef NORMALS_MESH_HPP
#define NORMALS_MESH_HPP

#include <string>

#include "Material.hpp"
#include "Mesh.hpp"

/// \brief A Mesh in which the only attributes are position and normal.
class NormalsMesh : public Mesh
{
public:

  /// \brief Constructs an empty NormalsMesh with no triangles.
  /// \param[in] context A pointer to an object through which the Mesh will be
  ///   able to make OpenGL calls.
  /// \param[in] shader A pointer to the shader program that should be used to
  ///   draw the mesh.
  /// \post A unique VAO, VBO, and IBO have been generated for this Mesh and
  ///   stored for later use.
  NormalsMesh (OpenGLContext* context, ShaderProgram* shader);

  /// \brief Constructs a NormalsMesh with triangles pulled from a file.
  /// \param[in] context A pointer to an object through which the Mesh will be
  ///   able to make OpenGL calls.
  /// \param[in] shader A pointer to the shader program that should be used for
  ///   drawing this mesh.
  /// \param[in] fileName The name of the file this mesh's geometry should be
  ///   read from.
  /// \param[in] meshNum The 0-based index of which mesh from that file should
  ///   be used.
  /// \post A unique VAO, VBO, and IBO have been generated for this Mesh and
  ///   stored for later use.
  /// \post If that file exists and contains a mesh of that number, the indexes
  ///   and geometry from it have been pre-populated into this Mesh.  Otherwise
  ///   this Mesh is empty and an error message has been printed.
  NormalsMesh (OpenGLContext* context, ShaderProgram* shader, std::string fileName, unsigned int meshNum);

  /// \brief Destructs this NormalsMesh.
  /// \post The VAO, VBO, and IBO of this Mesh have been deleted.
  virtual ~NormalsMesh ();

  /// \brief Copy constructor removed because you shouldn't be copying Meshes.
  NormalsMesh (const NormalsMesh&) = delete;

  /// \brief Assignment operator removed because you shouldn't be assigning
  ///   Meshes.
  NormalsMesh&
  operator= (const NormalsMesh&) = delete;

  /// \brief Gets the number of floats used to represent each vertex.
  /// \return The number of floats used for each vertex.
  virtual unsigned int
  getFloatsPerVertex () const;

  /// \brief Changes the Material this NormalsMesh is drawn with.
  /// \param[in] material The new Material.
  /// \post This NormalsMesh's Material is a copy of material.
  void
  setMaterial (const Material& material);

protected:

  /// \brief Enables VAO attributes.
  /// \pre This Mesh's VAO has been bound.
  /// \post Any attributes (positions, colors, normals, texture coordinates)
  ///   have been enabled and configured.
  /// This should only be called from the middle of prepareVao().
  virtual void
  enableAttributes();

  /// \brief Sets the uniforms that describe this NormalsMesh's Material.
  /// \param[in] shader The ShaderProgram that this Mesh is drawn with.
  /// \pre shader is enabled.
  /// \post The Material's uniforms have been set.
  /// This should only be called from the middle of draw().
  virtual void
  setUniforms (ShaderProgram* shader);

private:

  /// \brief How this NormalsMesh reflects (and emits) light.
  ///   Until setMaterial is called, this is a default Material.
  Material m_material;

};

#endif//NORMALS_MESH_HPP
