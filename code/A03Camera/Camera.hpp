/// \file Camera.hpp
/// \brief Declaration of Camera class and any associated global functions.
/// \author Chad Hogg
/// \version A03

#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>

#include "OpenGLContext.hpp"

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
  /// \post The camera's pose has been set and a projection matrix generated.
  /// \post The three orientation vectors are orthonormal with each other.
  /// \post All of the parameters have been copied into their respective data
  ///   members, and the local right and up have been calculated to be
  ///   orthonormal to the local back.
  Camera (const glm::vec3& eyePosition, const glm::vec3& localBackDirection,
	  float nearClipPlaneDistance, float farClipPlaneDistance,
	  float aspectRatio, float verticalFieldOfViewDegrees);

  /// \brief Destructs a Camera.
  ~Camera ();
  
  /// \brief Sets the position (eye point) of the camera.
  /// \param[in] position The new position of the camera.
  /// \post The camera's location has been changed.
  void
  setPosition (const glm::vec3& position);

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

  /// \brief Gets the view matrix, recalculating it only if necessary.
  /// \return A view matrix based on the camera's location and axis vectors.
  glm::mat4
  getViewMatrix ();

  /// \brief Recreates the projection matrix.
  /// \param[in] verticalFovDegrees The viewing angle.
  /// \param[in] aspectRatio The width / height.
  /// \param[in] nearZ The distance to closest visible objects.
  /// \param[in] farZ The distance to furthest visible objects.
  void
  setProjection (float verticalFovDegrees, float aspectRatio,
		 float nearZ, float farZ); 

  /// \brief Gets the projection matrix.
  /// \return The projection matrix.
  glm::mat4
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
  
  /// \brief Recomputes the local right and up vectors so that all three
  ///   orientation vectors are orthonormal to each other.
  /// \pre The local back vector has been set to a non-zero vector that is not
  ///   parallel to the world up vector.
  /// \post The three orientation vectors have length 1 and are mutually
  ///   perpendicular.
  /// \post The view matrix has been marked as out of date.
  void
  calculateOrthonormalBasis ();

  /// The location of the camera.
  glm::vec3 m_eyePosition;
  /// A vector pointing back from the camera.
  glm::vec3 m_localBackDirection;
  /// A vector pointing right from the camera.
  glm::vec3 m_localRightDirection;
  /// A vector pointing up from the camera.
  glm::vec3 m_localUpDirection;

  /// The projection matrix.
  glm::mat4 m_projectionMatrix;
  /// The view matrix.
  glm::mat4 m_viewMatrix;

  /// The location the camera was constructed with, needed by resetPose.
  glm::vec3 m_originalEyePosition;
  /// The back vector the camera was constructed with, needed by resetPose.
  glm::vec3 m_originalBackDirection;

  /// Whether or not the pose has changed since the view matrix was built.
  ///   When true, the view matrix must be rebuilt before it is used again.
  bool m_viewMatrixIsStale;
};

#endif//CAMERA_HPP
