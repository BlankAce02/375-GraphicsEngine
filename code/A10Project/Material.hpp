/// \file Material.hpp
/// \brief Declaration of Material class and any associated global functions.
/// \author Chad Hogg
/// \version A09

#ifndef MATERIAL_HPP
#define MATERIAL_HPP

#include "ShaderProgram.hpp"
#include "Vector3.hpp"
#include <assimp/material.h>

/// \brief A description of how a surface reflects (and emits) light.
///
/// Its uniforms are described in Lecture 17:
///
///   Symbol   Meaning               Uniform
///   k_a      ambient reflectance   uAmbientReflection (vec3)
///   k_d      diffuse reflectance   uDiffuseReflection (vec3)
///   k_s      specular reflectance  uSpecularReflection (vec3)
///   n_shiny  shininess             uSpecularPower (float)
///   O_e      emitted intensity     uEmissiveIntensity (vec3)
class Material
{
public:

  /// \brief Constructs a default Material, which is a dull, light gray.
  /// \post The ambient reflection is (0.2, 0.2, 0.2), the diffuse reflection
  ///   is (0.8, 0.8, 0.8), the specular reflection is (0.2, 0.2, 0.2), the
  ///   specular power is 10, and the emissive intensity is (0, 0, 0).
  Material ();

  /// \brief Constructs a Material from its components.
  /// \param[in] ambientReflection The fraction of each color of ambient light
  ///   reflected by the surface (each from 0 to 1).
  /// \param[in] diffuseReflection The fraction of each color of light
  ///   reflected diffusely by the surface (each from 0 to 1).
  /// \param[in] specularReflection The fraction of each color of light
  ///   reflected specularly by the surface (each from 0 to 1).
  /// \param[in] specularPower The shininess exponent of the surface.  Larger
  ///   numbers produce smaller, sharper highlights.
  /// \param[in] emissiveIntensity The RGB intensity of the light emitted by
  ///   the surface itself (each from 0 to 1).
  /// \post The parameters have been stored.
  Material (const Vector3& ambientReflection,
	    const Vector3& diffuseReflection,
	    const Vector3& specularReflection,
	    float specularPower,
	    const Vector3& emissiveIntensity);

  /// \brief Constructs a Material from one loaded by the Asset Importer
  ///   library.
  /// \param[in] material A pointer to the material from a model file.
  /// \post Each property that material contains has been copied:
  ///   AI_MATKEY_COLOR_AMBIENT into the ambient reflection,
  ///   AI_MATKEY_COLOR_DIFFUSE into the diffuse reflection,
  ///   AI_MATKEY_COLOR_SPECULAR into the specular reflection,
  ///   AI_MATKEY_SHININESS into the specular power, and
  ///   AI_MATKEY_COLOR_EMISSIVE into the emissive intensity.
  /// \post Each property that material does not contain has the same value
  ///   that the default constructor would give it.
  /// \post If material's shininess is less than 1, it is treated as missing.
  explicit
  Material (const aiMaterial* material);

  /// \brief Sets all of the uniforms that describe this Material.
  /// \param[in] shader The ShaderProgram whose uniforms should be set.
  /// \pre shader is enabled.
  /// \post The uAmbientReflection, uDiffuseReflection, uSpecularReflection,
  ///   uSpecularPower, and uEmissiveIntensity uniforms have been set.
  void
  setUniforms (ShaderProgram* shader) const;

private:

  /// \brief The fraction of each color of ambient light reflected.
  Vector3 m_ambientReflection;
  /// \brief The fraction of each color of light reflected diffusely.
  Vector3 m_diffuseReflection;
  /// \brief The fraction of each color of light reflected specularly.
  Vector3 m_specularReflection;
  /// \brief The shininess exponent.
  float m_specularPower;
  /// \brief The RGB intensity of light emitted by the surface itself.
  Vector3 m_emissiveIntensity;
};

#endif//MATERIAL_HPP
