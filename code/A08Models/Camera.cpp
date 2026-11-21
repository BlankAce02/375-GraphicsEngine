/// \file Camera.cpp
/// \brief Implementation of the Camera class.
/// \author Calvin Becker
/// \version A07

#include "Camera.hpp"

namespace
{
    /// The direction the world (as opposed to the camera) considers to be up.
    const Vector3 WORLD_UP_DIRECTION (0.0f, 1.0f, 0.0f);
}

Camera::Camera (const Vector3& eyePosition, const Vector3& localBackDirection, float nearClipPlaneDistance,
        float farClipPlaneDistance, float aspectRatio, float verticalFieldOfViewDegrees)
       :m_world (), m_projectionMatrix (), m_viewMatrix (),
        m_originalEyePosition (eyePosition), m_originalBackDirection (localBackDirection),
        m_viewMatrixIsStale (true)
{
  setPosition (eyePosition);
  calculateOrthonormalBasis (localBackDirection);
  setProjectionSymmetricPerspective (verticalFieldOfViewDegrees, aspectRatio, nearClipPlaneDistance, farClipPlaneDistance);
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
  m_world.setOrientation (Matrix3 (WORLD_UP_DIRECTION, localBackDirection, true));
  // The orientation is part of the pose, so the view matrix is out of date.
  m_viewMatrixIsStale = true;
}

void
Camera::setPosition (const Vector3& position)
{
  m_world.setPosition (position);
  m_viewMatrixIsStale = true;
}

void
Camera::moveRight (float distance)
{
  m_world.moveRight (distance);
  m_viewMatrixIsStale = true;
}

void
Camera::moveUp (float distance)
{
  m_world.moveUp (distance);
  m_viewMatrixIsStale = true;
}

void
Camera::moveBack (float distance)
{
  m_world.moveBack (distance);
  m_viewMatrixIsStale = true;
}

void
Camera::finishRotation ()
{
  // Repeated rotations slowly accumulate rounding error, so snap the basis
  //   back to a true rotation.  (The camera is never scaled or sheared, so
  //   this loses nothing.)
  m_world.orthonormalize ();
  m_viewMatrixIsStale = true;
}

void
Camera::yaw (float degrees)
{
  // Yawing spins the camera about its own up vector.
  m_world.yaw (degrees);
  finishRotation ();
}

void
Camera::pitch (float degrees)
{
  // Pitching spins the camera about its own right vector; a positive angle
  //   tips the forward direction toward up.
  m_world.pitch (degrees);
  finishRotation ();
}

void
Camera::roll (float degrees)
{
  // Rolling spins the camera about its own back vector.
  m_world.roll (degrees);
  finishRotation ();
}

Transform
Camera::getViewMatrix ()
{
  // Lazy update
  if (m_viewMatrixIsStale)
  {
    // The world matrix takes camera coordinates to world coordinates; the
    //   view matrix goes the other way, so it is the inverse.  The world
    //   matrix is a pure rotation plus a translation, so invertRt works.
    m_viewMatrix = m_world;
    m_viewMatrix.invertRt ();
    m_viewMatrixIsStale = false;
  }
  return m_viewMatrix;
}

void
Camera::setProjectionSymmetricPerspective (double verticalFovDegrees, double aspectRatio,
                                           double nearZ, double farZ)
{
  m_projectionMatrix.setToPerspectiveProjection (verticalFovDegrees, aspectRatio, nearZ, farZ);
}

void
Camera::setProjectionAsymmetricPerspective (double left, double right, double bottom, double top,
                                            double nearPlaneZ, double farPlaneZ)
{
  m_projectionMatrix.setToPerspectiveProjection (left, right, bottom, top, nearPlaneZ, farPlaneZ);
}

void
Camera::setProjectionOrthographic (double left, double right, double bottom, double top,
                                   double nearPlaneZ, double farPlaneZ)
{
  m_projectionMatrix.setToOrthographicProjection (left, right, bottom, top, nearPlaneZ, farPlaneZ);
}

Matrix4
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
