/// \file Texture.cpp
/// \brief Definitions of Texture class member and associated global
///   functions.
/// \author Chad Hogg
/// \version A10

#include <iostream>

#include "Texture.hpp"

// stb_image is a library contained in a single header file.  Exactly one
//   source file must define this before including it, which makes it
//   contain the library's implementation as well as its declarations.
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

Texture::Texture (OpenGLContext* context, const std::string& fileName)
  : m_context (context), m_id (0), m_fileName (fileName), m_loaded (false),
    m_width (1), m_height (1)
{
  m_context->genTextures (1, &m_id);
  m_context->bindTexture (GL_TEXTURE_2D, m_id);

  // Image files store their top row first, but OpenGL expects the bottom row
  //   first.
  stbi_set_flip_vertically_on_load (true);
  // stb_image can read images with 1 to 4 channels.  Asking for 4 (red,
  //   green, blue, and alpha) for every image means that we only need to
  //   describe one format to OpenGL.  It also guarantees that each row is a
  //   multiple of 4 bytes long, which is what OpenGL expects by default.
  int width, height, channelsInFile;
  unsigned char* texels = stbi_load (fileName.c_str (), &width, &height,
				     &channelsInFile, 4);
  if (texels != nullptr)
  {
    m_loaded = true;
    m_width = width;
    m_height = height;
    m_context->texImage2D (GL_TEXTURE_2D, 0, GL_RGBA, m_width, m_height, 0,
			   GL_RGBA, GL_UNSIGNED_BYTE, texels);
    // OpenGL has its own copy now.
    stbi_image_free (texels);
  }
  else
  {
    std::cerr << "Failed to load texture " << fileName << ": "
	      << stbi_failure_reason () << std::endl;
    const GLubyte MAGENTA[] = { 255, 0, 255, 255 };
    m_context->texImage2D (GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0,
			   GL_RGBA, GL_UNSIGNED_BYTE, MAGENTA);
  }

  m_context->generateMipmap (GL_TEXTURE_2D);
  m_context->texParameteri (GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  m_context->texParameteri (GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  m_context->texParameteri (GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
			    GL_LINEAR_MIPMAP_LINEAR);
  m_context->texParameteri (GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  m_context->bindTexture (GL_TEXTURE_2D, 0);
}

Texture::~Texture ()
{
  m_context->deleteTextures (1, &m_id);
}

GLuint
Texture::getId () const
{
  return m_id;
}

std::string
Texture::getFileName () const
{
  return m_fileName;
}

bool
Texture::wasLoaded () const
{
  return m_loaded;
}

unsigned int
Texture::getWidth () const
{
  return m_width;
}

unsigned int
Texture::getHeight () const
{
  return m_height;
}
