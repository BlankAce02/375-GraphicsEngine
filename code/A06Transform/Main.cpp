/// \file Main.cpp
/// \brief Declaration of main function, helper functions, and helper classes.
/// \author Gary M. Zopetti, Chad Hogg, Calvin Becker
/// \version A06
///
/// This is a fairly simple program that uses OpenGL 3.3 to draw a scene.  It
///   allows the camera to be moved with the keyboard and turned with the
///   mouse, and allows the active mesh to be moved, turned, and scaled with
///   the keyboard.


/******************************************************************/
// System includes
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <memory>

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
#include "Scene.hpp"
#include "MyScene.hpp"
#include "Camera.hpp"
#include "KeyBuffer.hpp"
#include "MouseBuffer.hpp"
#include "Mesh.hpp"
#include "Vector3.hpp"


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
Scene* g_scene;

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

/// \brief Which keys are currently held down.
///
/// This is updated by ::recordKeys and read by ::processKeys.
KeyBuffer g_keyBuffer;

/// \brief Which mouse buttons are down and where the cursor last was.
///
/// This is updated by ::recordMouseButton and ::recordMouseMovement.
MouseBuffer g_mouseBuffer;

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

/// \brief Records which keys are pressed or released.  This should be set as
///   a callback.
/// \param[in] window The GLFWwindow the input came from.
/// \param[in] key The key that was pressed or released.
/// \param[in] scanCode The system-specific scancode of the key.
/// \param[in] action What happened to the key.
/// \param[in] modifiers Which modifier keys were depressed.
void
recordKeys (GLFWwindow* window, int key, int scanCode, int action,
	    int modifiers);

/// \brief Moves the camera and active mesh based on which keys are held
///   down.  This should be called for every frame.
void
processKeys ();

/// \brief Records which mouse buttons are pressed or released.  This should
///   be set as a callback.
/// \param[in] window The GLFWwindow the input came from.
/// \param[in] button The mouse button that was pressed or released.
/// \param[in] action Whether the button was pressed or released.
/// \param[in] modifiers Which modifier keys were depressed.
void
recordMouseButton (GLFWwindow* window, int button, int action, int modifiers);

/// \brief Turns the camera when the mouse is dragged.  This should be set as a
///   callback.
/// \param[in] window The GLFWwindow the input came from.
/// \param[in] x The new X-coordinate of the cursor.
/// \param[in] y The new Y-coordinate of the cursor.
void
recordMouseMovement (GLFWwindow* window, double x, double y);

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
    processKeys ();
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
  glfwSetKeyCallback (window, recordKeys);
  glfwSetMouseButtonCallback (window, recordMouseButton);
  glfwSetCursorPosCallback (window, recordMouseMovement);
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
  // Every detail of the scene is now in MyScene
  g_scene = new MyScene (g_context);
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
  // Define the camera's pose.  Looking down the negative Z axis means that
  //   the direction the camera considers to be back is the positive Z axis.
  Vector3 eyePosition (0.0f, 0.0f, 12.0f);
  Vector3 localBackDirection (0.0f, 0.0f, 1.0f);
  // Define the viewing frustum, which will remain constant.
  float nearZ = 0.01f;
  float farZ = 40.0f;
  float aspectRatio = 1200.0f / 900;
  float verticalFovDegrees = 50.0f;
  g_camera = new Camera (eyePosition, localBackDirection, nearZ, farZ, aspectRatio, verticalFovDegrees);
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

  // The Scene knows about every object in the world, so it does the iterating
  g_scene->draw (g_shaderProgram, g_camera->getViewMatrix (), g_camera->getProjectionMatrix ());

  // Swap the front and back buffers.
  // We draw to the back buffer, which is then swapped with the front
  //   for display.
  glfwSwapBuffers (window);
}


/******************************************************************/

void
recordKeys (GLFWwindow* window, int key, int scanCode, int action,
	    int modifiers)
{
  // Actions are GLFW_PRESS, GLFW_RELEASE, and GLFW_REPEAT
  // Exit if ESC is pressed
  if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
  {
    glfwSetWindowShouldClose (window, GL_TRUE);
    return;
  }

  // Switch the active mesh only once per press, rather than every frame the
  //   key is held, so it is possible to land on a particular mesh.
  if (key == GLFW_KEY_MINUS && action == GLFW_PRESS)
  {
    g_scene->activatePreviousMesh ();
    return;
  }
  if (key == GLFW_KEY_EQUAL && action == GLFW_PRESS)
  {
    g_scene->activateNextMesh ();
    return;
  }

  // Only remember the key's state; the movement happens in processKeys.
  //   GLFW_REPEAT is ignored because the key is already recorded as down.
  if (action == GLFW_PRESS)
    g_keyBuffer.setKeyDown (key);
  else if (action == GLFW_RELEASE)
    g_keyBuffer.setKeyUp (key);
}

/******************************************************************/

