/// \file Mesh.cpp
/// \brief Implementation of the Mesh class.
/// \author Calvin Becker
/// \version A06

#include "Mesh.hpp"
#include <GL/glew.h> // Needed for GL_ARRAY_BUFFER, GL_STATIC_DRAW, etc.

Mesh::Mesh (OpenGLContext* context)
  : m_context (context), m_vao (0), m_vbo (0), m_vertexCount (0), m_isPrepared (false),
    m_world ()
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
Mesh::draw (ShaderProgram* shaderProgram, const Transform& viewMatrix, const glm::mat4& projectionMatrix)
{
  // Precondition: This Mesh has been prepared.
  if (!m_isPrepared)
  {
    return;
  }

  // The world matrix takes local coordinates to world coordinates, and then
  //   the view matrix takes world coordinates to eye coordinates.  Applied to
  //   a column vector, the rightmost matrix happens first: view * world.
  Transform modelView = viewMatrix * m_world;

  // Enable the shader program and set the matrix uniforms
  shaderProgram->enable ();
  shaderProgram->setUniformMatrix ("uModelView", modelView.getTransform ());
  shaderProgram->setUniformMatrix ("uProjection", projectionMatrix);

  // Bind this mesh's VAO and draw its triangles
  m_context->bindVertexArray (m_vao);
  m_context->drawArrays (GL_TRIANGLES, 0, m_vertexCount);
  
  // Clean up state
  m_context->bindVertexArray (0);
  shaderProgram->disable ();
}

Transform
Mesh::getWorld () const
{
  return m_world;
}

void
Mesh::moveRight (float distance)
{
  m_world.moveRight (distance);
}

void
Mesh::moveUp (float distance)
{
  m_world.moveUp (distance);
}

void
Mesh::moveBack (float distance)
{
  m_world.moveBack (distance);
}

void
Mesh::moveWorld (float distance, const Vector3& worldDirection)
{
  m_world.moveWorld (distance, worldDirection);
}

void
Mesh::pitch (float angleDegrees)
{
  m_world.pitch (angleDegrees);
}

void
Mesh::yaw (float angleDegrees)
{
  m_world.yaw (angleDegrees);
}

void
Mesh::roll (float angleDegrees)
{
  m_world.roll (angleDegrees);
}

void
Mesh::rotateLocal (float angleDegrees, const Vector3& axis)
{
  m_world.rotateLocal (angleDegrees, axis);
}

void
Mesh::rotateWorld (float angleDegrees, const Vector3& axis)
{
  m_world.rotateWorld (angleDegrees, axis);
}

void
Mesh::alignWithWorldY ()
{
  m_world.alignWithWorldY ();
}

void
Mesh::scaleLocal (float scale)
{
  m_world.scaleLocal (scale);
}

void
Mesh::scaleLocal (float scaleX, float scaleY, float scaleZ)
{
  m_world.scaleLocal (scaleX, scaleY, scaleZ);
}
