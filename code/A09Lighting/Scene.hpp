/// \file Scene.hpp
/// \brief Declaration of Scene class and any associated global functions.
/// \author Chad Hogg & Calvin Becker
/// \version A09

#ifndef SCENE_HPP
#define SCENE_HPP

#include <memory>
#include <string>
#include <map>
#include <vector>

#include "LightSource.hpp"
#include "Mesh.hpp"
#include "ShaderProgram.hpp"
#include "Transform.hpp"
#include "Vector3.hpp"

/// \brief A collection of all the objects that exist in the world.
class Scene
{
public:

  /// \brief The most light sources a Scene can hold.  This must match the
  ///   size of the uLights array in our lighting shaders.
  static const unsigned int MAX_LIGHTS = 8;
  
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

  /// \brief Draws all of the elements in this Scene, each with its own
  ///   ShaderProgram.
  /// \param[in] viewMatrix The view matrix that should be used when drawing
  ///   the Scene.
  /// \param[in] projectionMatrix The projection matrix that should be used
  ///   when drawing the Scene.
  void
  draw (const Transform& viewMatrix, const Matrix4& projectionMatrix);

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

  /// \brief Adds a light source to this Scene.
  /// \param[in] light The light source that should be added.  Ownership of
  ///   the light source is transferred to the Scene -- pass it with
  ///   std::move, e.g. `scene.addLight (std::move (myLight));`.
  /// \pre This Scene has fewer than MAX_LIGHTS light sources.
  /// \post The light source has been added after any existing ones.
  void
  addLight (std::unique_ptr<LightSource> light);

  /// \brief Gets the number of light sources in this Scene.
  /// \return The number of light sources.
  unsigned int
  getNumLights () const;

  /// \brief Gets one of the light sources in this Scene.
  /// \param[in] index Which light source (in the order they were added,
  ///   starting from 0).
  /// \return A pointer to that light source.  This pointer should not be
  ///   permanently stored, as the light source it points to will be
  ///   deallocated with this Scene.
  /// \pre index < getNumLights ().
  LightSource*
  getLight (unsigned int index);

  /// \brief Changes the intensity of the ambient light in this Scene.
  /// \param[in] intensity The RGB intensity of the ambient light, each from 0
  ///   to 1.
  /// \post The ambient intensity has been stored.
  void
  setAmbientIntensity (const Vector3& intensity);

  /// \brief Chooses the ShaderProgram that lighting information should be
  ///   sent to whenever the Scene is drawn.
  /// \param[in] shader The ShaderProgram that lit Meshes are drawn with.
  /// \post shader has been stored.
  void
  setLightingShader (ShaderProgram* shader);

private:

  // TODO: Add the data member(s) you think you will need here.  A Mesh
  //   should be owned through a std::unique_ptr<Mesh>, since this Scene is
  //   responsible for freeing it.
  std::map<std::string, std::unique_ptr<Mesh>> m_meshes;

  /// Points to the active mesh's entry in m_meshes, or is m_meshes.end () when
  ///   there is no active mesh.  A map iterator can move both forward and
  ///   backward, and it stays valid when other entries are added or removed.
  std::map<std::string, std::unique_ptr<Mesh>>::iterator m_activeMesh;

  /// \brief The light sources that this Scene owns.
  std::vector<std::unique_ptr<LightSource>> m_lights;

  /// \brief The RGB intensity of the ambient light.  Initially
  ///   (0.2, 0.2, 0.2).
  Vector3 m_ambientIntensity;

  /// \brief The ShaderProgram that lighting information should be sent to,
  ///   or nullptr if none has been chosen yet.
  ShaderProgram* m_lightingShader;

};

#endif//SCENE_HPP
