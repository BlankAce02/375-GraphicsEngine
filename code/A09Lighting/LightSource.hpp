/// \file LightSource.hpp
/// \brief Declarations of the LightSource class hierarchy.
/// \author Chad Hogg
/// \version A09
///
/// Every light source belongs in one slot of the uLights array declared by
///   our lighting shaders.  The uniforms in slot i have names like
///   "uLights[i].intensity", and are described in Lecture 18:
///
///   Field                     Directional  Point  Spot
///   type (int)                     0         1      2
///   intensity (vec3)               X         X      X
///   direction (vec3, eye space)    X                X
///   position (vec3, eye space)               X      X
///   attenuationCoefficients (vec3)           X      X
///   cutoffCosAngle (float)                          X
///   falloff (float)                                 X
///
/// Light sources are stored in world coordinates, but our lighting math
///   happens in eye space, so each light transforms its position and/or
///   direction by the view matrix as it sets its uniforms.

#ifndef LIGHT_SOURCE_HPP
#define LIGHT_SOURCE_HPP

#include <string>

#include "ShaderProgram.hpp"
#include "Transform.hpp"
#include "Vector3.hpp"

/// \brief A source of light that can be placed in a Scene.
/// This is an abstract base class; only its subclasses can be instantiated.
class LightSource
{
public:

  /// \brief Constructs a LightSource.
  /// \param[in] intensity The RGB intensity of the light, each from 0 to 1.
  /// \post The intensity has been stored.
  LightSource (const Vector3& intensity);

  /// \brief Destructs a LightSource.
  virtual
  ~LightSource ();

  /// \brief Gets the number the shaders use to identify this type of light.
  /// \return 0 for a directional light, 1 for a point light, or 2 for a spot
  ///   light.
  virtual int
  getType () const = 0;

  /// \brief Changes the intensity of this light.
  /// \param[in] intensity The RGB intensity of the light, each from 0 to 1.
  /// \post The intensity has been stored.
  void
  setIntensity (const Vector3& intensity);

  /// \brief Sets all of the uniforms that describe this light source.
  /// \param[in] shader The ShaderProgram whose uniforms should be set.
  /// \param[in] index Which element of the uLights array this light fills.
  /// \param[in] viewMatrix The view matrix, which transforms world
  ///   coordinates into eye coordinates.
  /// \pre shader is enabled.
  /// \post The "type" and "intensity" fields of uLights[index] have been set.
  ///   Subclasses override this function to also set the fields that are
  ///   specific to them, in eye coordinates.
  virtual void
  setUniforms (ShaderProgram* shader, unsigned int index,
	       const Transform& viewMatrix) const;

protected:

  /// \brief Gets the beginning of the names of this light's uniforms.
  /// \param[in] index Which element of the uLights array this light fills.
  /// \return A string like "uLights[3]." (for an index of 3), to which a
  ///   field name can be appended.
  static std::string
  getUniformPrefix (unsigned int index);

private:

  /// \brief The RGB intensity of the light.
  Vector3 m_intensity;
};


/// \brief A light infinitely far away, whose parallel rays all travel in the
///   same direction (like the sun).
class DirectionalLightSource : public LightSource
{
public:

  /// \brief Constructs a DirectionalLightSource.
  /// \param[in] intensity The RGB intensity of the light, each from 0 to 1.
  /// \param[in] direction The direction (in world coordinates) that the light
  ///   travels.
  /// \post The parameters have been stored.
  DirectionalLightSource (const Vector3& intensity, const Vector3& direction);

  /// \brief Destructs a DirectionalLightSource.
  virtual
  ~DirectionalLightSource ();

  /// \brief Gets the number the shaders use to identify this type of light.
  /// \return 0.
  virtual int
  getType () const;

  /// \brief Changes the direction this light travels.
  /// \param[in] direction The direction (in world coordinates) that the light
  ///   travels.
  /// \post The direction has been stored.
  void
  setDirection (const Vector3& direction);

  /// \brief Sets all of the uniforms that describe this light source.
  /// \param[in] shader The ShaderProgram whose uniforms should be set.
  /// \param[in] index Which element of the uLights array this light fills.
  /// \param[in] viewMatrix The view matrix, which transforms world
  ///   coordinates into eye coordinates.
  /// \pre shader is enabled.
  /// \post The "type", "intensity", and "direction" fields of uLights[index]
  ///   have been set, with the direction in eye coordinates.
  virtual void
  setUniforms (ShaderProgram* shader, unsigned int index,
	       const Transform& viewMatrix) const;

private:

