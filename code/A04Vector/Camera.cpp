/// \file Camera.cpp
/// \brief Implementation of the Camera class.
/// \author Calvin Becker
/// \version A03

// Needed for the vector-rotating version of glm::rotate.
#define GLM_ENABLE_EXPERIMENTAL

#include <glm/gtc/matrix_transform.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtx/rotate_vector.hpp>

#include "Camera.hpp"

namespace
{
    /// The direction the world (as opposed to the camera) considers to be up.
    const glm::vec3 WORLD_UP_DIRECTION (0.0f, 1.0f, 0.0f);
}

Camera::Camera (const glm::vec3& eyePosition, const glm::vec3& localBackDirection, float nearClipPlaneDistance, 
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
  m_localRightDirection = glm::cross (WORLD_UP_DIRECTION, m_localBackDirection);
  m_localUpDirection = glm::cross (m_localBackDirection, m_localRightDirection);
  // Perpendicular is not enough -- they must also all have length 1.
  m_localBackDirection = glm::normalize (m_localBackDirection);
  m_localRightDirection = glm::normalize (m_localRightDirection);
  m_localUpDirection = glm::normalize (m_localUpDirection);
  // The orientation is part of the pose, so the view matrix is out of date.
  m_viewMatrixIsStale = true;
}

void
Camera::setPosition (const glm::vec3& position)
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
  m_localBackDirection = glm::rotate (m_localBackDirection, radians, m_localUpDirection);
  m_localRightDirection = glm::rotate (m_localRightDirection, radians, m_localUpDirection);
  m_viewMatrixIsStale = true;
}

glm::mat4
Camera::getViewMatrix ()
{
  //Lazy update
  if (m_viewMatrixIsStale)
  {
    // atPosition just needs to be a point in front of the camera
    glm::vec3 atPosition =m_eyePosition - m_localBackDirection;
    m_viewMatrix = glm::lookAt (m_eyePosition, atPosition, m_localUpDirection);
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