/// \file Texture.hpp
/// \brief Declaration of Texture class and any associated global functions.
/// \author Chad Hogg
/// \version A10

#ifndef TEXTURE_HPP
#define TEXTURE_HPP

#include <string>

#include "OpenGLContext.hpp"

/// \brief An image that has been loaded from a file and given to OpenGL, so
///   that it can be wrapped around a Mesh.
///
/// The image is copied into OpenGL's memory when the Texture is constructed,
///   so a Texture does not keep its own copy of the pixels.  It only
///   remembers the name that OpenGL uses for the image, which you need in
///   order to bind it.
///
/// Textures are loaded with the stb_image library (stb_image.h, from
///   https://github.com/nothings/stb), which supports the image formats most
///   often used with models: PNG, JPEG, BMP, TGA, GIF, PSD, HDR, PIC, and
///   PNM.  It does not support DDS or TIFF.  Images are flipped as they are
///   loaded, so that the bottom row comes first, as OpenGL and the texture
///   coordinates in model files expect.
class Texture
{
public:
  /// \brief Constructs a Texture by loading an image file.
  /// \param[in] context A pointer to an object through which the Texture will
  ///   be able to make OpenGL calls.
  /// \param[in] fileName The path to the image file, either absolute or
  ///   relative to the directory that the program is run from.
  /// \post A new OpenGL texture object has been generated, filled with the
  ///   image, and given mipmaps.  It repeats in both directions, and uses
  ///   trilinear filtering for minification and bilinear filtering for
  ///   magnification (see Lecture 19).
  /// \post If the image could not be loaded, an error message has been
  ///   printed and the texture is instead a single bright magenta pixel, so
  ///   that the problem is easy to see.
  /// \post No texture is bound to GL_TEXTURE_2D.
  Texture (OpenGLContext* context, const std::string& fileName);

  /// \brief Destructs a Texture.
  /// \post The OpenGL texture object has been deleted.
  ~Texture ();

  /// \brief Copy constructor removed because you shouldn't be copying
  ///   Textures.
  Texture (const Texture&) = delete;

  /// \brief Assignment operator removed because you shouldn't be assigning
  ///   Textures.
  Texture&
  operator= (const Texture&) = delete;

  /// \brief Gets the name that OpenGL uses for this texture.
  /// \return The name of the texture object, suitable for glBindTexture.
  GLuint
  getId () const;

  /// \brief Gets the path of the file this Texture was loaded from.
  /// \return The file name given to the constructor.
  std::string
  getFileName () const;

  /// \brief Gets whether or not the image file was successfully loaded.
  /// \return True if the image was loaded, or false if this Texture is the
  ///   magenta placeholder.
  bool
  wasLoaded () const;

  /// \brief Gets the width of the image.
  /// \return The width, in texels.
  unsigned int
  getWidth () const;

  /// \brief Gets the height of the image.
  /// \return The height, in texels.
  unsigned int
  getHeight () const;

private:
  /// \brief The object through which OpenGL calls are made.
  OpenGLContext* m_context;

  /// \brief The name that OpenGL uses for this texture.
  GLuint m_id;

  /// \brief The path of the file this Texture was loaded from.
  std::string m_fileName;

  /// \brief Whether or not the image file was successfully loaded.
  bool m_loaded;

  /// \brief The width of the image, in texels.
  unsigned int m_width;

  /// \brief The height of the image, in texels.
  unsigned int m_height;
};

#endif//TEXTURE_HPP
