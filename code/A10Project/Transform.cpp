/// \file Transform.cpp
/// \brief Definitions of Transform class member and associated global functions.
///
/// I have written the functions that are just bookkeeping for you.  Write
///   definitions of the remaining functions declared in Transform.hpp
///   (including operator*) at the bottom of this file.
/// \author Chad Hogg & Calvin Becker
/// \version A07

#include <iomanip>

#include "Transform.hpp"

Transform::Transform ()
  : m_rotScale (), m_position ()
{
}

Transform::Transform(const Matrix3& orientation, const Vector3& position)
  : m_rotScale (orientation), m_position (position)
{
}

void
Transform::orthonormalize ()
{
  m_rotScale.orthonormalize ();
}

void
Transform::reset ()
{
  m_rotScale.setToIdentity ();
  m_position.set (0.0f);
}

Matrix4
Transform::getTransform () const
{
  const Vector3& right = m_rotScale.getRight ();
  const Vector3& up = m_rotScale.getUp ();
  const Vector3& back = m_rotScale.getBack ();
  // The direction columns get a w of 0 and the position gets a w of 1, which
  //   makes the bottom row [ 0 0 0 1 ].
  return Matrix4 (Vector4 (right.m_x, right.m_y, right.m_z, 0.0f),
		  Vector4 (up.m_x, up.m_y, up.m_z, 0.0f),
		  Vector4 (back.m_x, back.m_y, back.m_z, 0.0f),
		  Vector4 (m_position.m_x, m_position.m_y, m_position.m_z, 1.0f));
}

Vector3
Transform::getPosition () const
{
  return m_position;
}

void
Transform::setPosition (const Vector3& position)
{
  m_position = position;
}

void
Transform::setPosition (float x, float y, float z)
{
  m_position.m_x = x;
  m_position.m_y = y;
  m_position.m_z = z;
}

Vector3
Transform::getRight () const
{
  return m_rotScale.getRight ();
}

Vector3
Transform::getUp () const
{
  return m_rotScale.getUp ();
}

Vector3
Transform::getBack () const
{
  return m_rotScale.getBack ();
}

Matrix3
Transform::getOrientation () const
{
  return m_rotScale;
}

void
Transform::setOrientation (const Matrix3 & orientation)
{
  m_rotScale = orientation;
}

void
Transform::setOrientation (const Vector3& right, const Vector3& up,
			   const Vector3& back)
{
  m_rotScale.setRight (right);
  m_rotScale.setUp (up);
  m_rotScale.setBack (back);
}

std::ostream&
operator<< (std::ostream& out, const Transform& t)
{
  Vector3 right = t.getRight ();
  Vector3 up = t.getUp ();
  Vector3 back = t.getBack ();
  Vector3 pos = t.getPosition ();
  out << std::fixed;
  out << std::setprecision(2) << std::setw(10) << right.m_x << std::setw(10) << up.m_x << std::setw(10) << back.m_x << std::setw(10) << pos.m_x << std::endl;
  out << std::setprecision(2) << std::setw(10) << right.m_y << std::setw(10) << up.m_y << std::setw(10) << back.m_y << std::setw(10) << pos.m_y << std::endl;
  out << std::setprecision(2) << std::setw(10) << right.m_z << std::setw(10) << up.m_z << std::setw(10) << back.m_z << std::setw(10) << pos.m_z << std::endl;
  out << std::setprecision(2) << std::setw(10) << 0.0f << std::setw(10) << 0.0f << std::setw(10) << 0.0f << std::setw(10) << 1.0f << std::endl;
  return out;
}

bool
operator== (const Transform& t1, const Transform& t2)
{
  return t1.getPosition () == t2.getPosition () &&
    t1.getRight () == t2.getRight () &&
    t1.getUp () == t2.getUp () &&
    t1.getBack () == t2.getBack ();
}

// Write your definitions of the remaining functions below this line.

void
Transform::moveRight (float distance)
{
  moveLocal (distance, Vector3 (1.0f, 0.0f, 0.0f));
}

void
Transform::moveUp (float distance)
{
  moveLocal (distance, Vector3 (0.0f, 1.0f, 0.0f));
}

