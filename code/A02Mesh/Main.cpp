/// \file Main.cpp
/// \brief Declaration of main function, helper functions, and helper classes.
/// \author Gary M. Zopetti, Chad Hogg, Calvin Becker
/// \version A02
///
/// This is a fairly simple program that uses OpenGL 3.3 to draw a scene.  It
///   allows limited movement of a very simple virtual camera.


/******************************************************************/
// System includes
#include <cstdio>
#include <cstdlib>
#include <vector>

// Use GLEW so we can access the latest OpenGL functionality
// Always include GLEW before GLFW!
#include <GL/glew.h>
// Use GLFW so we can create windows and handle events in a
//   platform-independent way
#include <GLFW/glfw3.h>

// GLM is a header-only library, so we do not need to link to it
// It provides matrix classes and mathematical functions
#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>
// Need for "value_ptr", which allows us to get a pointer from a matrix
#include <glm/gtc/type_ptr.hpp>
// Transforms like lookat, perspective, rotate, scale, translate
#include <glm/gtc/matrix_transform.hpp>


/******************************************************************/
// Local includes
#include "RealOpenGLContext.hpp"
#include "ShaderProgram.hpp"


/******************************************************************/
// Local types

/// \brief The location and orientation through which we view the Scene.
///
/// This will be replaced in a future assignment with a much more robust and
///   interesting version, but is sufficient for now.
struct Camera
{
  /// The location of this Camera in world coordinates.
  glm::vec3 position;
  /// The point in world coordinates that this Camera is focusing on.
  glm::vec3 at;
  /// The direction in world coordinates that this Camera considers to be up.
  glm::vec3 up;
  /// A projection matrix for this Camera.
  glm::mat4 projection;
};


/******************************************************************/
// Global variables

/// \brief The OpenGLContext through which all OpenGL calls will be made.
///
/// This should be allocated in ::init and deallocated in ::releaseGlResources.
OpenGLContext* g_context;

// We use one VAO for each object we draw
/// \brief A collection of the VAOs for each of the objects we want to draw.
///
/// This will be filled in initScene, and its contents need to be deleted in
///   releaseGlResources.
std::vector<GLuint> g_vaos;

/// \brief The ShaderProgram that transforms and lights the primitives.
///
/// This should be allocated in ::initShaders and deallocated in
///   ::releaseGlResources.
ShaderProgram* g_shaderProgram;

/// \brief The Camera that views the Scene.
///
/// This should be allocated in ::initCamera and deallocated in
///   ::releaseGlResources.
Camera* g_camera;

/******************************************************************/
// Function prototypes

/// \brief Initializes all libraries and global variables.
/// \param[out] window A pointer that will be filled with a GLFWwindow.
///
/// This should be called once at the beginning of the application.
void
init (GLFWwindow*& window);

/// \brief Initializes the GLFW library.  Should only be called by ::init.
void
initGlfw ();

/// \brief Initializes the GLEW library.  Should only be called by ::init.
void
initGlew ();

/// \brief Creates and initializes the window.  Should only be called by
///   ::init.
/// \param[out] window A pointer that will be filled with a GLFWwindow.
void
initWindow (GLFWwindow*& window);

/// \brief Re-renders the window.  This should be called whenever the window
///   size changes.
/// \param[in] window The GLFWwindow to reset.
/// \param[in] width The new width of the window.
/// \param[in] height The new height of the window.
void
resetViewport (GLFWwindow* window, int width, int height);

/// \brief Creates the Scene.  Should only be called by ::init.
void
initScene ();

/// \brief Creates the ShaderProgram.  Should only be called by ::init.
void
initShaders ();

/// \brief Initializes the Camera.  Should only be called by ::init.
void
initCamera ();

/// \brief Moves geometric objects around using game logic.  This should be
///   called for every frame.
/// \param[in] time The number of seconds since the previous update.
void
updateScene (double time);

/// \brief Draws the Scene onto the window.  This should be called for every
///   frame.
/// \param[in] window The GLFWwindow to draw in.
void
drawScene (GLFWwindow* window);

/// \brief Responds to any user input.  This should be set as a callback.
/// \param[in] window The GLFWwindow the input came from.
/// \param[in] key The key that was pressed or released.
/// \param[in] scanCode The system-specific scancode of the key.
/// \param[in] action What happened to the key.
/// \param[in] modifiers Which modifier keys were depressed.
void
processKeys (GLFWwindow* window, int key, int scanCode, int action,
	     int modifiers);

/// \brief Cleans up all resources as program exits.
void
releaseGlResources ();

/// \brief Prints an error from GLFW.
/// \param[in] error The error code.
/// \param[in] description The error text.
void
outputGlfwError (int error, const char* description);

/******************************************************************/

