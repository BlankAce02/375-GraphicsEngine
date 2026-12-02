/// \file Material.cpp
/// \brief Definitions of Material class member functions.
/// \author Calvin Becker
/// \version A09

#include "Material.hpp"

Material::Material ()
  : m_ambientReflection (0.2f, 0.2f, 0.2f),
    m_diffuseReflection (0.8f, 0.8f, 0.8f),
    m_specularReflection (0.2f, 0.2f, 0.2f),
    m_specularPower (10.0f),
    m_emissiveIntensity (0.0f, 0.0f, 0.0f)
{
}

Material::Material (const Vector3& ambientReflection,
		    const Vector3& diffuseReflection,
		    const Vector3& specularReflection,
		    float specularPower,
		    const Vector3& emissiveIntensity)
  : m_ambientReflection (ambientReflection),
    m_diffuseReflection (diffuseReflection),
    m_specularReflection (specularReflection),
    m_specularPower (specularPower),
    m_emissiveIntensity (emissiveIntensity)
{
}

void
Material::setUniforms (ShaderProgram* shader) const
{
  shader->setUniformVector3 ("uAmbientReflection", m_ambientReflection);
  shader->setUniformVector3 ("uDiffuseReflection", m_diffuseReflection);
  shader->setUniformVector3 ("uSpecularReflection", m_specularReflection);
  shader->setUniformFloat ("uSpecularPower", m_specularPower);
  shader->setUniformVector3 ("uEmissiveIntensity", m_emissiveIntensity);
}
