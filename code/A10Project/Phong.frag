#version 330
/*
  Filename: Phong.frag
  Authors: Gary M. Zoppetti, Ph.D., Chad Hogg & Calvin Becker
  Course: CSCI375
  Assignment: A10Project
  Description: The fragment shader half of Phong shading.  It lights each
    fragment using the Phong reflection model, with up to 8 light sources of
    any type, from the eye-space position and normal interpolated from
    Phong.vert.  All lighting calculations are done in eye space.
*/

/*********************************************************/
// Inputs, interpolated from Phong.vert
// The fragment position, in eye space
in vec3 vPosition;
// The fragment normal, in eye space (interpolation may have shortened it)
in vec3 vNormal;
// The fragment's texture coordinates
in vec2 vTexCoord;

/*********************************************************/
// Light sources, provided by Scene::draw

// Information about one light source.  Because different types of light
//   source need different information, not every type uses every field.
struct Light
{
  // 0 if directional, 1 if point, 2 if spot.
  int type;
  // The RGB intensity of the light (I) -- used by all.
  vec3 intensity;
  // The position of the light, in eye space -- used by point and spot.
  vec3 position;
  // The constant, linear, and quadratic attenuation coefficients
  //   (k_c, k_l, k_q) -- used by point and spot.
  vec3 attenuationCoefficients;
  // The direction the light travels / points, in eye space -- used by
  //   directional and spot.
  vec3 direction;
  // The cosine of the angle between the center and edge of the cone -- used
  //   by spot.
  float cutoffCosAngle;
  // How quickly the light dims away from the center of the cone -- used by
  //   spot.
  float falloff;
};

// The number of elements of uLights that are actually in use.
uniform int uNumLights;
// The light sources.  The size must match Scene::MAX_LIGHTS.
const int MAX_LIGHTS = 8;
uniform Light uLights[MAX_LIGHTS];

// The RGB intensity of the ambient light (I_a).
uniform vec3 uAmbientIntensity;

/*********************************************************/
// Material properties, provided by NormalsMesh::setUniforms
uniform vec3  uAmbientReflection;   // k_a
uniform vec3  uDiffuseReflection;   // k_d
uniform vec3  uSpecularReflection;  // k_s
uniform float uSpecularPower;       // n_shiny
uniform vec3  uEmissiveIntensity;   // O_e

/*********************************************************/
// Texture, provided by TexturedMesh::setUniforms
// The texture unit the diffuse texture is bound to
uniform sampler2D uTexture;
// 1 if this mesh has a texture, 0 if not (set by NormalsMesh::setUniforms)
uniform int uHasTexture;

/*********************************************************/
// The fragment color we will output (R, G, B, A)
out vec4 fColor;

/*********************************************************/

// Computes the diffuse and specular light reflected toward the eye from one
//   light source, at one point on a surface.
// position: The point, in eye space.
// normal: The (unit length) surface normal at that point, in eye space.
// diffuseReflection: k_d at that point (already scaled by any texture).
vec3
calculateLighting (Light light, vec3 position, vec3 normal,
                   vec3 diffuseReflection);

/*********************************************************/

void
main ()
{
  // Interpolation shortens normals, so make this one unit length again
  vec3 normal = normalize (vNormal);

  // A diffuse texture map scales the ambient and diffuse reflectance (as the
  //   MTL format defines it); specular and emissive are not affected.
  vec3 ambientReflection = uAmbientReflection;
  vec3 diffuseReflection = uDiffuseReflection;
  if (uHasTexture != 0)
  {
    vec3 textureColor = texture (uTexture, vTexCoord).rgb;
    ambientReflection *= textureColor;
    diffuseReflection *= textureColor;
  }

  // Emitted and ambient light do not depend on any particular light source
  vec3 color = uEmissiveIntensity + ambientReflection * uAmbientIntensity;
  // Add the diffuse and specular light from each light source
  for (int i = 0; i < uNumLights; ++i)
  {
    color += calculateLighting (uLights[i], vPosition, normal,
                                diffuseReflection);
  }
  // Stay in bounds [0, 1]
  fColor = vec4 (clamp (color, 0.0, 1.0), 1.0);
}

/*********************************************************/

vec3
calculateLighting (Light light, vec3 position, vec3 normal,
                   vec3 diffuseReflection)
{
  // l: the direction from the surface point toward the light
  vec3 l;
  if (light.type == 0)
  { // Directional: the light travels in light.direction, so it comes from
    //   the opposite way
    l = normalize (-light.direction);
  }
  else
  { // Point or spot
    l = normalize (light.position - position);
  }

  // Lambert's cosine law
  float lambertian = max (dot (l, normal), 0.0);
  if (lambertian <= 0.0)
  { // The light is hitting the back of the surface (or just its edge)
    return vec3 (0.0);
  }
  vec3 diffuse = diffuseReflection * light.intensity * lambertian;

  // r: the perfect reflection of the incoming light
  vec3 r = reflect (-l, normal);
  // v: the direction from the surface point toward the eye, which is at the
  //   origin in eye space
  vec3 v = normalize (-position);
  float specularCoefficient = pow (max (dot (r, v), 0.0), uSpecularPower);
  vec3 specular = uSpecularReflection * light.intensity * specularCoefficient;

  // Attenuation: directional lights do not get weaker with distance
  float a = 1.0;
  if (light.type != 0)
  {
    float d = length (light.position - position);
    a = 1.0 / (light.attenuationCoefficients.x
               + light.attenuationCoefficients.y * d
               + light.attenuationCoefficients.z * d * d);
  }

  // Spot factor: only spot lights are limited to a cone
  float s = 1.0;
  if (light.type == 2)
  {
    float cosTheta = dot (-l, normalize (light.direction));
    // (pow is undefined for negative bases, which a cone wider than 180
    //   degrees could otherwise produce)
    s = (cosTheta >= light.cutoffCosAngle) ? pow (max (cosTheta, 0.0), light.falloff) : 0.0;
  }

  return s * a * (diffuse + specular);
}
