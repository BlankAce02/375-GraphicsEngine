/// \file ColorsMesh.cpp
/// \brief Definitions of ColorsMesh class member and associated global functions.
/// \author Chad Hogg
/// \version A08

#include "ColorsMesh.hpp"

const unsigned int COLORS_PER_VERTEX = 3;

ColorsMesh::ColorsMesh (OpenGLContext* context, ShaderProgram* shader)
  : Mesh (context, shader)
{
}

ColorsMesh::~ColorsMesh ()
{
}

unsigned int
ColorsMesh::getFloatsPerVertex () const
{
  return Mesh::getFloatsPerVertex () + COLORS_PER_VERTEX;
}

void
ColorsMesh::enableAttributes ()
{
  Mesh::enableAttributes ();
  const GLint COLOR_ATTRIB_INDEX = 1;
  m_context->enableVertexAttribArray (COLOR_ATTRIB_INDEX);
  // Colors have 3 parts, each are floats, are interleaved with positions, and
  //  start at 4th position in array
  m_context->vertexAttribPointer (COLOR_ATTRIB_INDEX, COLORS_PER_VERTEX,
				  GL_FLOAT, GL_FALSE,
				  getFloatsPerVertex () * sizeof(float),
				  reinterpret_cast<void*> (Mesh::getFloatsPerVertex () * sizeof(float)));

}
