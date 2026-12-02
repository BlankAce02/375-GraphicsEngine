#version 330
/*
  Filename: Gouraud.vert
  Authors: Gary M. Zoppetti, Ph.D. & Chad Hogg
  Course: CSCI375
  Assignment: A09Lighting
  Description: A vertex shader that performs Gouraud shading: it lights each
    vertex using the Phong reflection model, with up to 8 light sources of any
    type, and outputs a color that is interpolated across each triangle.  All
    lighting calculations are done in eye space.  Use it with Vec3.frag.
*/

/*********************************************************/
// Vertex attributes
// Incoming position attribute for each vertex (object space)
layout (location = 0) in vec3 aPosition;
// Incoming normal attribute for each vertex (object space)
layout (location = 2) in vec3 aNormal;

/*********************************************************/
// Transformation matrices, provided by Mesh::draw
// Transforms object space to eye space (View * World)
uniform mat4 uModelView;
// Transforms eye space to clip space
uniform mat4 uProjection;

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
// The vertex color we will output, to be interpolated
out vec3 vColor;

/*********************************************************/

// Computes the diffuse and specular light reflected toward the eye from one
//   light source, at one point on a surface.
// position: The point, in eye space.
// normal: The (unit length) surface normal at that point, in eye space.
vec3
calculateLighting (Light light, vec3 position, vec3 normal);

/*********************************************************/

void
main ()
{
  // Transform the vertex from object space to clip space
  gl_Position = uProjection * uModelView * vec4 (aPosition, 1.0);

  // Transform the position and normal into eye space, where we do lighting
  vec3 position = vec3 (uModelView * vec4 (aPosition, 1.0));
  // Normals need the inverse transpose of the upper-left 3x3 (Lecture 16)
  mat3 normalTransform = transpose (inverse (mat3 (uModelView)));
  vec3 normal = normalize (normalTransform * aNormal);

  // Emitted and ambient light do not depend on any particular light source
  vColor = uEmissiveIntensity + uAmbientReflection * uAmbientIntensity;
  // Add the diffuse and specular light from each light source
  for (int i = 0; i < uNumLights; ++i)
  {
    vColor += calculateLighting (uLights[i], position, normal);
  }
  // Stay in bounds [0, 1]
  vColor = clamp (vColor, 0.0, 1.0);
}

/*********************************************************/

vec3
calculateLighting (Light light, vec3 position, vec3 normal)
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
  vec3 diffuse = uDiffuseReflection * light.intensity * lambertian;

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
