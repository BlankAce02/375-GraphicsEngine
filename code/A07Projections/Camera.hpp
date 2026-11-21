/// \file Camera.hpp
/// \brief Declaration of Camera class and any associated global functions.
/// \author Chad Hogg & Calvin Becker
/// \version A07

#ifndef CAMERA_HPP
#define CAMERA_HPP

#include "OpenGLContext.hpp"
#include "Matrix3.hpp"
#include "Matrix4.hpp"
#include "Transform.hpp"
#include "Vector3.hpp"

/// \brief An eye that is viewing the scene.
class Camera
{
public:

  /// \brief Constructs a new Camera.
  ///
  /// \param eyePosition The location (in world coordinates) where the camera
  ///   is located.
  /// \param localBackDirection A vector pointing backwards from the camera.
  /// \param nearClipPlaneDistance The distance to the closest things the
  ///   camera can "see".
  /// \param farClipPlaneDistance The distance to the farthest things the
  ///   camera can "see".
  /// \param aspectRatio The window's width divided by height.
  /// \param verticalFieldOfViewDegrees The angle determining how much the
  ///   camera "sees".
  /// \post The camera's pose has been set and a symmetric perspective
  ///   projection matrix generated.
  /// \post The three orientation vectors are orthonormal with each other.
  /// \post The local right and up have been calculated to be orthonormal to
  ///   the local back.
  Camera (const Vector3& eyePosition, const Vector3& localBackDirection,
	  float nearClipPlaneDistance, float farClipPlaneDistance,
	  float aspectRatio, float verticalFieldOfViewDegrees);

  /// \brief Destructs a Camera.
  ~Camera ();
  
  /// \brief Sets the position (eye point) of the camera.
  /// \param[in] position The new position of the camera.
  /// \post The camera's location has been changed.
  void
  setPosition (const Vector3& position);

  /// \brief Moves the position (eye point) of the camera right or left.
  /// \param[in] distance How far to move along the right vector.
  /// \post The camera's location has been changed.
  void
  moveRight (float distance);

  /// \brief Moves the position (eye point) of the camera up or down.
  /// \param[in] distance How far to move along the up vector.
  /// \post The camera's location has been changed.
  void
  moveUp (float distance);

  /// \brief Moves the position (eye point) of the camera back or forward.
  /// \param[in] distance How far to move along the back vector.
  /// \post The camera's location has been changed.
  void
  moveBack (float distance);

  /// \brief Rotates the camera counterclockwise around the up vector.
  /// \param[in] degrees How far to rotate.
  /// \post The camera's orientation has been changed.
  void
  yaw (float degrees);

  /// \brief Rotates the camera counterclockwise around the right vector.
  /// \param[in] degrees How far to rotate.
  /// \post The camera's orientation has changed.
  void
  pitch (float degrees);

  /// \brief Rotates the camera counterclockwise around the back vector.
  /// \param[in] degrees How far to rotate.
  /// \post The camera's orientation has changed.
  void
  roll (float degrees);

  /// \brief Gets the view matrix, recalculating it only if necessary.
  /// \return A view matrix based on the camera's location and axis vectors:
  ///   the inverse of the camera's world matrix.
  Transform
  getViewMatrix ();

  /// \brief Switches to a symmetric perspective projection.
  /// \param[in] verticalFovDegrees The viewing angle.
  /// \param[in] aspectRatio The width / height.
  /// \param[in] nearZ The distance to closest visible objects.
  /// \param[in] farZ The distance to furthest visible objects.
  /// \post The projection matrix has been rebuilt from the parameters.
  void
  setProjectionSymmetricPerspective (double verticalFovDegrees,
				     double aspectRatio,
				     double nearZ, double farZ);

  /// \brief Switches to an asymmetric perspective projection.
  /// \param[in] left The x-value of the left side of the near plane.
  /// \param[in] right The x-value of the right side of the near plane.
  /// \param[in] bottom The y-value of the bottom of the near plane.
  /// \param[in] top The y-value of the top of the near plane.
  /// \param[in] nearPlaneZ The distance to closest visible objects.
  /// \param[in] farPlaneZ The distance to furthest visible objects.
  /// \post The projection matrix has been rebuilt from the parameters.
  void
  setProjectionAsymmetricPerspective (double left, double right,
				      double bottom, double top,
				      double nearPlaneZ, double farPlaneZ);

  /// \brief Switches to an orthographic projection.
  /// \param[in] left The x-value of the left plane.
  /// \param[in] right The x-value of the right plane.
  /// \param[in] bottom The y-value of the bottom plane.
  /// \param[in] top The y-value of the top plane.
  /// \param[in] nearPlaneZ The distance to closest visible objects.
  /// \param[in] farPlaneZ The distance to furthest visible objects.
  /// \post The projection matrix has been rebuilt from the parameters.
  void
  setProjectionOrthographic (double left, double right,
			     double bottom, double top,
			     double nearPlaneZ, double farPlaneZ);

  /// \brief Gets the projection matrix.
  /// \return The projection matrix.
  Matrix4
  getProjectionMatrix ();

  /// \brief Resets the camera to its original pose.
  /// \post The position (eye point) is the same as what had been specified in
  ///   the constructor.
  /// \post The back vector is the same as what had been specified in the
  ///   constructor.
  /// \post The up and right vectors are computed as they had been in the
  ///   constructor.
  void
  resetPose ();

private:

  /// \brief Rebuilds the orientation so that right and up are orthonormal to
  ///   the given back vector, using the world up direction as a guide.
  /// \param[in] localBackDirection The direction the back vector should point.
  /// \pre localBackDirection is a non-zero vector that is not parallel to the
  ///   world up vector.
  /// \post The three orientation vectors have length 1 and are mutually
  ///   perpendicular.
  /// \post The view matrix has been marked as out of date.
  void
  calculateOrthonormalBasis (const Vector3& localBackDirection);

  /// \brief Cleans up after a rotation of the world matrix.
  /// \post The world matrix's orientation is orthonormal again, undoing any
  ///   floating-point drift, and the view matrix is out of date.
  void
  finishRotation ();

  /// Transforms from the camera's coordinate system to the world's: its
  ///   orientation holds the local right, up, and back vectors, and its
  ///   position is the eye point.
  Transform m_world;

  /// The projection matrix.
  Matrix4 m_projectionMatrix;
  /// The view matrix (the inverse of the world matrix).
  Transform m_viewMatrix;

  /// The location the camera was constructed with, needed by resetPose.
  Vector3 m_originalEyePosition;
  /// The back vector the camera was constructed with, needed by resetPose.
  Vector3 m_originalBackDirection;

  /// Whether or not the pose has changed since the view matrix was built.
  ///   When true, the view matrix must be rebuilt before it is used again.
  bool m_viewMatrixIsStale;
};

#endif//CAMERA_HPP
