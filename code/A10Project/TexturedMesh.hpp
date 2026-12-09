/// \file TexturedMesh.hpp
/// \brief Declaration of TexturedMesh class and any associated global
///   functions.
/// \author Chad Hogg
/// \version A10

#ifndef TEXTURED_MESH_HPP
#define TEXTURED_MESH_HPP

#include <memory>
#include <string>

#include "NormalsMesh.hpp"
#include "Texture.hpp"

/// \brief A Mesh in which each vertex has a position, a normal vector, and a
///   pair of texture coordinates, and which may have a Texture.
///
/// The data for each vertex is laid out as x, y, z, nx, ny, nz, s, t.  The
///   texture coordinates are vertex attribute 3.
///
/// A TexturedMesh without a Texture is drawn exactly like a NormalsMesh, so
///   it is safe to use this class for every model loaded from a file, whether
///   or not it is textured.
class TexturedMesh : public NormalsMesh
{
public:
  /// \brief Constructs an empty TexturedMesh with no triangles and no
  ///   Texture.
  /// \param[in] context A pointer to an object through which the Mesh will be
  ///   able to make OpenGL calls.
  /// \param[in] shader A pointer to the shader program that should be used for
  ///   drawing this mesh.
  /// \post A unique VAO, VBO, and IBO have been generated for this Mesh and
  ///   stored for later use.
  /// \post This TexturedMesh has a default Material and no Texture.
  TexturedMesh (OpenGLContext* context, ShaderProgram* shader);

  /// \brief Constructs a TexturedMesh with triangles, a Material, and
  ///   (possibly) a Texture pulled from a file.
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
  /// \post Each vertex's texture coordinates come from the mesh's texture
  ///   coordinate channel 0.  If the mesh has no texture coordinates, every
  ///   vertex's are (0, 0).
  /// \post This TexturedMesh's Material has been constructed from the mesh's
  ///   material in the file.
  /// \post If that material has a diffuse texture
  ///   (AI_MATKEY_TEXTURE (aiTextureType_DIFFUSE, 0)), this TexturedMesh has
  ///   a Texture loaded from it.  Its file name is relative to the directory
  ///   that contains fileName.  Otherwise, this TexturedMesh has no Texture.
  TexturedMesh (OpenGLContext* context, ShaderProgram* shader, std::string fileName, unsigned int meshNum);

  /// \brief Destructs this TexturedMesh.
  /// \post The VAO, VBO, and IBO of this Mesh have been deleted.
  /// \post If no other object shares this TexturedMesh's Texture, it has been
  ///   deleted.
  virtual
  ~TexturedMesh ();

  /// \brief Copy constructor removed because you shouldn't be copying
  ///   Meshes.
  TexturedMesh (const TexturedMesh&) = delete;

  /// \brief Assignment operator removed because you shouldn't be assigning
  ///   Meshes.
  TexturedMesh&
  operator= (const TexturedMesh&) = delete;

  /// \brief Gets the number of floats used to represent each vertex.
  /// \return The number of floats used for each vertex.
  virtual unsigned int
  getFloatsPerVertex () const;

  /// \brief Changes the Texture this TexturedMesh is drawn with.
  /// \param[in] texture The new Texture, which may be shared with other
  ///   meshes, or nullptr to draw without a Texture.
  /// \post This TexturedMesh uses texture.
  void
  setTexture (std::shared_ptr<Texture> texture);

  /// \brief Gets the Texture this TexturedMesh is drawn with.
  /// \return The Texture, or nullptr if this TexturedMesh doesn't have one.
  std::shared_ptr<Texture>
  getTexture () const;

protected:
  /// \brief Enables VAO attributes.
  /// \pre This Mesh's VAO has been bound.
  /// \post Any attributes (positions, colors, normals, texture coordinates)
  ///   have been enabled and configured.
  /// This should only be called from the middle of prepareVao().
  virtual void
  enableAttributes ();

  /// \brief Sets the uniforms that describe this TexturedMesh's Material and
  ///   Texture.
  /// \param[in] shader The ShaderProgram that this Mesh is drawn with.
  /// \pre shader is enabled.
  /// \post The Material's uniforms have been set.
  /// \post If this TexturedMesh has a Texture, texture unit 0 is active, the
  ///   Texture is bound to GL_TEXTURE_2D, the uTexture uniform is 0, and the
  ///   uHasTexture uniform is 1.  Otherwise, the uHasTexture uniform is 0.
  /// This should only be called from the middle of draw().
  virtual void
  setUniforms (ShaderProgram* shader);

private:
  /// \brief The image wrapped around this TexturedMesh, or nullptr if it
  ///   doesn't have one.
  std::shared_ptr<Texture> m_texture;
};

#endif//TEXTURED_MESH_HPP
