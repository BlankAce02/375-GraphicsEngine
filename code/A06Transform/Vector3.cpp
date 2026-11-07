/// \file Vector3.cpp
/// \brief Implementation of the Vector3 class and associated global functions.
/// \author Calvin Becker
/// \version A04

#include <algorithm>
#include <cmath>
#include <iomanip>

#include "Vector3.hpp"

Vector3::Vector3 ()
  : Vector3 (0.0f)
{
}

Vector3::Vector3 (float xyz)
  : Vector3 (xyz, xyz, xyz)
{
}

Vector3::Vector3 (float x, float y, float z)
  : m_x (x), m_y (y), m_z (z)
{
}

void
Vector3::set (float xyz)
{
  set (xyz, xyz, xyz);
}

void
Vector3::set (float x, float y, float z)
{
  m_x = x;
  m_y = y;
  m_z = z;
}

void
Vector3::negate ()
{
  m_x = -m_x;
  m_y = -m_y;
  m_z = -m_z;
}

float
Vector3::dot (const Vector3& v) const
{
  return m_x * v.m_x + m_y * v.m_y + m_z * v.m_z;
}

float
Vector3::angleBetween (const Vector3& v) const
{
  float cosine = dot (v) / (length () * v.length ());
  // Rounding error can push the cosine of (anti)parallel vectors just outside
  //   [-1, 1], where acos would return NaN.
  return std::acos (std::clamp (cosine, -1.0f, 1.0f));
}

Vector3
Vector3::cross (const Vector3& v) const
{
  return Vector3 (m_y * v.m_z - m_z * v.m_y,
                  m_z * v.m_x - m_x * v.m_z,
                  m_x * v.m_y - m_y * v.m_x);
}

float
Vector3::length () const
{
  return std::sqrt (dot (*this));
}

void
Vector3::normalize ()
{
  *this /= length ();
}

Vector3&
Vector3::operator+= (const Vector3& v)
{
  m_x += v.m_x;
  m_y += v.m_y;
  m_z += v.m_z;
  return *this;
}

Vector3&
Vector3::operator-= (const Vector3& v)
{
  m_x -= v.m_x;
  m_y -= v.m_y;
  m_z -= v.m_z;
  return *this;
}

Vector3&
Vector3::operator*= (float s)
{
  m_x *= s;
  m_y *= s;
  m_z *= s;
  return *this;
}

Vector3&
Vector3::operator/= (float s)
{
  m_x /= s;
  m_y /= s;
  m_z /= s;
  return *this;
}

Vector3
operator+ (const Vector3& v1, const Vector3& v2)
{
  Vector3 result (v1);
  result += v2;
  return result;
}

Vector3
operator- (const Vector3& v1, const Vector3& v2)
{
  Vector3 result (v1);
  result -= v2;
  return result;
}

Vector3
operator- (const Vector3& v)
{
  Vector3 result (v);
  result *= -1.0f;
  return result;
}

Vector3
operator* (float s, const Vector3& v)
{
  Vector3 result (v);
  result *= s;
  return result;
}

Vector3
operator* (const Vector3& v, float s)
{
  Vector3 result (v);
  result *= s;
  return result;
}

Vector3
operator/ (const Vector3& v, float s)
{
  Vector3 result (v);
  result /= s;
  return result;
}

std::ostream&
operator<< (std::ostream& out, const Vector3& v)
{
  out << std::fixed
      << std::setw (10) << std::setprecision (2) << v.m_x
      << std::setw (10) << std::setprecision (2) << v.m_y
      << std::setw (10) << std::setprecision (2) << v.m_z;
  return out;
}

bool
operator== (const Vector3& v1, const Vector3& v2)
{
  const float EPSILON = 0.00001f;
  return std::fabs (v1.m_x - v2.m_x) < EPSILON
    && std::fabs (v1.m_y - v2.m_y) < EPSILON
    && std::fabs (v1.m_z - v2.m_z) < EPSILON;
}