void
Transform::moveBack (float distance)
{
  moveLocal (distance, Vector3 (0.0f, 0.0f, 1.0f));
}

void
Transform::moveLocal (float distance, const Vector3& localDirection)
{
  // The orientation matrix converts a local direction into a world direction,
  //   which is what the position (stored in world coordinates) needs.
  m_position += distance * (m_rotScale * localDirection);
}

void
Transform::moveWorld (float distance, const Vector3& worldDirection)
{
  // Already in world coordinates, so no conversion is needed.
  m_position += distance * worldDirection;
}

void
Transform::pitch (float angleDegrees)
{
  Matrix3 rotation;
  rotation.setToRotationX (angleDegrees);
  // Multiplying on the right applies the rotation first (in local space).
  m_rotScale *= rotation;
}

void
Transform::yaw (float angleDegrees)
{
  Matrix3 rotation;
  rotation.setToRotationY (angleDegrees);
  m_rotScale *= rotation;
}

void
Transform::roll (float angleDegrees)
{
  Matrix3 rotation;
  rotation.setToRotationZ (angleDegrees);
  m_rotScale *= rotation;
}

void
Transform::rotateLocal (float angleDegrees, const Vector3& axis)
{
  Matrix3 rotation;
  rotation.setFromAngleAxis (angleDegrees, axis);
  m_rotScale *= rotation;
}

void
Transform::alignWithWorldY ()
{
  const Vector3 up (0.0f, 1.0f, 0.0f);
  // Keep the yaw by flattening the back vector into the XZ plane.
  Vector3 back = getBack ();
  back.m_y = 0.0f;
  // If back was pointing straight up or down there is nothing left to keep.
  if (back.length () < 0.00001f)
  {
    back.set (0.0f, 0.0f, 1.0f);
  }
  back.normalize ();
  Vector3 right = up.cross (back);
  right.normalize ();
  setOrientation (right, up, back);
}

void
Transform::rotateWorld (float angleDegrees, const Vector3& axis)
{
  Matrix3 rotation;
  rotation.setFromAngleAxis (angleDegrees, axis);
  // Multiplying on the left applies the rotation last (in world space).  The
  //   position is in world space too, so it orbits around the origin.
  m_rotScale = rotation * m_rotScale;
  m_position = rotation * m_position;
}

void
Transform::scaleLocal (float scale)
{
  scaleLocal (scale, scale, scale);
}

void
Transform::scaleLocal (float scaleX, float scaleY, float scaleZ)
{
  Matrix3 scaling;
  scaling.setToScale (scaleX, scaleY, scaleZ);
  m_rotScale *= scaling;
}

void
Transform::scaleWorld (float scale)
{
  scaleWorld (scale, scale, scale);
}

void
Transform::scaleWorld (float scaleX, float scaleY, float scaleZ)
{
  Matrix3 scaling;
  scaling.setToScale (scaleX, scaleY, scaleZ);
  m_rotScale = scaling * m_rotScale;
  m_position = scaling * m_position;
}

void
Transform::shearLocalXByYz (float shearY, float shearZ)
{
  Matrix3 shear;
  shear.setToShearXByYz (shearY, shearZ);
  m_rotScale *= shear;
}

void
Transform::shearLocalYByXz (float shearX, float shearZ)
{
  Matrix3 shear;
  shear.setToShearYByXz (shearX, shearZ);
  m_rotScale *= shear;
}

void
Transform::shearLocalZByXy (float shearX, float shearY)
{
  Matrix3 shear;
  shear.setToShearZByXy (shearX, shearY);
  m_rotScale *= shear;
}

void
Transform::invertRt ()
{
  // The inverse of [R | p] is [R^T | -(R^T * p)].
  m_rotScale.invertRotation ();
  m_position = -(m_rotScale * m_position);
}

void
Transform::combine (const Transform& t)
{
  // [R1 | p1] * [R2 | p2] = [R1 * R2 | R1 * p2 + p1].  The position must be
  //   computed first, while m_rotScale still holds R1.
  m_position = m_rotScale * t.m_position + m_position;
  m_rotScale *= t.m_rotScale;
}

Transform
operator* (const Transform& t1, const Transform& t2)
{
  Transform result (t1);
  result.combine (t2);
  return result;
}
