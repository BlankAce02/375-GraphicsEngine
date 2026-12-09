/// \file Main.cpp
/// \brief Declaration of main function, helper functions, and helper classes.
/// \author Gary M. Zopetti, Chad Hogg, Calvin Becker
/// \version A09
///
/// This is a fairly simple program that uses OpenGL 3.3 to draw a scene.  It
///   allows the camera to be moved with the keyboard and turned with the
///   mouse, and allows the active mesh to be moved, turned, and scaled with
///   the keyboard.  The projection can be switched with the keyboard and
///   zoomed with the mouse wheel.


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

// For std::clamp
#include <algorithm>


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

/// \brief The vertical field of view (in degrees) used for the symmetric
///   perspective projection.  Scrolling the mouse wheel changes it.
double g_verticalFovDegrees = 50.0;

/// \brief The window's width divided by its height, used for the symmetric
///   perspective projection.  Resizing the window changes it.
double g_aspectRatio = 4.0 / 3.0;

/// \brief The distance to the near clip plane of the symmetric perspective
///   projection.
const double SYMMETRIC_NEAR_Z = 0.01;

/// \brief The distance to the far clip plane of the symmetric perspective
///   projection.
const double SYMMETRIC_FAR_Z = 40.0;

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

/// \brief Zooms the camera when the mouse wheel is scrolled.  This should be
///   set as a callback.
/// \param[in] window The GLFWwindow the input came from.
/// \param[in] xOffset How far the wheel scrolled horizontally (ignored).
/// \param[in] yOffset How far the wheel scrolled vertically; positive is up.
void
recordScroll (GLFWwindow* window, double xOffset, double yOffset);

/// \brief Switches the camera to a symmetric perspective projection using
///   the current field of view and aspect ratio.
void
useSymmetricPerspective ();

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
  glfwSetScrollCallback (window, recordScroll);
  glfwSetFramebufferSizeCallback (window, resetViewport);

  // Specify background color
  g_context->clearColor (0.53f, 0.81f, 0.92f, 1.0f);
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

  // A minimized window has a height of 0; there is nothing to show then, and
  //   dividing by it would ruin the aspect ratio.
  if (width <= 0 || height <= 0)
    return;
  // Match the projection's shape to the window's so nothing is stretched.
  g_aspectRatio = static_cast<double> (width) / height;
  // The camera might not exist yet if this is called during start-up.
  if (g_camera != nullptr)
    useSymmetricPerspective ();
}

/******************************************************************/

void
initScene ()
{
  // Every detail of the scene is now in MyScene
  g_scene = new MyScene (g_context, g_shaderProgramColors,
			 g_shaderProgramNormals);
}

/******************************************************************/

void
initShaders ()
{
  // Create shader programs, which consist of linked shaders.
  // No need to use the program until we draw or set uniform variables.
  g_shaderProgramColors = new ShaderProgram (g_context);
  g_shaderProgramColors->createVertexShader ("Vec3.vert");
  g_shaderProgramColors->createFragmentShader ("Vec3.frag");
  g_shaderProgramColors->link ();
  g_shaderProgramNormals = new ShaderProgram (g_context);
  // Phong shading: lighting is calculated for every fragment.  To compare
  //   with Gouraud shading (lighting only at the vertices), use these instead:
  //     g_shaderProgramNormals->createVertexShader ("Gouraud.vert");
  //     g_shaderProgramNormals->createFragmentShader ("Vec3.frag");
  g_shaderProgramNormals->createVertexShader ("Phong.vert");
  g_shaderProgramNormals->createFragmentShader ("Phong.frag");
  g_shaderProgramNormals->link ();
}

/******************************************************************/

void
initCamera ()
{
  // Define the camera's pose.  Looking down the negative Z axis means that
  //   the direction the camera considers to be back is the positive Z axis.
  Vector3 eyePosition (0.0f, 0.0f, 12.0f);
  Vector3 localBackDirection (0.0f, 0.0f, 1.0f);
  // Start with a symmetric perspective projection.  The window was created
  //   before the camera, so its real size is known.
  int width, height;
  glfwGetFramebufferSize (glfwGetCurrentContext (), &width, &height);
  if (width > 0 && height > 0)
    g_aspectRatio = static_cast<double> (width) / height;
  g_camera = new Camera (eyePosition, localBackDirection, SYMMETRIC_NEAR_Z, SYMMETRIC_FAR_Z,
                         g_aspectRatio, g_verticalFovDegrees);
}

/******************************************************************/

void
useSymmetricPerspective ()
{
  g_camera->setProjectionSymmetricPerspective (g_verticalFovDegrees, g_aspectRatio,
                                               SYMMETRIC_NEAR_Z, SYMMETRIC_FAR_Z);
}

/******************************************************************/

void
updateScene (double time)
{
  // MyScene animates the avatar (see MyScene::update).
  static_cast<MyScene*> (g_scene)->update (time);
}

/******************************************************************/

void
drawScene (GLFWwindow* window)
{
  g_context->clear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  // The Scene knows about every object in the world, so it does the iterating
  g_scene->draw (g_camera->getViewMatrix (), g_camera->getProjectionMatrix ());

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

  // Switch projections once per press.
  if (key == GLFW_KEY_P && action == GLFW_PRESS)
  {
    useSymmetricPerspective ();
    return;
  }
  if (key == GLFW_KEY_LEFT_BRACKET && action == GLFW_PRESS)
  {
    g_camera->setProjectionAsymmetricPerspective (-7.0, 5.0, -5.0, 3.0, 5.0, 40.0);
    return;
  }
  if (key == GLFW_KEY_O && action == GLFW_PRESS)
  {
    g_camera->setProjectionOrthographic (-20.0, 20.0, -15.0, 15.0, 0.01, 40.0);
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
recordScroll (GLFWwindow* window, double xOffset, double yOffset)
{
  // Degrees the field of view changes per notch of the wheel.
  const double DEGREES_PER_SCROLL = 2.0;
  const double MIN_FOV_DEGREES = 1.0;
  const double MAX_FOV_DEGREES = 120.0;

  // Horizontal scrolling is ignored.
  if (yOffset == 0.0)
    return;

  // Scrolling up (positive) narrows the view, which zooms in.
  g_verticalFovDegrees = std::clamp (g_verticalFovDegrees - yOffset * DEGREES_PER_SCROLL,
                                     MIN_FOV_DEGREES, MAX_FOV_DEGREES);
  // Zooming only makes sense for a symmetric perspective, so switch to it.
  useSymmetricPerspective ();
}

/******************************************************************/

void
releaseGlResources ()
{
  // Delete OpenGL resources, particularly important if program will
  //   continue running
  delete g_scene;

  delete g_camera;
  delete g_shaderProgramColors;
  delete g_shaderProgramNormals;
  delete g_context;
}

/******************************************************************/

void
outputGlfwError (int error, const char* description)
{
  fprintf (stderr, "GLFW error: %s, code %d\n", description, error);
}

/******************************************************************/
