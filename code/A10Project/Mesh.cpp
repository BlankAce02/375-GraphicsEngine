/// \file Mesh.cpp
/// \brief Implementation of the Mesh class.
/// \author Calvin Becker
/// \version A09

#include "Mesh.hpp"
#include <GL/glew.h> // Needed for GL_ARRAY_BUFFER, GL_STATIC_DRAW, etc.

/// The number of floats used for a vertex's position (X, Y, Z).
const unsigned int FLOATS_PER_POSITION = 3;

Mesh::Mesh (OpenGLContext* context, ShaderProgram* shader)
  : m_context (context), m_shaderProgram (shader), m_vao (0), m_vbo (0),
    m_ibo (0), m_geometry (), m_indices (), m_indexCount (0),
    m_isPrepared (false), m_world ()
{
  // Generate the VAO, VBO, and IBO through the proxy context
  m_context->genVertexArrays (1, &m_vao);
  m_context->genBuffers (1, &m_vbo);
  m_context->genBuffers (1, &m_ibo);
}

Mesh::~Mesh ()
{
  // Clean up GPU memory when the Mesh is destroyed
  m_context->deleteVertexArrays (1, &m_vao);
  m_context->deleteBuffers (1, &m_vbo);
  m_context->deleteBuffers (1, &m_ibo);
}

void
Mesh::addGeometry (const std::vector<float>& geometry)
{
  // Precondition: This Mesh has not yet been prepared.
  if (m_isPrepared)
  {
    return;
  }

  // Only complete vertices are required now (not complete triangles), since
  //   the indices decide which vertices form each triangle.  Reject anything
  //   that would leave a partial vertex.
  if (geometry.size () % getFloatsPerVertex () != 0)
  {
    return;
  }

  // Append the new vertices to our internal store.
  m_geometry.insert (m_geometry.end (), geometry.begin (), geometry.end ());
}

void
Mesh::addIndices (const std::vector<unsigned int>& indices)
{
  // Precondition: This Mesh has not yet been prepared.
  if (m_isPrepared)
  {
    return;
  }

  // Append the new indices to our internal store
  m_indices.insert (m_indices.end (), indices.begin (), indices.end ());
}

unsigned int
Mesh::getFloatsPerVertex () const
{
  // A plain Mesh only knows about positions.
  return FLOATS_PER_POSITION;
}

void
Mesh::enableAttributes ()
{
  // Set up the position attribute (X, Y, Z), which starts each vertex.
  //   Subclasses add their other attributes after it.
  const GLint POSITION_ATTRIB_INDEX = 0;
  m_context->enableVertexAttribArray (POSITION_ATTRIB_INDEX);
  m_context->vertexAttribPointer (POSITION_ATTRIB_INDEX, FLOATS_PER_POSITION,
                                  GL_FLOAT, GL_FALSE,
                                  getFloatsPerVertex () * sizeof(float),
                                  reinterpret_cast<void*> (0));
}

void
Mesh::setUniforms (ShaderProgram* /* shader */)
{
  // A plain Mesh has no uniforms of its own.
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

  // Send the vertex data to the VBO on the GPU
  m_context->bufferData (GL_ARRAY_BUFFER, 
                         m_geometry.size () * sizeof(float), 
                         m_geometry.data (), 
                         GL_STATIC_DRAW);

  // Bind the IBO (this binding is remembered by the VAO) and send the indices
  m_context->bindBuffer (GL_ELEMENT_ARRAY_BUFFER, m_ibo);
  m_context->bufferData (GL_ELEMENT_ARRAY_BUFFER,
                         m_indices.size () * sizeof(unsigned int),
                         m_indices.data (),
                         GL_STATIC_DRAW);

  // Let this kind of Mesh describe the layout of its vertices
  enableAttributes ();

  // Every index is one corner of one triangle
  m_indexCount = m_indices.size ();

  // Clear the CPU-side data since it is now safely on the GPU
  m_geometry.clear ();
  m_indices.clear ();
  
  m_isPrepared = true;

  // Unbind the VAO to prevent accidental modification later
  m_context->bindVertexArray (0);
}

void
Mesh::draw (const Transform& viewMatrix, const Matrix4& projectionMatrix)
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

  // Enable this Mesh's own shader program and set the matrix uniforms
  m_shaderProgram->enable ();
  m_shaderProgram->setUniformMatrix ("uModelView", modelView.getTransform ());
  m_shaderProgram->setUniformMatrix ("uProjection", projectionMatrix);
  // Let this kind of Mesh set any uniforms of its own (e.g., a Material)
  setUniforms (m_shaderProgram);

  // Bind this mesh's VAO (which remembers its IBO) and draw its triangles
  m_context->bindVertexArray (m_vao);
  m_context->drawElements (GL_TRIANGLES, m_indexCount, GL_UNSIGNED_INT,
                           reinterpret_cast<void*> (0));
  
  // Clean up state
  m_context->bindVertexArray (0);
  m_shaderProgram->disable ();
}

Transform
Mesh::getWorld () const
{
  return m_world;
}

void
Mesh::setWorld (const Transform& world)
{
  m_world = world;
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
