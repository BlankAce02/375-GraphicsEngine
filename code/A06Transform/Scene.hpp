/// \file Scene.hpp
/// \brief Declaration of Scene class and any associated global functions.
/// \author Chad Hogg & Calvin Becker
/// \version A06

#ifndef SCENE_HPP
#define SCENE_HPP

#include <memory>
#include <string>
#include <map>

#include "Mesh.hpp"
#include "ShaderProgram.hpp"
#include "Transform.hpp"

/// \brief A collection of all the objects that exist in the world.
class Scene
{
public:
  
  /// \brief Constructs an empty Scene.
  Scene ();

  /// \brief Destructs a Scene, freeing the memory used by any Meshes in it.
  /// \post Any Meshes that were part of the Scene have been freed.
  virtual
  ~Scene ();

  /// \brief Copy constructor removed because you shouldn't be copying Scenes.
  Scene (const Scene&) = delete;

  /// \brief Assignment operator removed because you shouldn't be assigning
  ///   Scenes.
  void
  operator= (const Scene&) = delete;

  /// \brief Adds a new Mesh to this Scene.
  /// \param[in] meshName The name of the Mesh.  Unique names should be used so
  ///   that you can access it in the future.
  /// \param[in] mesh The Mesh that should be added.  Ownership of the Mesh is
  ///   transferred to the Scene, which becomes responsible for de-allocating
  ///   it -- pass it with std::move, e.g.
  ///   `scene.add ("name", std::move (myMesh));`.
  /// \pre The Scene does not contain any Mesh associated with meshName.
  /// \post The Scene contains the mesh, associated with the meshName.
  /// \post If there was no active mesh, the new mesh becomes active.
  void
  add (const std::string& meshName, std::unique_ptr<Mesh> mesh);

  /// \brief Removes a Mesh from this Scene.
  /// \param[in] meshName The name of the Mesh that should be removed.
  /// \pre This Scene contains a Mesh associated with meshName.
  /// \post This Scene no longer associates meshName with anything.
  /// \post The Mesh that had been associated with meshName has been freed.
  /// \post If the removed mesh was the active one, the mesh that
  ///   activateNextMesh would have chosen becomes active instead.  If it
  ///   was the only mesh, there is no active mesh.
  void
  remove (const std::string& meshName);

  /// \brief Removes all Meshes from this Scene.
  /// \post This Scene is empty.
  /// \post All Meshes that had been part of this Scene have been freed.
  /// \post There is no active mesh.
  void
  clear ();

  /// \brief Draws all of the elements in this Scene.
  /// \param[in] shaderProgram The ShaderProgram that should be used for
  ///   drawing.
  /// \param[in] viewMatrix The view matrix that should be used when drawing
  ///   the Scene.
  /// \param[in] projectionMatrix The projection matrix that should be used
  ///   when drawing the Scene.
  void
  draw (ShaderProgram* shaderProgram, const Transform& viewMatrix, const glm::mat4& projectionMatrix);

  /// \brief Tests whether or not this Scene contains a Mesh associated with a
  ///   name.
  /// \param[in] meshName The name of the requested Mesh.
  /// \return Whether or not this Scene contains a Mesh associated with
  ///   meshName.
  bool
  hasMesh (const std::string& meshName);

  /// \brief Gets the Mesh associated with a name.
  /// \param[in] meshName The name of the requested Mesh.
  /// \return A pointer to the Mesh associated with meshName.  This pointer
  ///   should not be permanently stored, as the Mesh it points to will be
  ///   deallocated with this Scene.
  /// \pre This Scene has a Mesh assocated with meshName.
  Mesh*
  getMesh (const std::string& meshName);

  /// \brief Sets the active mesh to the mesh named "meshName".
  /// The active mesh is the one affected by transforms.
  /// \param[in] meshName The name of the mesh that should be active.
  /// \pre The scene contains a mesh with that name.
  /// \post The mesh with that name becomes the active mesh.
  void
  setActiveMesh (const std::string& meshName);

  /// \brief Gets the active mesh.
  /// \return The active mesh, or nullptr if there is none (because the scene
  ///   has no meshes).
  Mesh*
  getActiveMesh ();

  /// \brief Switches active meshes in the forward direction.
  /// \pre The scene has at least one mesh.
  /// \post The next mesh becomes active.  If the last mesh was active, the
  ///   first mesh becomes active.
  void
  activateNextMesh ();

  /// \brief Switches active meshes in the backward direction.
  /// \pre The scene has at least one mesh.
  /// \post The previous mesh becomes active.  If the first mesh was active,
  ///   the last mesh becomes active.
  void
  activatePreviousMesh ();

private:

  // TODO: Add the data member(s) you think you will need here.  A Mesh
  //   should be owned through a std::unique_ptr<Mesh>, since this Scene is
  //   responsible for freeing it.
  std::map<std::string, std::unique_ptr<Mesh>> m_meshes;

  /// Points to the active mesh's entry in m_meshes, or is m_meshes.end () when
  ///   there is no active mesh.  A map iterator can move both forward and
  ///   backward, and it stays valid when other entries are added or removed.
  std::map<std::string, std::unique_ptr<Mesh>>::iterator m_activeMesh;

};

#endif//SCENE_HPP