  /// \brief The direction (in world coordinates) that the light travels.
  Vector3 m_direction;
};


/// \brief A light at a specific location, shining equally in all directions
///   (like a light bulb), that gets weaker with distance.
class PointLightSource : public LightSource
{
public:

  /// \brief Constructs a PointLightSource.
  /// \param[in] intensity The RGB intensity of the light, each from 0 to 1.
  /// \param[in] position The location (in world coordinates) of the light.
  /// \param[in] attenuationCoefficients The constant, linear, and quadratic
  ///   attenuation coefficients (k_c, k_l, k_q).
  /// \post The parameters have been stored.
  PointLightSource (const Vector3& intensity, const Vector3& position,
		    const Vector3& attenuationCoefficients);

  /// \brief Destructs a PointLightSource.
  virtual
  ~PointLightSource ();

  /// \brief Gets the number the shaders use to identify this type of light.
  /// \return 1.
  virtual int
  getType () const;

  /// \brief Moves this light.
  /// \param[in] position The location (in world coordinates) of the light.
  /// \post The position has been stored.
  void
  setPosition (const Vector3& position);

  /// \brief Sets all of the uniforms that describe this light source.
  /// \param[in] shader The ShaderProgram whose uniforms should be set.
  /// \param[in] index Which element of the uLights array this light fills.
  /// \param[in] viewMatrix The view matrix, which transforms world
  ///   coordinates into eye coordinates.
  /// \pre shader is enabled.
  /// \post The "type", "intensity", "position", and
  ///   "attenuationCoefficients" fields of uLights[index] have been set, with
  ///   the position in eye coordinates.
  virtual void
  setUniforms (ShaderProgram* shader, unsigned int index,
	       const Transform& viewMatrix) const;

private:

  /// \brief The location (in world coordinates) of the light.
  Vector3 m_position;
  /// \brief The constant, linear, and quadratic attenuation coefficients.
  Vector3 m_attenuationCoefficients;
};


/// \brief A point light that only shines within a cone (like a flashlight).
class SpotLightSource : public PointLightSource
{
public:

  /// \brief Constructs a SpotLightSource.
  /// \param[in] intensity The RGB intensity of the light, each from 0 to 1.
  /// \param[in] position The location (in world coordinates) of the light.
  /// \param[in] attenuationCoefficients The constant, linear, and quadratic
  ///   attenuation coefficients (k_c, k_l, k_q).
  /// \param[in] direction The direction (in world coordinates) that the
  ///   center of the cone points.
  /// \param[in] cutoffAngleDegrees The angle between the center of the cone
  ///   and its edge, in degrees.
  /// \param[in] falloff The exponent that controls how quickly the light
  ///   dims away from the center of the cone.
  /// \post The parameters have been stored.
  SpotLightSource (const Vector3& intensity, const Vector3& position,
		   const Vector3& attenuationCoefficients,
		   const Vector3& direction, float cutoffAngleDegrees,
		   float falloff);

  /// \brief Destructs a SpotLightSource.
  virtual
  ~SpotLightSource ();

  /// \brief Gets the number the shaders use to identify this type of light.
  /// \return 2.
  virtual int
  getType () const;

  /// \brief Changes the direction this light points.
  /// \param[in] direction The direction (in world coordinates) that the
  ///   center of the cone points.
  /// \post The direction has been stored.
  void
  setDirection (const Vector3& direction);

  /// \brief Sets all of the uniforms that describe this light source.
  /// \param[in] shader The ShaderProgram whose uniforms should be set.
  /// \param[in] index Which element of the uLights array this light fills.
  /// \param[in] viewMatrix The view matrix, which transforms world
  ///   coordinates into eye coordinates.
  /// \pre shader is enabled.
  /// \post The "type", "intensity", "position", "attenuationCoefficients",
  ///   "direction", "cutoffCosAngle", and "falloff" fields of uLights[index]
  ///   have been set, with the position and direction in eye coordinates and
  ///   cutoffCosAngle being the cosine of the cutoff angle.
  virtual void
  setUniforms (ShaderProgram* shader, unsigned int index,
	       const Transform& viewMatrix) const;

private:

  /// \brief The direction (in world coordinates) that the center of the cone
  ///   points.
  Vector3 m_direction;
  /// \brief The angle between the center of the cone and its edge, in
  ///   degrees.
  float m_cutoffAngleDegrees;
  /// \brief The exponent that controls how quickly the light dims away from
  ///   the center of the cone.
  float m_falloff;
};

#endif//LIGHT_SOURCE_HPP
