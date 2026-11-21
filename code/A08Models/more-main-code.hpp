// This file contains pieces of code that should replace parts of your Main.cpp.
// Don't actually put this file into your project -- just copy from it.
// (This is for the "Choice Of Several Shader Programs" step.)


// Replace the declaration of the g_shaderProgram global variable with these:


/// \brief The ShaderProgram for meshes that provide their own colors.
///
/// This should be allocated in ::initShaders and deallocated in
///   ::releaseGlResources.
ShaderProgram* g_shaderProgramColors;

/// \brief The ShaderProgram for meshes that provide normal vectors, which
///   computes colors from them.
///
/// This should be allocated in ::initShaders and deallocated in
///   ::releaseGlResources.
ShaderProgram* g_shaderProgramNormals;


// Replace the body of initShaders with this:


  // Create shader programs, which consist of linked shaders.
  // No need to use the program until we draw or set uniform variables.
  g_shaderProgramColors = new ShaderProgram (g_context);
  g_shaderProgramColors->createVertexShader ("Vec3.vert");
  g_shaderProgramColors->createFragmentShader ("Vec3.frag");
  g_shaderProgramColors->link ();
  g_shaderProgramNormals = new ShaderProgram (g_context);
  g_shaderProgramNormals->createVertexShader ("Vec3Norm.vert");
  g_shaderProgramNormals->createFragmentShader ("Vec3.frag");
  g_shaderProgramNormals->link ();


// In releaseGlResources, replace the line that deletes g_shaderProgram with:


  delete g_shaderProgramColors;
  delete g_shaderProgramNormals;


// In initScene, pass both shader programs to the MyScene constructor:


  g_scene = new MyScene (g_context, g_shaderProgramColors,
			 g_shaderProgramNormals);


// In drawScene, the Scene no longer needs to be told which shader to use:


  g_scene->draw (g_camera->getViewMatrix (), g_camera->getProjectionMatrix ());