void
processKeys ()
{
  // These are applied every frame a key is held, so they are small.
  const float MOVEMENT_DELTA = 0.03f;
  const float ANGLE_DELTA = 0.5f;
  const float SCALE_FACTOR = 1.01f;

  // Translate camera/eye point using WASD, C, and F keys.  (The camera is
  //   rotated with the mouse; see recordMouseMovement.)
  if (g_keyBuffer.isKeyDown (GLFW_KEY_W))
    g_camera->moveBack (-MOVEMENT_DELTA);
  else if (g_keyBuffer.isKeyDown (GLFW_KEY_S))
    g_camera->moveBack (MOVEMENT_DELTA);
  if (g_keyBuffer.isKeyDown (GLFW_KEY_A))
    g_camera->moveRight (-MOVEMENT_DELTA);
  else if (g_keyBuffer.isKeyDown (GLFW_KEY_D))
    g_camera->moveRight (MOVEMENT_DELTA);
  if (g_keyBuffer.isKeyDown (GLFW_KEY_C))
    g_camera->moveUp (-MOVEMENT_DELTA);
  else if (g_keyBuffer.isKeyDown (GLFW_KEY_F))
    g_camera->moveUp (MOVEMENT_DELTA);
  // Return the camera to where it started
  if (g_keyBuffer.isKeyDown (GLFW_KEY_R))
    g_camera->resetPose ();

  // Everything else acts on the active mesh, if there is one.
  Mesh* mesh = g_scene->getActiveMesh ();
  if (mesh == nullptr)
    return;

  // Turn the active mesh around its own axes
  if (g_keyBuffer.isKeyDown (GLFW_KEY_J))
    mesh->yaw (ANGLE_DELTA);
  else if (g_keyBuffer.isKeyDown (GLFW_KEY_L))
    mesh->yaw (-ANGLE_DELTA);
  if (g_keyBuffer.isKeyDown (GLFW_KEY_I))
    mesh->pitch (ANGLE_DELTA);
  else if (g_keyBuffer.isKeyDown (GLFW_KEY_K))
    mesh->pitch (-ANGLE_DELTA);
  if (g_keyBuffer.isKeyDown (GLFW_KEY_N))
    mesh->roll (ANGLE_DELTA);
  else if (g_keyBuffer.isKeyDown (GLFW_KEY_M))
    mesh->roll (-ANGLE_DELTA);

  // Move the active mesh along its own axes
  if (g_keyBuffer.isKeyDown (GLFW_KEY_1))
    mesh->moveRight (MOVEMENT_DELTA);
  else if (g_keyBuffer.isKeyDown (GLFW_KEY_2))
    mesh->moveRight (-MOVEMENT_DELTA);
  if (g_keyBuffer.isKeyDown (GLFW_KEY_3))
    mesh->moveUp (MOVEMENT_DELTA);
  else if (g_keyBuffer.isKeyDown (GLFW_KEY_4))
    mesh->moveUp (-MOVEMENT_DELTA);
  if (g_keyBuffer.isKeyDown (GLFW_KEY_5))
    mesh->moveBack (MOVEMENT_DELTA);
  else if (g_keyBuffer.isKeyDown (GLFW_KEY_6))
    mesh->moveBack (-MOVEMENT_DELTA);

  // Grow or shrink the active mesh; 7 and 8 exactly undo each other
  if (g_keyBuffer.isKeyDown (GLFW_KEY_7))
    mesh->scaleLocal (SCALE_FACTOR);
  else if (g_keyBuffer.isKeyDown (GLFW_KEY_8))
    mesh->scaleLocal (1.0f / SCALE_FACTOR);
}

/******************************************************************/

void
recordMouseButton (GLFWwindow* window, int button, int action, int modifiers)
{
  bool down = (action == GLFW_PRESS);
  if (button == GLFW_MOUSE_BUTTON_LEFT)
    g_mouseBuffer.setLeftButton (down);
  else if (button == GLFW_MOUSE_BUTTON_RIGHT)
    g_mouseBuffer.setRightButton (down);

  // Start measuring a drag from where the cursor is right now, so the camera
  //   doesn't jump if the cursor moved while no button was down.
  double x, y;
  glfwGetCursorPos (window, &x, &y);
  g_mouseBuffer.setPosition (x, y);
}

/******************************************************************/

void
recordMouseMovement (GLFWwindow* window, double x, double y)
{
  // Degrees of rotation per pixel the cursor moves.
  const float DEGREES_PER_PIXEL = 0.2f;

  // The buffer still holds the previous position, so compute the change
  //   before recording the new one.
  float deltaX = static_cast<float> (x - g_mouseBuffer.getX ());
  float deltaY = static_cast<float> (y - g_mouseBuffer.getY ());
  g_mouseBuffer.setPosition (x, y);

  if (g_mouseBuffer.getLeftButton ())
  {
    // Dragging right (positive deltaX) should turn right, which is a negative
    //   yaw.  Window Y grows downward, so dragging up (negative deltaY)
    //   should look up, which is a positive pitch.
    g_camera->yaw (-deltaX * DEGREES_PER_PIXEL);
    g_camera->pitch (-deltaY * DEGREES_PER_PIXEL);
  }
  if (g_mouseBuffer.getRightButton ())
  {
    // Only horizontal movement rolls; dragging right rolls clockwise.
    g_camera->roll (-deltaX * DEGREES_PER_PIXEL);
  }
}

/******************************************************************/

void
releaseGlResources ()
{
  // Delete OpenGL resources, particularly important if program will
  //   continue running
  delete g_scene;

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