/// \brief Runs our program.
/// \param[in] argc The number of command-line arguments, which we ignore.
/// \param[in] argv The array of command-line-arguments, which we ignore.
int
main (int argc, char* argv[])
{
  GLFWwindow* window;
  init (window);

  // Game/render loop
  double previousTime = glfwGetTime ();
  while (!glfwWindowShouldClose (window))
  {
    double currentTime = glfwGetTime ();
    // Compute frame times, which we can use later for frame rate computation,
    //   animation, and physics.
    double deltaTime = currentTime - previousTime;
    previousTime = currentTime;
    updateScene (deltaTime);
    drawScene (window);
    // Process events in the event queue, which results in callbacks
    //   being invoked.
    glfwPollEvents ();
  }

  releaseGlResources ();
  // Destroying the window destroys the OpenGL context
  glfwDestroyWindow (window);
  glfwTerminate ();

  return EXIT_SUCCESS;
}

/******************************************************************/

void
init (GLFWwindow*& window)
{
  g_context = new RealOpenGLContext ();
  // Always initialize GLFW before GLEW
  initGlfw ();
  initWindow (window);
  initGlew ();
  initShaders ();
  initCamera ();
  initScene ();
}

/******************************************************************/

void
initGlfw ()
{
  glfwSetErrorCallback (outputGlfwError);
#ifdef __APPLE__
  // On Mac, use the Cocoa backend.
  glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_COCOA);
#else
  // On Linux, use Wayland's X11 compatibility layer rather than Wayland itself.
  glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);
#endif
  if (!glfwInit ())
  {
    fprintf (stderr, "Failed to init GLFW -- exiting\n");
    exit (EXIT_FAILURE);
  }
}

/******************************************************************/

