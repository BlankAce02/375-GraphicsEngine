// This file contains parts that should be added to your Scene class.
// Don't actually put this file into your project -- just copy from it.
// You will also need to #include "LightSource.hpp" and "Vector3.hpp" in
//   Scene.hpp.


// This one should be public, and go at the very top of the class:


  /// \brief The most light sources a Scene can hold.  This must match the
  ///   size of the uLights array in our lighting shaders.
  static const unsigned int MAX_LIGHTS = 8;


// These should be public:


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


// These should be private:


  /// \brief The light sources that this Scene owns.
  std::vector<std::unique_ptr<LightSource>> m_lights;

  /// \brief The RGB intensity of the ambient light.  Initially
  ///   (0.2, 0.2, 0.2).
  Vector3 m_ambientIntensity;

  /// \brief The ShaderProgram that lighting information should be sent to,
  ///   or nullptr if none has been chosen yet.
  ShaderProgram* m_lightingShader;
