/// \file Scene.cpp
/// \brief Implementation of the Scene class.
/// \author Calvin Becker
/// \version A08

#include <iterator>
#include <utility>

#include "Scene.hpp"

Scene::Scene ()
  : m_meshes (), m_activeMesh (m_meshes.end ())
{
  // Nothing else to do -- the map starts out empty, so nothing is active.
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
  auto result = m_meshes.insert_or_assign (meshName, std::move (mesh));
  // The first mesh added to an empty scene becomes the active one.
  if (m_activeMesh == m_meshes.end ())
  {
    m_activeMesh = result.first;
  }
}

void
Scene::remove (const std::string& meshName)
{
  auto iter = m_meshes.find (meshName);
  if (iter == m_meshes.end ())
  {
    // Violating the precondition; nothing to remove.
    return;
  }
  if (iter == m_activeMesh)
  {
    // Move on to whatever activateNextMesh would have picked, before erasing
    //   invalidates this iterator.  If that wraps back to the same mesh, it
    //   was the only one, so nothing will be active.
    activateNextMesh ();
    if (m_activeMesh == iter)
    {
      m_activeMesh = m_meshes.end ();
    }
  }
  // Erasing the entry destructs its std::unique_ptr, which frees the Mesh.
  m_meshes.erase (iter);
}

void
Scene::clear ()
{
  // Destructing every std::unique_ptr frees every Mesh.
  m_meshes.clear ();
  m_activeMesh = m_meshes.end ();
}

void
Scene::draw (const Transform& viewMatrix, const Matrix4& projectionMatrix)
{
  for (const auto& pair : m_meshes)
  {
    // Each Mesh knows which ShaderProgram it should be drawn with.
    pair.second->draw (viewMatrix, projectionMatrix);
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

void
Scene::setActiveMesh (const std::string& meshName)
{
  auto iter = m_meshes.find (meshName);
  // Precondition: the mesh exists.  If it doesn't, leave things as they were.
  if (iter != m_meshes.end ())
  {
    m_activeMesh = iter;
  }
}

Mesh*
Scene::getActiveMesh ()
{
  if (m_activeMesh == m_meshes.end ())
  {
    return nullptr;
  }
  return m_activeMesh->second.get ();
}

void
Scene::activateNextMesh ()
{
  // Precondition: at least one mesh.
  if (m_meshes.empty ())
  {
    return;
  }
  // From "nothing active" or the last mesh, wrap around to the first.
  if (m_activeMesh == m_meshes.end ())
  {
    m_activeMesh = m_meshes.begin ();
    return;
  }
  ++m_activeMesh;
  if (m_activeMesh == m_meshes.end ())
  {
    m_activeMesh = m_meshes.begin ();
  }
}

void
Scene::activatePreviousMesh ()
{
  // Precondition: at least one mesh.
  if (m_meshes.empty ())
  {
    return;
  }
  // From the first mesh (or "nothing active"), wrap around to the last.
  if (m_activeMesh == m_meshes.begin () || m_activeMesh == m_meshes.end ())
  {
    m_activeMesh = std::prev (m_meshes.end ());
    return;
  }
  --m_activeMesh;
}
