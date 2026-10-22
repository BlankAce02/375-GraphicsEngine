/// \file TestMatrix3.cpp
/// \brief A collection of Catch2 unit tests for the Matrix3 class.
/// \author Chad Hogg & Calvin Becker
/// \version A05

// For M_PI, sin, cos, etc., which you will want for your rotation tests.
#include <cmath>

#include "Matrix3.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

// Catch2 v1/v2 exposed Approx in the global namespace; v3 moved it under
//   Catch::. Bring it back into scope here so the test bodies below can use
//   the bare "Approx" name.
using Catch::Approx;

// Note: I have written tests for the simple functions, whose tests are mostly
//   bookkeeping.  You need to write tests for the functions whose math is
//   more interesting.  Each place where tests are missing is marked with a
//   "TODO" comment saying which functions still need them.

SCENARIO ("Matrix3 constructors.", "[Matrix3][A05]") {
  GIVEN ("Nothing at all.") {
    WHEN ("I use the default Matrix3 constructor.") {
      Matrix3 m;
      THEN ("I should get the identity matrix.") {
	REQUIRE (Vector3 (1.0f, 0.0f, 0.0f) == m.getRight ());
	REQUIRE (Vector3 (0.0f, 1.0f, 0.0f) == m.getUp ());
	REQUIRE (Vector3 (0.0f, 0.0f, 1.0f) == m.getBack ());
      }
    }

    WHEN ("I pass 2, -1, 0, 5, 3, 8, -4, 6, 7 to the 9-parameter constructor.") {
      Matrix3 m (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
      THEN ("Each group of three parameters should have become one column.") {
	REQUIRE (Vector3 (2.0f, -1.0f, 0.0f) == m.getRight ());
	REQUIRE (Vector3 (5.0f, 3.0f, 8.0f) == m.getUp ());
	REQUIRE (Vector3 (-4.0f, 6.0f, 7.0f) == m.getBack ());
      }
    }

    WHEN ("I pass (3, 1, 4), (1, 5, 9), and (2, 6, 5) to the 3-vector constructor.") {
      Matrix3 m (Vector3 (3.0f, 1.0f, 4.0f), Vector3 (1.0f, 5.0f, 9.0f),
		 Vector3 (2.0f, 6.0f, 5.0f));
      THEN ("The three vectors should have become the three columns.") {
	REQUIRE (Vector3 (3.0f, 1.0f, 4.0f) == m.getRight ());
	REQUIRE (Vector3 (1.0f, 5.0f, 9.0f) == m.getUp ());
	REQUIRE (Vector3 (2.0f, 6.0f, 5.0f) == m.getBack ());
      }
    }
  }
}


/// \brief Checks that a matrix's columns are unit length and mutually
///   perpendicular, and that it is a proper (right-handed) rotation.
/// \param[in] m The matrix to check.
static void
requireOrthonormal (const Matrix3& m)
{
  REQUIRE (m.getRight ().length () == Approx (1.0f));
  REQUIRE (m.getUp ().length () == Approx (1.0f));
  REQUIRE (m.getBack ().length () == Approx (1.0f));
  REQUIRE (m.getRight ().dot (m.getUp ()) == Approx (0.0f).margin (0.00001f));
  REQUIRE (m.getRight ().dot (m.getBack ()) == Approx (0.0f).margin (0.00001f));
  REQUIRE (m.getUp ().dot (m.getBack ()) == Approx (0.0f).margin (0.00001f));
  REQUIRE (m.determinant () == Approx (1.0f));
}

SCENARIO ("Matrix3 2-vector constructor.", "[Matrix3][A05]") {
  GIVEN ("Nothing at all.") {
    WHEN ("I pass up (0, 1, 0) and back (0, 0, 1) without orthonormalizing.") {
      Matrix3 m (Vector3 (0.0f, 1.0f, 0.0f), Vector3 (0.0f, 0.0f, 1.0f));
      THEN ("Right should be up x back, which is (1, 0, 0).") {
	REQUIRE (Vector3 (1.0f, 0.0f, 0.0f) == m.getRight ());
	REQUIRE (Vector3 (0.0f, 1.0f, 0.0f) == m.getUp ());
	REQUIRE (Vector3 (0.0f, 0.0f, 1.0f) == m.getBack ());
      }
    }
    WHEN ("I pass up (1, 2, 3) and back (4, 5, 6) without orthonormalizing.") {
      Matrix3 m (Vector3 (1.0f, 2.0f, 3.0f), Vector3 (4.0f, 5.0f, 6.0f), false);
      THEN ("Up and back should be unchanged, and right should be their cross product (-3, 6, -3).") {
	REQUIRE (Vector3 (-3.0f, 6.0f, -3.0f) == m.getRight ());
	REQUIRE (Vector3 (1.0f, 2.0f, 3.0f) == m.getUp ());
	REQUIRE (Vector3 (4.0f, 5.0f, 6.0f) == m.getBack ());
      }
    }
    WHEN ("I pass up (1, 1, 0) and back (0, 0, 2) and ask to orthonormalize.") {
      Matrix3 m (Vector3 (1.0f, 1.0f, 0.0f), Vector3 (0.0f, 0.0f, 2.0f), true);
      THEN ("Back should be normalized, and right and up rebuilt perpendicular to it.") {
	const float h = std::sqrt (0.5f);
	REQUIRE (Vector3 (h, -h, 0.0f) == m.getRight ());
	REQUIRE (Vector3 (h, h, 0.0f) == m.getUp ());
	REQUIRE (Vector3 (0.0f, 0.0f, 1.0f) == m.getBack ());
      }
      THEN ("The result should be orthonormal.") {
	requireOrthonormal (m);
      }
    }
  }
}


SCENARIO ("Matrix3 setToIdentity and setToZero.", "[Matrix3][A05]") {
  GIVEN ("A matrix initialized to (2, -1, 0, 5, 3, 8, -4, 6, 7).") {
    Matrix3 m (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
    WHEN ("I call setToIdentity () on it.") {
      m.setToIdentity ();
      THEN ("It should be the identity matrix.") {
	REQUIRE (Vector3 (1.0f, 0.0f, 0.0f) == m.getRight ());
	REQUIRE (Vector3 (0.0f, 1.0f, 0.0f) == m.getUp ());
	REQUIRE (Vector3 (0.0f, 0.0f, 1.0f) == m.getBack ());
      }
    }
    WHEN ("I call setToZero () on it.") {
      m.setToZero ();
      THEN ("Every element should be 0.") {
	REQUIRE (Vector3 (0.0f, 0.0f, 0.0f) == m.getRight ());
	REQUIRE (Vector3 (0.0f, 0.0f, 0.0f) == m.getUp ());
	REQUIRE (Vector3 (0.0f, 0.0f, 0.0f) == m.getBack ());
      }
    }
  }
}

SCENARIO ("Matrix3 data function.", "[Matrix3][A05]") {
  GIVEN ("A matrix initialized to (2, -1, 0, 5, 3, 8, -4, 6, 7).") {
    Matrix3 m (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
    WHEN ("I get a non-const data pointer from it.") {
      float* d = m.data ();
      THEN ("It should point at the elements, one column after another.") {
	REQUIRE (2.0f == Approx (d[0]));
	REQUIRE (-1.0f == Approx (d[1]));
	REQUIRE (0.0f == Approx (d[2]));
	REQUIRE (5.0f == Approx (d[3]));
	REQUIRE (3.0f == Approx (d[4]));
	REQUIRE (8.0f == Approx (d[5]));
	REQUIRE (-4.0f == Approx (d[6]));
	REQUIRE (6.0f == Approx (d[7]));
	REQUIRE (7.0f == Approx (d[8]));
      }
      AND_WHEN ("I write through that pointer.") {
	d[4] = 11.0f;
	THEN ("The matrix itself should change.") {
	  REQUIRE (Vector3 (5.0f, 11.0f, 8.0f) == m.getUp ());
	}
      }
    }
    WHEN ("I get a const data pointer from a const reference to it.") {
      const Matrix3& c = m;
      const float* d = c.data ();
      THEN ("It should point at the elements, one column after another.") {
	REQUIRE (2.0f == Approx (d[0]));
	REQUIRE (-1.0f == Approx (d[1]));
	REQUIRE (0.0f == Approx (d[2]));
	REQUIRE (5.0f == Approx (d[3]));
	REQUIRE (3.0f == Approx (d[4]));
	REQUIRE (8.0f == Approx (d[5]));
	REQUIRE (-4.0f == Approx (d[6]));
	REQUIRE (6.0f == Approx (d[7]));
	REQUIRE (7.0f == Approx (d[8]));
      }
    }
  }
}

SCENARIO ("Matrix3 setters and getters.", "[Matrix3][A05]") {
  GIVEN ("A matrix initialized to (2, -1, 0, 5, 3, 8, -4, 6, 7).") {
    Matrix3 m (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
    WHEN ("I set right to (1, 1, 2), up to (3, 5, 8), and back to (-1, 3, 4).") {
      m.setRight (Vector3 (1.0f, 1.0f, 2.0f));
      m.setUp (Vector3 (3.0f, 5.0f, 8.0f));
      m.setBack (Vector3 (-1.0f, 3.0f, 4.0f));
      THEN ("The getters should return those vectors.") {
	REQUIRE (Vector3 (1.0f, 1.0f, 2.0f) == m.getRight ());
	REQUIRE (Vector3 (3.0f, 5.0f, 8.0f) == m.getUp ());
	REQUIRE (Vector3 (-1.0f, 3.0f, 4.0f) == m.getBack ());
      }
      THEN ("Forward should be the opposite of back.") {
	REQUIRE (Vector3 (1.0f, -3.0f, -4.0f) == m.getForward ());
      }
    }
    WHEN ("I set forward to (0, 2, -9).") {
      m.setForward (Vector3 (0.0f, 2.0f, -9.0f));
      THEN ("Back should become the opposite of that, and the other columns should not change.") {
	REQUIRE (Vector3 (2.0f, -1.0f, 0.0f) == m.getRight ());
	REQUIRE (Vector3 (5.0f, 3.0f, 8.0f) == m.getUp ());
	REQUIRE (Vector3 (0.0f, -2.0f, 9.0f) == m.getBack ());
	REQUIRE (Vector3 (0.0f, 2.0f, -9.0f) == m.getForward ());
      }
    }
  }
}


// Expected values for A = (2, -1, 0, 5, 3, 8, -4, 6, 7) and B were computed
//   independently (NumPy / Wolfram Alpha): det(A) = 13, det(B) = -59, and
//   inverse(A) = (1/13) * (-27, 7, -8, -67, 14, -16, 42, -8, 11).

SCENARIO ("Matrix3 determinant.", "[Matrix3][A05]") {
  GIVEN ("Several matrices.") {
    WHEN ("I take the determinant of the identity.") {
      Matrix3 m;
      THEN ("It should be 1.") {
	REQUIRE (m.determinant () == Approx (1.0f));
      }
    }
    WHEN ("I take the determinant of (2, -1, 0, 5, 3, 8, -4, 6, 7).") {
      Matrix3 m (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
      THEN ("It should be 13.") {
	REQUIRE (m.determinant () == Approx (13.0f));
      }
    }
    WHEN ("I take the determinant of (1, 0, 3, -2, 4, 1, 0, 5, -6).") {
      Matrix3 m (1.0f, 0.0f, 3.0f, -2.0f, 4.0f, 1.0f, 0.0f, 5.0f, -6.0f);
      THEN ("It should be -59.") {
	REQUIRE (m.determinant () == Approx (-59.0f));
      }
    }
    WHEN ("I take the determinant of a matrix whose third column is the sum of the first two.") {
      Matrix3 m (1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 5.0f, 7.0f, 9.0f);
      THEN ("It should be 0, because the matrix is singular.") {
	REQUIRE (m.determinant () == Approx (0.0f).margin (0.00001f));
      }
    }
    WHEN ("I take the determinant of a non-uniform scale by 2, 3, and 4.") {
      Matrix3 m;
      m.setToScale (2.0f, 3.0f, 4.0f);
      THEN ("It should be the product of the scale factors, 24.") {
	REQUIRE (m.determinant () == Approx (24.0f));
      }
    }
  }
}

SCENARIO ("Matrix3 invert.", "[Matrix3][A05]") {
  GIVEN ("A matrix initialized to (2, -1, 0, 5, 3, 8, -4, 6, 7).") {
    const Matrix3 original (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
    Matrix3 m (original);
    WHEN ("I invert it.") {
      m.invert ();
      THEN ("It should match the known inverse.") {
	REQUIRE (Vector3 (-27.0f / 13.0f, 7.0f / 13.0f, -8.0f / 13.0f) == m.getRight ());
	REQUIRE (Vector3 (-67.0f / 13.0f, 14.0f / 13.0f, -16.0f / 13.0f) == m.getUp ());
	REQUIRE (Vector3 (42.0f / 13.0f, -8.0f / 13.0f, 11.0f / 13.0f) == m.getBack ());
      }
      THEN ("Multiplying it by the original, in either order, should give the identity.") {
	REQUIRE (Matrix3 () == original * m);
	REQUIRE (Matrix3 () == m * original);
      }
      AND_WHEN ("I invert it again.") {
	m.invert ();
	THEN ("I should get the original back.") {
	  REQUIRE (original == m);
	}
      }
    }
  }
  GIVEN ("A non-uniform scale by 2, 4, and -5.") {
    Matrix3 m;
    m.setToScale (2.0f, 4.0f, -5.0f);
    WHEN ("I invert it.") {
      m.invert ();
      THEN ("It should be a scale by the reciprocals.") {
	REQUIRE (Vector3 (0.5f, 0.0f, 0.0f) == m.getRight ());
	REQUIRE (Vector3 (0.0f, 0.25f, 0.0f) == m.getUp ());
	REQUIRE (Vector3 (0.0f, 0.0f, -0.2f) == m.getBack ());
      }
    }
  }
}

SCENARIO ("Matrix3 invertRotation.", "[Matrix3][A05]") {
  GIVEN ("A rotation of 30 degrees around the Z axis.") {
    Matrix3 m;
    m.setToRotationZ (30.0f);
    const Matrix3 original (m);
    WHEN ("I invert it with invertRotation.") {
      m.invertRotation ();
      THEN ("It should be a rotation of -30 degrees around Z.") {
	Matrix3 expected;
	expected.setToRotationZ (-30.0f);
	REQUIRE (expected == m);
      }
      THEN ("Multiplying it by the original should give the identity.") {
	REQUIRE (Matrix3 () == original * m);
      }
    }
  }
  GIVEN ("A rotation of 70 degrees around the axis (1, 2, 3).") {
    Matrix3 m;
    m.setFromAngleAxis (70.0f, Vector3 (1.0f, 2.0f, 3.0f));
    WHEN ("I invert it both with invertRotation and with the general invert.") {
      Matrix3 fast (m);
      fast.invertRotation ();
      Matrix3 slow (m);
      slow.invert ();
      THEN ("Both methods should agree.") {
	REQUIRE (slow == fast);
      }
    }
  }
}


SCENARIO ("Matrix3 transpose and negate.", "[Matrix3][A05]") {
  GIVEN ("A matrix initialized to (2, -1, 0, 5, 3, 8, -4, 6, 7).") {
    Matrix3 m (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
    WHEN ("I transpose it.") {
      m.transpose ();
      THEN ("Its columns should contain what its rows previously did.") {
	REQUIRE (Vector3 (2.0f, 5.0f, -4.0f) == m.getRight ());
	REQUIRE (Vector3 (-1.0f, 3.0f, 6.0f) == m.getUp ());
	REQUIRE (Vector3 (0.0f, 8.0f, 7.0f) == m.getBack ());
      }
    }
    WHEN ("I negate it.") {
      m.negate ();
      THEN ("Every element should have been negated.") {
	REQUIRE (Vector3 (-2.0f, 1.0f, 0.0f) == m.getRight ());
	REQUIRE (Vector3 (-5.0f, -3.0f, -8.0f) == m.getUp ());
	REQUIRE (Vector3 (4.0f, -6.0f, -7.0f) == m.getBack ());
      }
    }
  }
}


SCENARIO ("Matrix3 orthonormalize.", "[Matrix3][A05]") {
  GIVEN ("A matrix with right (5, 0, 0), up (1, 1, 0), and back (0, 0, 3).") {
    Matrix3 m (Vector3 (5.0f, 0.0f, 0.0f), Vector3 (1.0f, 1.0f, 0.0f),
	       Vector3 (0.0f, 0.0f, 3.0f));
    WHEN ("I orthonormalize it.") {
      m.orthonormalize ();
      THEN ("Back should be normalized, and right and up rebuilt from it.") {
	const float h = std::sqrt (0.5f);
	REQUIRE (Vector3 (h, -h, 0.0f) == m.getRight ());
	REQUIRE (Vector3 (h, h, 0.0f) == m.getUp ());
	REQUIRE (Vector3 (0.0f, 0.0f, 1.0f) == m.getBack ());
      }
    }
  }
  GIVEN ("A matrix initialized to (2, -1, 0, 5, 3, 8, -4, 6, 7).") {
    Matrix3 m (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
    Vector3 originalBack = m.getBack ();
    WHEN ("I orthonormalize it.") {
      m.orthonormalize ();
      THEN ("The columns should be unit length and mutually perpendicular.") {
	requireOrthonormal (m);
      }
      THEN ("Back should still point in its original direction.") {
	originalBack.normalize ();
	REQUIRE (originalBack == m.getBack ());
      }
    }
  }
  GIVEN ("A matrix that is already a rotation.") {
    Matrix3 m;
    m.setFromAngleAxis (40.0f, Vector3 (-1.0f, 3.0f, 2.0f));
    const Matrix3 original (m);
    WHEN ("I orthonormalize it.") {
      m.orthonormalize ();
      THEN ("It should not change.") {
	REQUIRE (original == m);
      }
    }
  }
}


SCENARIO ("Matrix3 scale and shear matrices.", "[Matrix3][A05]") {
  GIVEN ("A matrix initialized to (2, -1, 0, 5, 3, 8, -4, 6, 7).") {
    Matrix3 m (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
    WHEN ("I set it to a uniform scale by 2.5.") {
      m.setToScale (2.5f);
      THEN ("It should have 2.5 along the diagonal and 0 elsewhere.") {
	REQUIRE (Vector3 (2.5f, 0.0f, 0.0f) == m.getRight ());
	REQUIRE (Vector3 (0.0f, 2.5f, 0.0f) == m.getUp ());
	REQUIRE (Vector3 (0.0f, 0.0f, 2.5f) == m.getBack ());
      }
    }
    WHEN ("I set it to a non-uniform scale by 0.5, 7, and -1.") {
      m.setToScale (0.5f, 7.0f, -1.0f);
      THEN ("It should have those factors along the diagonal and 0 elsewhere.") {
	REQUIRE (Vector3 (0.5f, 0.0f, 0.0f) == m.getRight ());
	REQUIRE (Vector3 (0.0f, 7.0f, 0.0f) == m.getUp ());
	REQUIRE (Vector3 (0.0f, 0.0f, -1.0f) == m.getBack ());
      }
    }
    WHEN ("I set it to a shear of X by 2Y and -3Z.") {
      m.setToShearXByYz (2.0f, -3.0f);
      THEN ("It should be the identity, except for those factors in the first row.") {
	REQUIRE (Vector3 (1.0f, 0.0f, 0.0f) == m.getRight ());
	REQUIRE (Vector3 (2.0f, 1.0f, 0.0f) == m.getUp ());
	REQUIRE (Vector3 (-3.0f, 0.0f, 1.0f) == m.getBack ());
      }
    }
    WHEN ("I set it to a shear of Y by 5X and 0.5Z.") {
      m.setToShearYByXz (5.0f, 0.5f);
      THEN ("It should be the identity, except for those factors in the second row.") {
	REQUIRE (Vector3 (1.0f, 5.0f, 0.0f) == m.getRight ());
	REQUIRE (Vector3 (0.0f, 1.0f, 0.0f) == m.getUp ());
	REQUIRE (Vector3 (0.0f, 0.5f, 1.0f) == m.getBack ());
      }
    }
    WHEN ("I set it to a shear of Z by -2X and 4Y.") {
      m.setToShearZByXy (-2.0f, 4.0f);
      THEN ("It should be the identity, except for those factors in the third row.") {
	REQUIRE (Vector3 (1.0f, 0.0f, -2.0f) == m.getRight ());
	REQUIRE (Vector3 (0.0f, 1.0f, 4.0f) == m.getUp ());
	REQUIRE (Vector3 (0.0f, 0.0f, 1.0f) == m.getBack ());
      }
    }
  }
}


SCENARIO ("Matrix3 axis rotations.", "[Matrix3][A05]") {
  GIVEN ("A matrix initialized to (2, -1, 0, 5, 3, 8, -4, 6, 7).") {
    Matrix3 m (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
    WHEN ("I set it to a 90 degree rotation around X.") {
      m.setToRotationX (90.0f);
      THEN ("Y should rotate to Z and Z to -Y, with X unchanged.") {
	REQUIRE (Vector3 (1.0f, 0.0f, 0.0f) == m.getRight ());
	REQUIRE (Vector3 (0.0f, 0.0f, 1.0f) == m.getUp ());
	REQUIRE (Vector3 (0.0f, -1.0f, 0.0f) == m.getBack ());
      }
    }
    WHEN ("I set it to a 90 degree rotation around Y.") {
      m.setToRotationY (90.0f);
      THEN ("Z should rotate to X and X to -Z, with Y unchanged.") {
	REQUIRE (Vector3 (0.0f, 0.0f, -1.0f) == m.getRight ());
	REQUIRE (Vector3 (0.0f, 1.0f, 0.0f) == m.getUp ());
	REQUIRE (Vector3 (1.0f, 0.0f, 0.0f) == m.getBack ());
      }
    }
    WHEN ("I set it to a 90 degree rotation around Z.") {
      m.setToRotationZ (90.0f);
      THEN ("X should rotate to Y and Y to -X, with Z unchanged.") {
	REQUIRE (Vector3 (0.0f, 1.0f, 0.0f) == m.getRight ());
	REQUIRE (Vector3 (-1.0f, 0.0f, 0.0f) == m.getUp ());
	REQUIRE (Vector3 (0.0f, 0.0f, 1.0f) == m.getBack ());
      }
    }
    WHEN ("I set it to a 30 degree rotation around X.") {
      m.setToRotationX (30.0f);
      THEN ("It should contain cos(30) = sqrt(3)/2 and sin(30) = 1/2.") {
	const float c = std::sqrt (3.0f) / 2.0f;
	REQUIRE (Vector3 (1.0f, 0.0f, 0.0f) == m.getRight ());
	REQUIRE (Vector3 (0.0f, c, 0.5f) == m.getUp ());
	REQUIRE (Vector3 (0.0f, -0.5f, c) == m.getBack ());
      }
      THEN ("It should be orthonormal.") {
	requireOrthonormal (m);
      }
    }
    WHEN ("I set it to a 30 degree rotation around Y.") {
      m.setToRotationY (30.0f);
      THEN ("It should contain cos(30) = sqrt(3)/2 and sin(30) = 1/2.") {
	const float c = std::sqrt (3.0f) / 2.0f;
	REQUIRE (Vector3 (c, 0.0f, -0.5f) == m.getRight ());
	REQUIRE (Vector3 (0.0f, 1.0f, 0.0f) == m.getUp ());
	REQUIRE (Vector3 (0.5f, 0.0f, c) == m.getBack ());
      }
      THEN ("It should be orthonormal.") {
	requireOrthonormal (m);
      }
    }
    WHEN ("I set it to a -60 degree rotation around Z.") {
      m.setToRotationZ (-60.0f);
      THEN ("It should contain cos(-60) = 1/2 and sin(-60) = -sqrt(3)/2.") {
	const float s = std::sqrt (3.0f) / 2.0f;
	REQUIRE (Vector3 (0.5f, -s, 0.0f) == m.getRight ());
	REQUIRE (Vector3 (s, 0.5f, 0.0f) == m.getUp ());
	REQUIRE (Vector3 (0.0f, 0.0f, 1.0f) == m.getBack ());
      }
      THEN ("It should be orthonormal.") {
	requireOrthonormal (m);
      }
    }
  }
}

SCENARIO ("Matrix3 setFromAngleAxis.", "[Matrix3][A05]") {
  GIVEN ("A matrix initialized to (2, -1, 0, 5, 3, 8, -4, 6, 7).") {
    Matrix3 m (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
    WHEN ("I rotate 90 degrees around the non-unit axis (0, 0, 5).") {
      m.setFromAngleAxis (90.0f, Vector3 (0.0f, 0.0f, 5.0f));
      THEN ("It should match a 90 degree rotation around Z.") {
	REQUIRE (Vector3 (0.0f, 1.0f, 0.0f) == m.getRight ());
	REQUIRE (Vector3 (-1.0f, 0.0f, 0.0f) == m.getUp ());
	REQUIRE (Vector3 (0.0f, 0.0f, 1.0f) == m.getBack ());
      }
    }
    WHEN ("I rotate 37 degrees around the axis (2, 0, 0).") {
      m.setFromAngleAxis (37.0f, Vector3 (2.0f, 0.0f, 0.0f));
      THEN ("It should match setToRotationX with the same angle.") {
	Matrix3 expected;
	expected.setToRotationX (37.0f);
	REQUIRE (expected == m);
      }
    }
    WHEN ("I rotate -110 degrees around the axis (0, -3, 0).") {
      m.setFromAngleAxis (-110.0f, Vector3 (0.0f, -3.0f, 0.0f));
      THEN ("It should match a 110 degree rotation around +Y.") {
	Matrix3 expected;
	expected.setToRotationY (110.0f);
	REQUIRE (expected == m);
      }
    }
    WHEN ("I rotate 120 degrees around the axis (1, 1, 1).") {
      m.setFromAngleAxis (120.0f, Vector3 (1.0f, 1.0f, 1.0f));
      THEN ("It should cycle the axes: X to Y, Y to Z, and Z to X.") {
	REQUIRE (Vector3 (0.0f, 1.0f, 0.0f) == m.getRight ());
	REQUIRE (Vector3 (0.0f, 0.0f, 1.0f) == m.getUp ());
	REQUIRE (Vector3 (1.0f, 0.0f, 0.0f) == m.getBack ());
      }
    }
    WHEN ("I rotate 50 degrees around the axis (1, 2, 3).") {
      Vector3 axis (1.0f, 2.0f, 3.0f);
      m.setFromAngleAxis (50.0f, axis);
      THEN ("It should be orthonormal.") {
	requireOrthonormal (m);
      }
      THEN ("The axis itself should not be moved by the rotation.") {
	REQUIRE (axis == m.transform (axis));
      }
    }
  }
}

SCENARIO ("Matrix3 transform.", "[Matrix3][A05]") {
  GIVEN ("A matrix initialized to (2, -1, 0, 5, 3, 8, -4, 6, 7).") {
    Matrix3 m (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
    WHEN ("I transform the vector (1, 2, 3).") {
      Vector3 v = m.transform (Vector3 (1.0f, 2.0f, 3.0f));
      THEN ("The result should be (0, 23, 37).") {
	REQUIRE (Vector3 (0.0f, 23.0f, 37.0f) == v);
      }
    }
    WHEN ("I transform the basis vectors i, j, and k.") {
      THEN ("I should get the three columns.") {
	REQUIRE (m.getRight () == m.transform (Vector3 (1.0f, 0.0f, 0.0f)));
	REQUIRE (m.getUp () == m.transform (Vector3 (0.0f, 1.0f, 0.0f)));
	REQUIRE (m.getBack () == m.transform (Vector3 (0.0f, 0.0f, 1.0f)));
      }
    }
  }
  GIVEN ("A 90 degree rotation around Z.") {
    Matrix3 m;
    m.setToRotationZ (90.0f);
    WHEN ("I transform the vector (3, 4, 5).") {
      Vector3 v = m.transform (Vector3 (3.0f, 4.0f, 5.0f));
      THEN ("It should become (-4, 3, 5).") {
	REQUIRE (Vector3 (-4.0f, 3.0f, 5.0f) == v);
      }
    }
  }
}


SCENARIO ("Matrix3 element-wise arithmetic.", "[Matrix3][A05]") {
  GIVEN ("Matrix A initialized to (2, -1, 0, 5, 3, 8, -4, 6, 7) and matrix B initialized to (1, 0, 3, -2, 4, 1, 0, 5, -6).") {
    Matrix3 a (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
    Matrix3 b (1.0f, 0.0f, 3.0f, -2.0f, 4.0f, 1.0f, 0.0f, 5.0f, -6.0f);
    WHEN ("I calculate A += B.") {
      Matrix3& r = (a += b);
      THEN ("A should now be the element-wise sum.") {
	REQUIRE (Vector3 (3.0f, -1.0f, 3.0f) == a.getRight ());
	REQUIRE (Vector3 (3.0f, 7.0f, 9.0f) == a.getUp ());
	REQUIRE (Vector3 (-4.0f, 11.0f, 1.0f) == a.getBack ());
      }
      THEN ("The return value should be A itself.") {
	REQUIRE (&a == &r);
      }
    }
    WHEN ("I calculate A -= B.") {
      Matrix3& r = (a -= b);
      THEN ("A should now be the element-wise difference.") {
	REQUIRE (Vector3 (1.0f, -1.0f, -3.0f) == a.getRight ());
	REQUIRE (Vector3 (7.0f, -1.0f, 7.0f) == a.getUp ());
	REQUIRE (Vector3 (-4.0f, 1.0f, 13.0f) == a.getBack ());
      }
      THEN ("The return value should be A itself.") {
	REQUIRE (&a == &r);
      }
    }
    WHEN ("I calculate A *= 3.") {
      Matrix3& r = (a *= 3.0f);
      THEN ("Every element of A should have been multiplied by 3.") {
	REQUIRE (Vector3 (6.0f, -3.0f, 0.0f) == a.getRight ());
	REQUIRE (Vector3 (15.0f, 9.0f, 24.0f) == a.getUp ());
	REQUIRE (Vector3 (-12.0f, 18.0f, 21.0f) == a.getBack ());
      }
      THEN ("The return value should be A itself.") {
	REQUIRE (&a == &r);
      }
    }
    WHEN ("I calculate A + B.") {
      Matrix3 r = a + b;
      THEN ("The result should be the element-wise sum.") {
	REQUIRE (Vector3 (3.0f, -1.0f, 3.0f) == r.getRight ());
	REQUIRE (Vector3 (3.0f, 7.0f, 9.0f) == r.getUp ());
	REQUIRE (Vector3 (-4.0f, 11.0f, 1.0f) == r.getBack ());
      }
    }
    WHEN ("I calculate A - B.") {
      Matrix3 r = a - b;
      THEN ("The result should be the element-wise difference.") {
	REQUIRE (Vector3 (1.0f, -1.0f, -3.0f) == r.getRight ());
	REQUIRE (Vector3 (7.0f, -1.0f, 7.0f) == r.getUp ());
	REQUIRE (Vector3 (-4.0f, 1.0f, 13.0f) == r.getBack ());
      }
    }
    WHEN ("I calculate -A.") {
      Matrix3 r = -a;
      THEN ("The result should have every element negated.") {
	REQUIRE (Vector3 (-2.0f, 1.0f, 0.0f) == r.getRight ());
	REQUIRE (Vector3 (-5.0f, -3.0f, -8.0f) == r.getUp ());
	REQUIRE (Vector3 (4.0f, -6.0f, -7.0f) == r.getBack ());
      }
    }
    WHEN ("I calculate A * -2.") {
      Matrix3 r = a * -2.0f;
      THEN ("The result should have every element multiplied by -2.") {
	REQUIRE (Vector3 (-4.0f, 2.0f, 0.0f) == r.getRight ());
	REQUIRE (Vector3 (-10.0f, -6.0f, -16.0f) == r.getUp ());
	REQUIRE (Vector3 (8.0f, -12.0f, -14.0f) == r.getBack ());
      }
    }
    WHEN ("I calculate 0.5 * A.") {
      Matrix3 r = 0.5f * a;
      THEN ("The result should have every element multiplied by 0.5.") {
	REQUIRE (Vector3 (1.0f, -0.5f, 0.0f) == r.getRight ());
	REQUIRE (Vector3 (2.5f, 1.5f, 4.0f) == r.getUp ());
	REQUIRE (Vector3 (-2.0f, 3.0f, 3.5f) == r.getBack ());
      }
    }
  }
}


// A * B = (-10, 17, 21, 12, 20, 39, 49, -21, -2) and
//   B * A = (4, -4, 5, -1, 52, -30, -16, 59, -48), computed independently.

SCENARIO ("Matrix3 multiplication.", "[Matrix3][A05]") {
  GIVEN ("Matrix A initialized to (2, -1, 0, 5, 3, 8, -4, 6, 7) and matrix B initialized to (1, 0, 3, -2, 4, 1, 0, 5, -6).") {
    Matrix3 a (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
    Matrix3 b (1.0f, 0.0f, 3.0f, -2.0f, 4.0f, 1.0f, 0.0f, 5.0f, -6.0f);
    WHEN ("I calculate A *= B.") {
      Matrix3& r = (a *= b);
      THEN ("A should now be the product A * B.") {
	REQUIRE (Vector3 (-10.0f, 17.0f, 21.0f) == a.getRight ());
	REQUIRE (Vector3 (12.0f, 20.0f, 39.0f) == a.getUp ());
	REQUIRE (Vector3 (49.0f, -21.0f, -2.0f) == a.getBack ());
      }
      THEN ("The return value should be A itself.") {
	REQUIRE (&a == &r);
      }
    }
    WHEN ("I calculate A *= A.") {
      Matrix3 expected = Matrix3 (a) * Matrix3 (a);
      a *= a;
      THEN ("Multiplying a matrix by itself in place should still work.") {
	REQUIRE (expected == a);
	REQUIRE (Vector3 (-1.0f, -5.0f, -8.0f) == a.getRight ());
      }
    }
    WHEN ("I calculate A * B.") {
      Matrix3 r = a * b;
      THEN ("The result should be the product.") {
	REQUIRE (Vector3 (-10.0f, 17.0f, 21.0f) == r.getRight ());
	REQUIRE (Vector3 (12.0f, 20.0f, 39.0f) == r.getUp ());
	REQUIRE (Vector3 (49.0f, -21.0f, -2.0f) == r.getBack ());
      }
    }
    WHEN ("I calculate B * A.") {
      Matrix3 r = b * a;
      THEN ("The result should be different, because matrix multiplication does not commute.") {
	REQUIRE (Vector3 (4.0f, -4.0f, 5.0f) == r.getRight ());
	REQUIRE (Vector3 (-1.0f, 52.0f, -30.0f) == r.getUp ());
	REQUIRE (Vector3 (-16.0f, 59.0f, -48.0f) == r.getBack ());
	REQUIRE (false == (r == a * b));
      }
    }
    WHEN ("I multiply A by the identity on either side.") {
      THEN ("I should get A.") {
	REQUIRE (a == a * Matrix3 ());
	REQUIRE (a == Matrix3 () * a);
      }
    }
    WHEN ("I calculate A * (1, 2, 3).") {
      Vector3 v = a * Vector3 (1.0f, 2.0f, 3.0f);
      THEN ("The result should be (0, 23, 37).") {
	REQUIRE (Vector3 (0.0f, 23.0f, 37.0f) == v);
      }
    }
    WHEN ("I calculate (A * B) * (1, 2, 3) and A * (B * (1, 2, 3)).") {
      Vector3 v (1.0f, 2.0f, 3.0f);
      THEN ("They should be equal, since multiplication is associative.") {
	REQUIRE ((a * b) * v == a * (b * v));
      }
    }
  }
  GIVEN ("Rotations of 25 and 35 degrees around Z.") {
    Matrix3 r25, r35;
    r25.setToRotationZ (25.0f);
    r35.setToRotationZ (35.0f);
    WHEN ("I multiply them.") {
      Matrix3 product = r25 * r35;
      THEN ("The result should be a 60 degree rotation around Z.") {
	Matrix3 expected;
	expected.setToRotationZ (60.0f);
	REQUIRE (expected == product);
      }
    }
  }
}


// operator<< is provided to you in the assignment writeup rather than written
//   by you, so you do not need to test it.

SCENARIO ("Matrix3 equality.", "[Matrix3][A05]") {
  GIVEN ("A matrix initialized to (2, -1, 0, 5, 3, 8, -4, 6, 7).") {
    Matrix3 m1 (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.0f);
    WHEN ("I compare it with a matrix whose last element is 7.000001 instead.") {
      // 7.000001f is not exactly 7.0f, but is within the 0.00001f tolerance.
      Matrix3 m2 (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.000001f);
      THEN ("They should be equal.") {
	REQUIRE (true == (m1 == m2));
      }
    }
    WHEN ("I compare it with a matrix whose last element is 7.01 instead.") {
      Matrix3 m3 (2.0f, -1.0f, 0.0f, 5.0f, 3.0f, 8.0f, -4.0f, 6.0f, 7.01f);
      THEN ("They should not be equal.") {
	REQUIRE (false == (m1 == m3));
      }
    }
  }
}
