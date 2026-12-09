#version 330
/*
  Filename: Phong.vert
  Authors: Gary M. Zoppetti, Ph.D., Chad Hogg & Calvin Becker
  Course: CSCI375
  Assignment: A10Project
  Description: The vertex shader half of Phong shading.  It does no lighting;
    it outputs each vertex's position and normal in eye space, which are
    interpolated across each triangle so that Phong.frag can light every
    fragment.
*/

/*********************************************************/
// Vertex attributes
// Incoming position attribute for each vertex (object space)
layout (location = 0) in vec3 aPosition;
// Incoming normal attribute for each vertex (object space)
layout (location = 2) in vec3 aNormal;
// Incoming texture coordinates for each vertex (only TexturedMesh provides
//   these; for any other Mesh they are always (0, 0))
layout (location = 3) in vec2 aTexCoord;

/*********************************************************/
// Transformation matrices, provided by Mesh::draw
// Transforms object space to eye space (View * World)
uniform mat4 uModelView;
// Transforms eye space to clip space
uniform mat4 uProjection;

/*********************************************************/
// Outputs, to be interpolated across each triangle
// The vertex position, in eye space
out vec3 vPosition;
// The vertex normal, in eye space
out vec3 vNormal;
// The texture coordinates, passed through unchanged
out vec2 vTexCoord;

/*********************************************************/

void
main ()
{
  // Transform the vertex from object space to clip space
  gl_Position = uProjection * uModelView * vec4 (aPosition, 1.0);

  // Transform the position and normal into eye space, where we do lighting
  vPosition = vec3 (uModelView * vec4 (aPosition, 1.0));
  // Normals need the inverse transpose of the upper-left 3x3 (Lecture 16)
  mat3 normalTransform = transpose (inverse (mat3 (uModelView)));
  vNormal = normalize (normalTransform * aNormal);

  // Texture coordinates need no transformation; interpolation does the rest
  vTexCoord = aTexCoord;
}
