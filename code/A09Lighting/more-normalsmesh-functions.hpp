// This file contains parts that should be added to your NormalsMesh class.
// Don't actually put this file into your project -- just copy from it.
// You will also need to #include "Material.hpp" in NormalsMesh.hpp.


// This one should be public:


  /// \brief Changes the Material this NormalsMesh is drawn with.
  /// \param[in] material The new Material.
  /// \post This NormalsMesh's Material is a copy of material.
  void
  setMaterial (const Material& material);


// This one should be protected:


  /// \brief Sets the uniforms that describe this NormalsMesh's Material.
  /// \param[in] shader The ShaderProgram that this Mesh is drawn with.
  /// \pre shader is enabled.
  /// \post The Material's uniforms have been set.
  /// This should only be called from the middle of draw().
  virtual void
  setUniforms (ShaderProgram* shader);


// This one should be private:


  /// \brief How this NormalsMesh reflects (and emits) light.
  ///   Until setMaterial is called, this is a default Material.
  Material m_material;
