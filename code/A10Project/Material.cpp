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

Material::Material (const aiMaterial* material)
  : Material ()   // start from the defaults; overwrite only what the file has
{
  if (material == nullptr)
  {
    return;
  }

  aiColor3D color;
  if (material->Get (AI_MATKEY_COLOR_AMBIENT, color) == AI_SUCCESS)
  {
    m_ambientReflection = Vector3 (color.r, color.g, color.b);
  }
  if (material->Get (AI_MATKEY_COLOR_DIFFUSE, color) == AI_SUCCESS)
  {
    m_diffuseReflection = Vector3 (color.r, color.g, color.b);
  }
  if (material->Get (AI_MATKEY_COLOR_SPECULAR, color) == AI_SUCCESS)
  {
    m_specularReflection = Vector3 (color.r, color.g, color.b);
  }
  if (material->Get (AI_MATKEY_COLOR_EMISSIVE, color) == AI_SUCCESS)
  {
    m_emissiveIntensity = Vector3 (color.r, color.g, color.b);
  }

  float shininess;
  // Some exporters write 0 for "not shiny"; a power below 1 is treated as missing.
  if (material->Get (AI_MATKEY_SHININESS, shininess) == AI_SUCCESS
      && shininess >= 1.0f)
  {
    m_specularPower = shininess;
  }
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