void
initWindow (GLFWwindow*& window)
{
  glfwWindowHint (GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint (GLFW_CONTEXT_VERSION_MINOR, 3);
#ifdef __APPLE__
  // Necessary on MacOS! Was needed in one case on Linux too.
  glfwWindowHint (GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
  glfwWindowHint (GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#endif
  window = glfwCreateWindow (800, 600, "OpenGL Engine", nullptr, nullptr);
  if (window == nullptr)
  {
    fprintf (stderr, "Failed to init the window -- exiting\n");
    glfwTerminate ();
    exit (EXIT_FAILURE);
  }
  glfwSetWindowPos (window, 200, 100);

  glfwMakeContextCurrent (window);
  // Swap buffers after 1 frame
  glfwSwapInterval (1);
  glfwSetKeyCallback (window, processKeys);
  glfwSetFramebufferSizeCallback (window, resetViewport);

  // Specify background color
  g_context->clearColor (0.0f, 0.0f, 0.0f, 1.0f);
  // Enable depth testing so occluded surfaces aren't drawn
  g_context->enable (GL_DEPTH_TEST);
  // Enable the culling of back-facing triangles
  // A triangle must be wound CCW in window coordinates to be front facing
  // If it is wound CW it is back facing and will NOT be displayed!
  g_context->enable (GL_CULL_FACE);
  // The next two setting are default, but we'll be explicit.
  g_context->frontFace (GL_CCW);
  g_context->cullFace (GL_BACK);
  // Set initial viewport size
  int width, height;
  glfwGetFramebufferSize (window, &width, &height);
  g_context->viewport (0, 0, width, height);
}

/******************************************************************/

void
initGlew ()
{
  GLenum status = glewInit ();
  if (status != GLEW_OK)
  {
    fprintf (stderr, "Failed to initialize GLEW -- exiting"
	     " (%s).\n",
	     glewGetErrorString (status));
    exit (EXIT_FAILURE);
  }
  const GLubyte* version = glewGetString (GLEW_VERSION);
  fprintf (stderr, "Using GLEW version %s.\n", version);
  version = g_context->getString (GL_VERSION);
  fprintf (stderr, "Using OpenGL version %s\n", version);
}

/******************************************************************/

void
resetViewport (GLFWwindow* window, int width, int height)
{
  // Render into entire window
  // Origin for window coordinates is lower-left of window
  g_context->viewport (0, 0, width, height);
}

/******************************************************************/

void
initScene ()
{
  // These control how our C++ program communicates with the shaders
  const GLint POSITION_ATTRIB_INDEX = 0;
  const GLint COLOR_ATTRIB_INDEX = 1;

  const unsigned NUM_VAOS = 1;
  g_vaos.resize (NUM_VAOS);
  g_context->genVertexArrays (NUM_VAOS, g_vaos.data ());

  //////////////////////////////
  // Set up triangle geometry
  g_context->bindVertexArray (g_vaos[0]);
  GLuint triVbo;
  g_context->genBuffers (1, &triVbo);
  g_context->bindBuffer (GL_ARRAY_BUFFER, triVbo);
  // 3 3D points, followed by 3 RGB colors
  std::vector<float> triVertices {
      0.0f, 5.0f, 0.0f,   // 3-d coordinates of first vertex (X, Y, Z)
      1.0f, 0.0f, 0.0f,   // color of first vertex (R, G, B)
      -5.0f, -5.0f, 0.0f, // 3-d coordinates of second vertex (X, Y, Z)
      0.0f, 1.0f, 0.0f,   // color of second vertex (R, G, B)
      5.0f, -5.0f, 0.0f,  // 3-d coordinates of third vertex (X, Y, Z)
      0.0f, 0.0f, 1.0f    // color of third vertex (R, G, B)
      };
  g_context->bufferData (GL_ARRAY_BUFFER, triVertices.size () * sizeof(float),
			 triVertices.data (),
			 GL_STATIC_DRAW);
  // Tell the shaders how the data in the array is laid out
  g_context->enableVertexAttribArray (POSITION_ATTRIB_INDEX);
  // Positions have 3 parts, each are floats, and start at beginning of array
  g_context->vertexAttribPointer (POSITION_ATTRIB_INDEX, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float),
				  reinterpret_cast<void*> (0));
  g_context->enableVertexAttribArray (COLOR_ATTRIB_INDEX);
  // Colors have 3 parts, each are floats, and start at 4th position in array
  g_context->vertexAttribPointer (COLOR_ATTRIB_INDEX, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float),
				  reinterpret_cast<void*> (3 * sizeof(float)));
  g_context->bindVertexArray (0);
}

/******************************************************************/

void
initShaders ()
{
  // Create shader programs, which consist of linked shaders.
  // No need to use the program until we draw or set uniform variables.
  g_shaderProgram = new ShaderProgram (g_context);
  g_shaderProgram->createVertexShader ("Vec3.vert");
  g_shaderProgram->createFragmentShader ("Vec3.frag");
  g_shaderProgram->link ();
}

/******************************************************************/

void
initCamera ()
{
  g_camera = new Camera ();
  // Define the projection, which will remain constant
  float verticalFov = glm::radians (50.0f);
  float aspectRatio = 1200.0f / 900;
  // Near plane
  float nearZ = 0.01f;
  // Far plane
  float farZ = 40.0f;
  g_camera->projection = glm::perspective (verticalFov, aspectRatio, nearZ,
					   farZ);
  // Enable shader program so we can set uniforms
  g_shaderProgram->enable ();
  g_shaderProgram->setUniformMatrix ("uProjection", g_camera->projection);
  // Define the camera's coordinate system
  g_camera->position = glm::vec3 (0, 0, 12.0f);
  g_camera->at = glm::vec3 (0, 0, 0);
  g_camera->up = glm::vec3 (0, 1, 0);
}

/******************************************************************/

void
updateScene (double time)
{
  // No updates in this simple program.
}

/******************************************************************/

void
drawScene (GLFWwindow* window)
{
  g_context->clear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  // Iterate over each object in scene and draw it
  // The shader program is already enabled, but we do not want to
  //   make that assumption in general.
  g_shaderProgram->enable ();
  // Set shader uniforms
  // Only the model-view matrix needs set, since the projection is
  //   already set and it will persist.
  // Create view matrix
  glm::mat4 modelView = glm::lookAt (g_camera->position, g_camera->at, g_camera->up);
  g_shaderProgram->setUniformMatrix ("uModelView", modelView);

  g_context->bindVertexArray (g_vaos[0]);
  g_context->drawArrays (GL_TRIANGLES, 0, 3);
  g_context->bindVertexArray (0);

  g_shaderProgram->disable ();

  // Swap the front and back buffers.
  // We draw to the back buffer, which is then swapped with the front
  //   for display.
  glfwSwapBuffers (window);
}


/******************************************************************/

void
processKeys (GLFWwindow* window, int key, int scanCode, int action,
	     int modifiers)
{
  // Actions are GLFW_PRESS, GLFW_RELEASE, and GLFW_REPEAT
  // Exit if ESC is pressed
  if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
  {
    glfwSetWindowShouldClose (window, GL_TRUE);
    return;
  }

  // Translate camera/eye point using WASD keys
  const float MOVEMENT_DELTA = 1.0f;
  if (key == GLFW_KEY_W && action == GLFW_PRESS)
    g_camera->position.z -= MOVEMENT_DELTA;
  else if (key == GLFW_KEY_S && action == GLFW_PRESS)
    g_camera->position.z += MOVEMENT_DELTA;
  // TODO: Add support for movement along x and y axes
  if (key == GLFW_KEY_A && action == GLFW_PRESS)
    g_camera->position.x -= MOVEMENT_DELTA;
  else if (key == GLFW_KEY_D && action == GLFW_PRESS)
    g_camera->position.x += MOVEMENT_DELTA;
  if (key == GLFW_KEY_C && action == GLFW_PRESS)
    g_camera->position.y -= MOVEMENT_DELTA;
  else if (key == GLFW_KEY_F && action == GLFW_PRESS)
    g_camera->position.y += MOVEMENT_DELTA;
}

/******************************************************************/

void
releaseGlResources ()
{
  // Delete OpenGL resources, particularly important if program will
  //   continue running
  g_context->deleteVertexArrays (g_vaos.size (), g_vaos.data ());
  delete g_camera;
  delete g_shaderProgram;
  delete g_context;
}

/******************************************************************/

void
outputGlfwError (int error, const char* description)
{
  fprintf (stderr, "GLFW error: %s, code %d\n", description, error);
}

/******************************************************************/
