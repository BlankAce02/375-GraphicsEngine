/// \file Mesh.cpp
/// \brief Implementation of the Mesh class.
/// \author Calvin Becker
/// \version A02

#include "Mesh.hpp"
#include <GL/glew.h> // Needed for GL_ARRAY_BUFFER, GL_STATIC_DRAW, etc.

Mesh::Mesh (OpenGLContext* context)
  : m_context (context), m_vao (0), m_vbo (0), m_vertexCount (0), m_isPrepared (false)
{
  // Generate the VAO and VBO through the proxy context
  m_context->genVertexArrays (1, &m_vao);
  m_context->genBuffers (1, &m_vbo);
}

Mesh::~Mesh ()
{
  // Clean up GPU memory when the Mesh is destroyed
  m_context->deleteVertexArrays (1, &m_vao);
  m_context->deleteBuffers (1, &m_vbo);
}

void
Mesh::addGeometry (const std::vector<float>& geometry)
{
  // Precondition: This Mesh has not yet been prepared.
  if (m_isPrepared)
  {
    return;
  }

  // Append the new geometry to our internal store
  m_geometry.insert (m_geometry.end (), geometry.begin (), geometry.end ());
}

void
Mesh::prepareVao ()
{
  // Precondition: This Mesh has not yet been prepared.
  if (m_isPrepared)
  {
    return;
  }

  // Bind the VAO and VBO
  m_context->bindVertexArray (m_vao);
  m_context->bindBuffer (GL_ARRAY_BUFFER, m_vbo);

  // Send the geometry data to the VBO on the GPU
  m_context->bufferData (GL_ARRAY_BUFFER, 
                         m_geometry.size () * sizeof(float), 
                         m_geometry.data (), 
                         GL_STATIC_DRAW);

  // Set up the interleaved position attributes (X, Y, Z)
  const GLint POSITION_ATTRIB_INDEX = 0;
  m_context->enableVertexAttribArray (POSITION_ATTRIB_INDEX);
  m_context->vertexAttribPointer (POSITION_ATTRIB_INDEX, 3, GL_FLOAT, GL_FALSE, 
                                  6 * sizeof(float), 
                                  reinterpret_cast<void*> (0));

  // Set up the interleaved color attributes (R, G, B)
  const GLint COLOR_ATTRIB_INDEX = 1;
  m_context->enableVertexAttribArray (COLOR_ATTRIB_INDEX);
  m_context->vertexAttribPointer (COLOR_ATTRIB_INDEX, 3, GL_FLOAT, GL_FALSE, 
                                  6 * sizeof(float), 
                                  reinterpret_cast<void*> (3 * sizeof(float)));

  // Calculate the total number of vertices (total floats / 6 floats per vertex)
  m_vertexCount = m_geometry.size () / 6;

  // Clear the CPU-side data since it is now safely on the GPU
  m_geometry.clear ();
  
  m_isPrepared = true;

  // Unbind the VAO to prevent accidental modification later
  m_context->bindVertexArray (0);
}

void
Mesh::draw (ShaderProgram* shaderProgram, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix)
{
  // Precondition: This Mesh has been prepared.
  if (!m_isPrepared)
  {
    return;
  }

  // Enable the shader program and set the view matrix uniform
  shaderProgram->enable ();
  shaderProgram->setUniformMatrix ("uModelView", viewMatrix);
  shaderProgram->setUniformMatrix ("uProjection", projectionMatrix);

  // Bind this mesh's VAO and draw its triangles
  m_context->bindVertexArray (m_vao);
  m_context->drawArrays (GL_TRIANGLES, 0, m_vertexCount);
  
  // Clean up state
  m_context->bindVertexArray (0);
  shaderProgram->disable ();
}