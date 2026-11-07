/// \file Matrix3.cpp
/// \brief Implementation of the Matrix3 class and associated global functions.
/// \author Calvin Becker
/// \version A05

#include <cmath>
#include <iomanip>
#include <utility>

#include "Matrix3.hpp"

namespace
{
  /// \brief Converts an angle from degrees to radians.
  /// \param[in] degrees An angle in degrees.
  /// \return The same angle in radians.
  float
  toRadians (float degrees)
  {
    return degrees * static_cast<float> (M_PI) / 180.0f;
  }
}

Matrix3::Matrix3 ()
  : m_right (1.0f, 0.0f, 0.0f), m_up (0.0f, 1.0f, 0.0f),
    m_back (0.0f, 0.0f, 1.0f)
{
}

Matrix3::Matrix3 (float rx, float ry, float rz,
                  float ux, float uy, float uz,
                  float bx, float by, float bz)
  : m_right (rx, ry, rz), m_up (ux, uy, uz), m_back (bx, by, bz)
{
}

Matrix3::Matrix3 (const Vector3& right, const Vector3& up,
                  const Vector3& back)
  : m_right (right), m_up (up), m_back (back)
{
}

Matrix3::Matrix3 (const Vector3& up, const Vector3& back,
                  bool makeOrthonormal)
  : m_right (up.cross (back)), m_up (up), m_back (back)
{
  if (makeOrthonormal)
  {
    orthonormalize ();
  }
}

Matrix3::~Matrix3 ()
{
  // A Matrix3 owns no dynamically-allocated resources.
}

void
Matrix3::setToIdentity ()
{
  m_right.set (1.0f, 0.0f, 0.0f);
  m_up.set (0.0f, 1.0f, 0.0f);
  m_back.set (0.0f, 0.0f, 1.0f);
}

void
Matrix3::setToZero ()
{
  m_right.set (0.0f);
  m_up.set (0.0f);
  m_back.set (0.0f);
}

float*
Matrix3::data ()
{
  // The three Vector3 columns are laid out one after another, each holding
  //   exactly three floats, so the 9 elements are contiguous.
  return &m_right.m_x;
}

const float*
Matrix3::data () const
{
  return &m_right.m_x;
}

void
Matrix3::setRight (const Vector3& right)
{
  m_right = right;
}

Vector3
Matrix3::getRight () const
{
  return m_right;
}

void
Matrix3::setUp (const Vector3& up)
{
  m_up = up;
}

Vector3
Matrix3::getUp () const
{
  return m_up;
}

void
Matrix3::setBack (const Vector3& back)
{
  m_back = back;
}

Vector3
Matrix3::getBack () const
{
  return m_back;
}

void
Matrix3::setForward (const Vector3& forward)
{
  m_back = -forward;
}

Vector3
Matrix3::getForward () const
{
  return -m_back;
}

void
Matrix3::invertRotation ()
{
  // The columns of a rotation matrix are orthonormal, so its inverse is
  //   simply its transpose.
  transpose ();
}

void
Matrix3::invert ()
{
  // For a matrix with columns r, u, b, the rows of the inverse are
  //   (u x b), (b x r), and (r x u), each divided by the determinant
  //   r . (u x b).  Build those rows as columns, then transpose.
  Vector3 uCrossB = m_up.cross (m_back);
  Vector3 bCrossR = m_back.cross (m_right);
  Vector3 rCrossU = m_right.cross (m_up);
  float det = m_right.dot (uCrossB);
  m_right = uCrossB / det;
  m_up = bCrossR / det;
  m_back = rCrossU / det;
  transpose ();
}

float
Matrix3::determinant () const
{
  // The scalar triple product of the columns.
  return m_right.dot (m_up.cross (m_back));
}

void
Matrix3::transpose ()
{
  std::swap (m_right.m_y, m_up.m_x);
  std::swap (m_right.m_z, m_back.m_x);
  std::swap (m_up.m_z, m_back.m_y);
}

void
Matrix3::orthonormalize ()
{
  m_back.normalize ();
  m_right = m_up.cross (m_back);
  m_right.normalize ();
  m_up = m_back.cross (m_right);
  m_up.normalize ();
}

void
Matrix3::setToScale (float scale)
{
  setToScale (scale, scale, scale);
}

void
Matrix3::setToScale (float scaleX, float scaleY, float scaleZ)
{
  m_right.set (scaleX, 0.0f, 0.0f);
  m_up.set (0.0f, scaleY, 0.0f);
  m_back.set (0.0f, 0.0f, scaleZ);
}

void
Matrix3::setToShearXByYz (float shearY, float shearZ)
{
  // x' = x + shearY * y + shearZ * z, so the factors go in the first row.
  setToIdentity ();
  m_up.m_x = shearY;
  m_back.m_x = shearZ;
}

void
Matrix3::setToShearYByXz (float shearX, float shearZ)
{
  setToIdentity ();
  m_right.m_y = shearX;
  m_back.m_y = shearZ;
}

void
Matrix3::setToShearZByXy (float shearX, float shearY)
{
  setToIdentity ();
  m_right.m_z = shearX;
  m_up.m_z = shearY;
}

