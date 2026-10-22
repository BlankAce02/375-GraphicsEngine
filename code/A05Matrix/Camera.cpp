/// \file Camera.cpp
/// \brief Implementation of the Camera class.
/// \author Calvin Becker
/// \version A05

#include <glm/gtc/matrix_transform.hpp>
#include <glm/trigonometric.hpp>

#include "Camera.hpp"

namespace
{
    /// The direction the world (as opposed to the camera) considers to be up.
    const Vector3 WORLD_UP_DIRECTION (0.0f, 1.0f, 0.0f);

    /// \brief Converts a Vector3 to a glm::vec3, for calling GLM functions.
    /// \param[in] v The vector to convert.
    /// \return A glm::vec3 with the same components as v.
    glm::vec3
    toGlm (const Vector3& v)
    {
      return glm::vec3 (v.m_x, v.m_y, v.m_z);
    }
}

Camera::Camera (const Vector3& eyePosition, const Vector3& localBackDirection, float nearClipPlaneDistance,
        float farClipPlaneDistance, float aspectRatio, float verticalFieldOfViewDegrees)
       :m_eyePosition (eyePosition), m_orientation (), m_projectionMatrix (), m_viewMatrix(),
        m_originalEyePosition (eyePosition), m_originalBackDirection (localBackDirection),
        m_viewMatrixIsStale (true)
{
  calculateOrthonormalBasis (localBackDirection);
  setProjection (verticalFieldOfViewDegrees, aspectRatio, nearClipPlaneDistance, farClipPlaneDistance);
}

Camera::~Camera ()
{
  // The Camera owns no dynamically-allocated resources.
}

void
Camera::calculateOrthonormalBasis (const Vector3& localBackDirection)
{
  // The 2-vector constructor computes right = worldUp x back, and then
  //   orthonormalizing normalizes back, recomputes right = up x back, and
  //   recomputes up = back x right.  This fails only if back happens to be
  //   parallel to world up.
  m_orientation = Matrix3 (WORLD_UP_DIRECTION, localBackDirection, true);
  // The orientation is part of the pose, so the view matrix is out of date.
  m_viewMatrixIsStale = true;
}

void
Camera::setPosition (const Vector3& position)
{
  m_eyePosition = position;
  m_viewMatrixIsStale = true;
}

void
Camera::moveRight (float distance)
{
  setPosition(m_eyePosition + distance * m_orientation.getRight ());
}

void
Camera::moveUp (float distance)
{
  setPosition(m_eyePosition + distance * m_orientation.getUp ());
}

void
Camera::moveBack (float distance)
{
  setPosition(m_eyePosition + distance * m_orientation.getBack ());
}

void
Camera::rotateLocal (const Matrix3& localRotation)
{
  // m_orientation maps local coordinates to world coordinates, so applying a
  //   rotation on the right rotates around the camera's own axes rather than
  //   the world's.  E.g., with a Y rotation, the new right column becomes
  //   cos * right - sin * back, while up is left alone.
  m_orientation *= localRotation;
  // Repeated multiplication slowly accumulates rounding error, so keep the
  //   basis from drifting away from orthonormal.
  m_orientation.orthonormalize ();
  m_viewMatrixIsStale = true;
}

void
Camera::yaw (float degrees)
{
  // Yawing spins the camera about its own up vector.
  Matrix3 rotation;
  rotation.setToRotationY (degrees);
  rotateLocal (rotation);
}

void
Camera::pitch (float degrees)
{
  // Pitching spins the camera about its own right vector; a positive angle
  //   tips the forward direction toward up.
  Matrix3 rotation;
  rotation.setToRotationX (degrees);
  rotateLocal (rotation);
}

void
Camera::roll (float degrees)
{
  // Rolling spins the camera about its own back vector.
  Matrix3 rotation;
  rotation.setToRotationZ (degrees);
  rotateLocal (rotation);
}

glm::mat4
Camera::getViewMatrix ()
{
  //Lazy update
  if (m_viewMatrixIsStale)
  {
    // atPosition just needs to be a point in front of the camera
    Vector3 atPosition = m_eyePosition + m_orientation.getForward ();
    m_viewMatrix = glm::lookAt (toGlm (m_eyePosition), toGlm (atPosition), toGlm (m_orientation.getUp ()));
    m_viewMatrixIsStale = false;
  }
  return m_viewMatrix;
}

void
Camera::setProjection (float verticalFovDegrees, float aspectRatio, float nearZ, float farZ)
{
  m_projectionMatrix = glm::perspective (glm::radians(verticalFovDegrees), aspectRatio, nearZ, farZ);
}

glm::mat4
Camera::getProjectionMatrix ()
{
  return m_projectionMatrix;
}

void
Camera::resetPose ()
{
  setPosition (m_originalEyePosition);
  calculateOrthonormalBasis (m_originalBackDirection);
}
