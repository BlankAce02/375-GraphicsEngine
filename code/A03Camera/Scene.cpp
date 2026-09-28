/// \file Scene.cpp
/// \brief Implementation of the Scene class.
/// \author Calvin Becker
/// \version A02

#include <utility>

#include "Scene.hpp"

Scene::Scene ()
  : m_meshes ()
{
  // Nothing else to do -- the map starts out empty.
}

Scene::~Scene ()
{
  // Each Mesh is owned by a std::unique_ptr, so erasing the map frees them
  //   all.  This happens automatically, but we are explicit about it.
  clear ();
}

void
Scene::add (const std::string& meshName, std::unique_ptr<Mesh> mesh)
{
  // Precondition: this Scene does not already contain a Mesh with this name.
  // Ownership of the Mesh is transferred from the caller into the map.
  m_meshes[meshName] = std::move (mesh);
}

void
Scene::remove (const std::string& meshName)
{
  // Erasing the entry destructs its std::unique_ptr, which frees the Mesh.
  m_meshes.erase (meshName);
}

void
Scene::clear ()
{
  // Destructing every std::unique_ptr frees every Mesh.
  m_meshes.clear ();
}

void
Scene::draw (ShaderProgram* shaderProgram, const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix)
{
  for (const auto& pair : m_meshes)
  {
    pair.second->draw (shaderProgram, viewMatrix, projectionMatrix);
  }
}

bool
Scene::hasMesh (const std::string& meshName)
{
  return m_meshes.find (meshName) != m_meshes.end ();
}

Mesh*
Scene::getMesh (const std::string& meshName)
{
  auto iter = m_meshes.find (meshName);
  if (iter == m_meshes.end ())
  {
    // Violating the precondition, but returning nullptr is friendlier than
    //   undefined behavior.
    return nullptr;
  }
  // Hand back a non-owning pointer; this Scene still owns the Mesh.
  return iter->second.get ();
}