void
Matrix3::setToRotationX (float angleDegrees)
{
  float radians = toRadians (angleDegrees);
  float c = std::cos (radians);
  float s = std::sin (radians);
  m_right.set (1.0f, 0.0f, 0.0f);
  m_up.set (0.0f, c, s);
  m_back.set (0.0f, -s, c);
}

void
Matrix3::setToRotationY (float angleDegrees)
{
  float radians = toRadians (angleDegrees);
  float c = std::cos (radians);
  float s = std::sin (radians);
  m_right.set (c, 0.0f, -s);
  m_up.set (0.0f, 1.0f, 0.0f);
  m_back.set (s, 0.0f, c);
}

void
Matrix3::setToRotationZ (float angleDegrees)
{
  float radians = toRadians (angleDegrees);
  float c = std::cos (radians);
  float s = std::sin (radians);
  m_right.set (c, s, 0.0f);
  m_up.set (-s, c, 0.0f);
  m_back.set (0.0f, 0.0f, 1.0f);
}

void
Matrix3::setFromAngleAxis (float angleDegrees, const Vector3& axis)
{
  // Rodrigues' rotation formula:
  //   R = cos(t) I + (1 - cos(t)) a a^T + sin(t) [a]x
  Vector3 a (axis);
  a.normalize ();
  float radians = toRadians (angleDegrees);
  float c = std::cos (radians);
  float s = std::sin (radians);
  float oneMinusC = 1.0f - c;

  m_right.set (c + oneMinusC * a.m_x * a.m_x,
               oneMinusC * a.m_x * a.m_y + s * a.m_z,
               oneMinusC * a.m_x * a.m_z - s * a.m_y);
  m_up.set (oneMinusC * a.m_x * a.m_y - s * a.m_z,
            c + oneMinusC * a.m_y * a.m_y,
            oneMinusC * a.m_y * a.m_z + s * a.m_x);
  m_back.set (oneMinusC * a.m_x * a.m_z + s * a.m_y,
              oneMinusC * a.m_y * a.m_z - s * a.m_x,
              c + oneMinusC * a.m_z * a.m_z);
}

void
Matrix3::negate ()
{
  m_right.negate ();
  m_up.negate ();
  m_back.negate ();
}

Vector3
Matrix3::transform (const Vector3& v) const
{
  // M * v is a linear combination of M's columns.
  return v.m_x * m_right + v.m_y * m_up + v.m_z * m_back;
}

Matrix3&
Matrix3::operator+= (const Matrix3& m)
{
  m_right += m.m_right;
  m_up += m.m_up;
  m_back += m.m_back;
  return *this;
}

Matrix3&
Matrix3::operator-= (const Matrix3& m)
{
  m_right -= m.m_right;
  m_up -= m.m_up;
  m_back -= m.m_back;
  return *this;
}

Matrix3&
Matrix3::operator*= (float scalar)
{
  m_right *= scalar;
  m_up *= scalar;
  m_back *= scalar;
  return *this;
}

Matrix3&
Matrix3::operator*= (const Matrix3& m)
{
  // Column j of (this * m) is this * (column j of m).  Compute all three
  //   before assigning, since they all depend on the original columns
  //   (and m might even be *this).
  Vector3 right = transform (m.m_right);
  Vector3 up = transform (m.m_up);
  Vector3 back = transform (m.m_back);
  m_right = right;
  m_up = up;
  m_back = back;
  return *this;
}

Matrix3
operator+ (const Matrix3& m1, const Matrix3& m2)
{
  Matrix3 result (m1);
  result += m2;
  return result;
}

Matrix3
operator- (const Matrix3& m1, const Matrix3& m2)
{
  Matrix3 result (m1);
  result -= m2;
  return result;
}

Matrix3
operator- (const Matrix3& m)
{
  Matrix3 result (m);
  result.negate ();
  return result;
}

Matrix3
operator* (const Matrix3& m, float scalar)
{
  Matrix3 result (m);
  result *= scalar;
  return result;
}

Matrix3
operator* (float scalar, const Matrix3& m)
{
  Matrix3 result (m);
  result *= scalar;
  return result;
}

Matrix3
operator* (const Matrix3& m1, const Matrix3& m2)
{
  Matrix3 result (m1);
  result *= m2;
  return result;
}

Vector3
operator* (const Matrix3& m, const Vector3& v)
{
  return m.transform (v);
}

std::ostream&
operator<< (std::ostream& out, const Matrix3& m)
{
  Vector3 right = m.getRight ();
  Vector3 up = m.getUp ();
  Vector3 back = m.getBack ();
  out << std::fixed;
  out << std::setprecision(2) << std::setw(10) << right.m_x << std::setw(10) << up.m_x << std::setw(10) << back.m_x << std::endl;
  out << std::setprecision(2) << std::setw(10) << right.m_y << std::setw(10) << up.m_y << std::setw(10) << back.m_y << std::endl;
  out << std::setprecision(2) << std::setw(10) << right.m_z << std::setw(10) << up.m_z << std::setw(10) << back.m_z << std::endl;
  return out;
}

bool
operator== (const Matrix3& m1, const Matrix3& m2)
{
  // Vector3's operator== already compares each component within 0.00001f.
  return m1.getRight () == m2.getRight ()
    && m1.getUp () == m2.getUp ()
    && m1.getBack () == m2.getBack ();
}
