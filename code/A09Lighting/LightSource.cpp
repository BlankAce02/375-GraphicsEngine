/// \file LightSource.cpp
/// \brief Definitions of the LightSource class hierarchy.
/// \author Calvin Becker
/// \version A09

#include <cmath>
#include <numbers>
#include <string>

#include "LightSource.hpp"

/// \brief Transforms a point (w = 1) from world coordinates to eye
///   coordinates: it is rotated and then translated.
/// \param[in] viewMatrix The view matrix.
/// \param[in] point The point, in world coordinates.
/// \return The point, in eye coordinates.
static Vector3
transformPoint (const Transform& viewMatrix, const Vector3& point)
{
  return viewMatrix.getOrientation () * point + viewMatrix.getPosition ();
}

/// \brief Transforms a direction (w = 0) from world coordinates to eye
///   coordinates: it is rotated but not translated.
/// \param[in] viewMatrix The view matrix.
/// \param[in] direction The direction, in world coordinates.
/// \return The direction, in eye coordinates.
static Vector3
transformDirection (const Transform& viewMatrix, const Vector3& direction)
{
  return viewMatrix.getOrientation () * direction;
}

/******************************************************************/
// LightSource

LightSource::LightSource (const Vector3& intensity)
  : m_intensity (intensity)
{
}

LightSource::~LightSource ()
{
}

void
LightSource::setIntensity (const Vector3& intensity)
{
  m_intensity = intensity;
}

void
LightSource::setUniforms (ShaderProgram* shader, unsigned int index,
			  const Transform& /* viewMatrix */) const
{
  std::string prefix = getUniformPrefix (index);
  // getType is virtual, so subclasses report their own type here.
  shader->setUniformInt (prefix + "type", getType ());
  // Intensity is not a position or direction, so it is not transformed.
  shader->setUniformVector3 (prefix + "intensity", m_intensity);
}

std::string
LightSource::getUniformPrefix (unsigned int index)
{
  return "uLights[" + std::to_string (index) + "].";
}

/******************************************************************/
// DirectionalLightSource

DirectionalLightSource::DirectionalLightSource (const Vector3& intensity,
						const Vector3& direction)
  : LightSource (intensity), m_direction (direction)
{
}

DirectionalLightSource::~DirectionalLightSource ()
{
}

int
DirectionalLightSource::getType () const
{
  return 0;
}

void
DirectionalLightSource::setDirection (const Vector3& direction)
{
  m_direction = direction;
}

void
DirectionalLightSource::setUniforms (ShaderProgram* shader, unsigned int index,
				     const Transform& viewMatrix) const
{
  LightSource::setUniforms (shader, index, viewMatrix);
  std::string prefix = getUniformPrefix (index);
  shader->setUniformVector3 (prefix + "direction",
			     transformDirection (viewMatrix, m_direction));
}

/******************************************************************/
// PointLightSource

PointLightSource::PointLightSource (const Vector3& intensity,
				    const Vector3& position,
				    const Vector3& attenuationCoefficients)
  : LightSource (intensity), m_position (position),
    m_attenuationCoefficients (attenuationCoefficients)
{
}

PointLightSource::~PointLightSource ()
{
}

int
PointLightSource::getType () const
{
  return 1;
}

void
PointLightSource::setPosition (const Vector3& position)
{
  m_position = position;
}

void
PointLightSource::setUniforms (ShaderProgram* shader, unsigned int index,
			       const Transform& viewMatrix) const
{
  LightSource::setUniforms (shader, index, viewMatrix);
  std::string prefix = getUniformPrefix (index);
  shader->setUniformVector3 (prefix + "position",
			     transformPoint (viewMatrix, m_position));
  // Attenuation coefficients are not a position or direction.
  shader->setUniformVector3 (prefix + "attenuationCoefficients",
			     m_attenuationCoefficients);
}

/******************************************************************/
// SpotLightSource

SpotLightSource::SpotLightSource (const Vector3& intensity,
				  const Vector3& position,
				  const Vector3& attenuationCoefficients,
				  const Vector3& direction,
				  float cutoffAngleDegrees, float falloff)
  : PointLightSource (intensity, position, attenuationCoefficients),
    m_direction (direction), m_cutoffAngleDegrees (cutoffAngleDegrees),
    m_falloff (falloff)
{
}

SpotLightSource::~SpotLightSource ()
{
}

int
SpotLightSource::getType () const
{
  return 2;
}

void
SpotLightSource::setDirection (const Vector3& direction)
{
  m_direction = direction;
}

void
SpotLightSource::setUniforms (ShaderProgram* shader, unsigned int index,
			      const Transform& viewMatrix) const
{
  PointLightSource::setUniforms (shader, index, viewMatrix);
  std::string prefix = getUniformPrefix (index);
  shader->setUniformVector3 (prefix + "direction",
			     transformDirection (viewMatrix, m_direction));
  // The shader compares cosines, and std::cos expects radians.
  float cutoffRadians = m_cutoffAngleDegrees * std::numbers::pi_v<float> / 180.0f;
  shader->setUniformFloat (prefix + "cutoffCosAngle", std::cos (cutoffRadians));
  shader->setUniformFloat (prefix + "falloff", m_falloff);
}
