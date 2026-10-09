/// \file Camera.cpp
/// \brief Implementation of the Camera class.
/// \author Calvin Becker
/// \version A04

// Needed for the vector-rotating version of glm::rotate.
#define GLM_ENABLE_EXPERIMENTAL

#include <glm/gtc/matrix_transform.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtx/rotate_vector.hpp>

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

    /// \brief Converts a glm::vec3 to a Vector3, for results of GLM functions.
    /// \param[in] v The vector to convert.
    /// \return A Vector3 with the same components as v.
    Vector3
    fromGlm (const glm::vec3& v)
    {
      return Vector3 (v.x, v.y, v.z);
    }
}

Camera::Camera (const Vector3& eyePosition, const Vector3& localBackDirection, float nearClipPlaneDistance, 
        float farClipPlaneDistance, float aspectRatio, float verticalFieldOfViewDegrees)
       :m_eyePosition (eyePosition), m_localBackDirection (localBackDirection), m_localRightDirection (),
        m_localUpDirection (), m_projectionMatrix (), m_viewMatrix(), m_originalEyePosition (eyePosition),
        m_originalBackDirection (localBackDirection), m_viewMatrixIsStale (true)
{
  calculateOrthonormalBasis();
  setProjection (verticalFieldOfViewDegrees, aspectRatio, nearClipPlaneDistance, farClipPlaneDistance);
}

Camera::~Camera ()
{
  // The Camera owns no dynamically-allocated resources.
}

void
Camera::calculateOrthonormalBasis ()
{
  // The cross product of any two vectors is perpendicular to both of them, so
  //   two cross products are enough to build a mutually perpendicular set.
  //   This fails only if local back happens to be parallel to world up.
  m_localRightDirection = WORLD_UP_DIRECTION.cross (m_localBackDirection);
  m_localUpDirection = m_localBackDirection.cross (m_localRightDirection);
  // Perpendicular is not enough -- they must also all have length 1.
  m_localBackDirection.normalize ();
  m_localRightDirection.normalize ();
  m_localUpDirection.normalize ();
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
  setPosition(m_eyePosition + distance * m_localRightDirection);
}

void
Camera::moveUp (float distance)
{
  setPosition(m_eyePosition + distance * m_localUpDirection);
}

void
Camera::moveBack (float distance)
{
  setPosition(m_eyePosition + distance * m_localBackDirection);
}

void
Camera::yaw (float degrees)
{
  float radians = glm::radians (degrees);
  // Yawing spins the camera about its own up vector, so up is unchanged and the other two vectors rotate around it.
  glm::vec3 up = toGlm (m_localUpDirection);
  m_localBackDirection = fromGlm (glm::rotate (toGlm (m_localBackDirection), radians, up));
  m_localRightDirection = fromGlm (glm::rotate (toGlm (m_localRightDirection), radians, up));
  m_viewMatrixIsStale = true;
}

glm::mat4
Camera::getViewMatrix ()
{
  //Lazy update
  if (m_viewMatrixIsStale)
  {
    // atPosition just needs to be a point in front of the camera
    Vector3 atPosition = m_eyePosition - m_localBackDirection;
    m_viewMatrix = glm::lookAt (toGlm (m_eyePosition), toGlm (atPosition), toGlm (m_localUpDirection));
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
  m_localBackDirection = m_originalBackDirection;
  calculateOrthonormalBasis ();
}