/// \file TestVector3.cpp
/// \brief A collection of Catch2 unit tests for the Vector3 class.
/// \author Chad Hogg & Calvin Becker
/// \version A04

#include <sstream>
#include <cmath>

#include "Vector3.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

// Catch2 v1/v2 exposed Approx in the global namespace; v3 moved it under
//   Catch::. Bring it back into scope here so the (unchanged) test bodies
//   below can keep using the bare "Approx" name.
using Catch::Approx;

SCENARIO ("Vector3 constructors.", "[Vector3][A04]") {
  GIVEN ("Nothing at all.") {
    WHEN ("I use the default Vector3 constructor.") {
      Vector3 v;
      THEN ("All components should be 0.0f.") {
	REQUIRE (0.0f == Approx (v.m_x));
	REQUIRE (0.0f == Approx (v.m_y));
	REQUIRE (0.0f == Approx (v.m_z));
      }
    }

    WHEN ("I pass 5.3f to the constructor with one parameter.") {
      Vector3 v (5.3f);
      THEN ("All components should be 5.3f.") {
	REQUIRE (5.3f == Approx (v.m_x));
	REQUIRE (5.3f == Approx (v.m_y));
	REQUIRE (5.3f == Approx (v.m_z));
      }
    }

    WHEN ("I pass 3.4f, 9.1f, and -2.4f to the constructor with three parameters.") {
      Vector3 v (3.4f, 9.1f, -2.4f);
      THEN ("The components should be 3.4f, 9.1f, and -2.4f respectively.") {
	REQUIRE (3.4f == Approx (v.m_x));
	REQUIRE (9.1f == Approx (v.m_y));
	REQUIRE (-2.4f == Approx (v.m_z));
      }
    }
  }
}

SCENARIO ("Vector3 set with one parameter.", "[Vector3][A04]") {
  GIVEN ("A vector initialized to (1.0f, 2.0f, 3.0f).") {
    Vector3 v (1.0f, 2.0f, 3.0f);
    WHEN ("I set it to 7.5f.") {
      v.set (7.5f);
      THEN ("All components should be 7.5f.") {
	REQUIRE (7.5f == Approx (v.m_x));
	REQUIRE (7.5f == Approx (v.m_y));
	REQUIRE (7.5f == Approx (v.m_z));
      }
    }
  }
}

SCENARIO ("Vector3 set with three parameters.", "[Vector3][A04]") {
  GIVEN ("A vector initialized to (1.0f, 2.0f, 3.0f).") {
    Vector3 v (1.0f, 2.0f, 3.0f);
    WHEN ("I set it to -4.2f, 0.5f, and 8.8f.") {
      v.set (-4.2f, 0.5f, 8.8f);
      THEN ("The components should be -4.2f, 0.5f, and 8.8f respectively.") {
	REQUIRE (-4.2f == Approx (v.m_x));
	REQUIRE (0.5f == Approx (v.m_y));
	REQUIRE (8.8f == Approx (v.m_z));
      }
    }
  }
}

SCENARIO ("Vector3 negation.", "[Vector3][A04]") {
  GIVEN ("A vector initialized to (1.5f, -2.0f, 3.0f).") {
    Vector3 v (1.5f, -2.0f, 3.0f);
    WHEN ("I negate it.") {
      v.negate ();
      THEN ("Each component should have its sign flipped.") {
	REQUIRE (-1.5f == Approx (v.m_x));
	REQUIRE (2.0f == Approx (v.m_y));
	REQUIRE (-3.0f == Approx (v.m_z));
      }
    }
  }
}

SCENARIO ("Vector3 dot product.", "[Vector3][A04]") {
  GIVEN ("Two vectors initialized to (1.1f, 2.2f, 3.3f) and (0.1f, -2.0f, 8.0f).") {
    Vector3 v1 (1.1f, 2.2f, 3.3f);
    Vector3 v2 (0.1f, -2.0f, 8.0f);
    WHEN ("I find the dot product of the vectors.") {
      float dot = v1.dot (v2);
      THEN ("The dot product should be the sum of the element-wise products.") {
	// Source: typed "dot product of (1.1, 2.2, 3.3) and (0.1, -2.0, 8.0)" into Wolfram Alpha
	REQUIRE (22.11f == Approx (dot));
      }
    }
  }

  GIVEN ("Two perpendicular vectors (1.0f, 0.0f, 0.0f) and (0.0f, 1.0f, 0.0f).") {
    Vector3 v1 (1.0f, 0.0f, 0.0f);
    Vector3 v2 (0.0f, 1.0f, 0.0f);
    WHEN ("I find the dot product of the vectors.") {
      float dot = v1.dot (v2);
      THEN ("The dot product should be 0.") {
	REQUIRE (0.0f == Approx (dot));
      }
    }
  }
}

SCENARIO ("Vector3 angle between.", "[Vector3][A04]") {
  GIVEN ("Two perpendicular vectors (1.0f, 0.0f, 0.0f) and (0.0f, 1.0f, 0.0f).") {
    Vector3 v1 (1.0f, 0.0f, 0.0f);
    Vector3 v2 (0.0f, 1.0f, 0.0f);
    WHEN ("I find the angle between them.") {
      float angle = v1.angleBetween (v2);
      THEN ("The angle should be pi / 2 radians.") {
	REQUIRE (1.5707963f == Approx (angle));
      }
    }
  }

  GIVEN ("Two vectors initialized to (1.0f, 2.0f, 3.0f) and (4.0f, 5.0f, 6.0f).") {
    Vector3 v1 (1.0f, 2.0f, 3.0f);
    Vector3 v2 (4.0f, 5.0f, 6.0f);
    WHEN ("I find the angle between them.") {
      float angle = v1.angleBetween (v2);
      THEN ("The angle should be about 0.2257 radians.") {
	// Source: typed "angle between (1, 2, 3) and (4, 5, 6)" into Wolfram Alpha
	REQUIRE (0.2257261f == Approx (angle));
      }
    }
  }

  GIVEN ("Two vectors pointing in opposite directions, (1.0f, 0.0f, 0.0f) and (-3.0f, 0.0f, 0.0f).") {
    Vector3 v1 (1.0f, 0.0f, 0.0f);
    Vector3 v2 (-3.0f, 0.0f, 0.0f);
    WHEN ("I find the angle between them.") {
      float angle = v1.angleBetween (v2);
      THEN ("The angle should be pi radians.") {
	REQUIRE (3.1415927f == Approx (angle));
      }
    }
  }

  GIVEN ("Two parallel vectors (1.1f, 2.2f, 3.3f) and (2.2f, 4.4f, 6.6f).") {
    Vector3 v1 (1.1f, 2.2f, 3.3f);
    Vector3 v2 (2.2f, 4.4f, 6.6f);
    WHEN ("I find the angle between them.") {
      float angle = v1.angleBetween (v2);
      THEN ("The angle should be 0 radians, not NaN from rounding error.") {
	REQUIRE_FALSE (std::isnan (angle));
	REQUIRE (0.0f == Approx (angle).margin (0.001f));
      }
    }
  }
}

SCENARIO ("Vector3 cross product.", "[Vector3][A04]") {
  GIVEN ("Two vectors initialized to (1.0f, 2.0f, 3.0f) and (4.0f, 5.0f, 6.0f).") {
    Vector3 v1 (1.0f, 2.0f, 3.0f);
    Vector3 v2 (4.0f, 5.0f, 6.0f);
    WHEN ("I find the cross product of the first with the second.") {
      Vector3 c = v1.cross (v2);
      THEN ("The result should be (-3.0f, 6.0f, -3.0f).") {
	// Source: typed "(1, 2, 3) cross (4, 5, 6)" into Wolfram Alpha
	REQUIRE (-3.0f == Approx (c.m_x));
	REQUIRE (6.0f == Approx (c.m_y));
	REQUIRE (-3.0f == Approx (c.m_z));
      }
      THEN ("The original vectors should be unchanged.") {
	REQUIRE (Vector3 (1.0f, 2.0f, 3.0f) == v1);
	REQUIRE (Vector3 (4.0f, 5.0f, 6.0f) == v2);
      }
    }
    WHEN ("I find the cross product of the second with the first.") {
      Vector3 c = v2.cross (v1);
      THEN ("The result should be (3.0f, -6.0f, 3.0f).") {
	REQUIRE (3.0f == Approx (c.m_x));
	REQUIRE (-6.0f == Approx (c.m_y));
	REQUIRE (3.0f == Approx (c.m_z));
      }
    }
  }

  GIVEN ("The basis vectors i and j.") {
    Vector3 i (1.0f, 0.0f, 0.0f);
    Vector3 j (0.0f, 1.0f, 0.0f);
    WHEN ("I find i cross j.") {
      Vector3 c = i.cross (j);
      THEN ("The result should be k.") {
	REQUIRE (0.0f == Approx (c.m_x));
	REQUIRE (0.0f == Approx (c.m_y));
	REQUIRE (1.0f == Approx (c.m_z));
      }
    }
  }
}

SCENARIO ("Vector3 length.", "[Vector3][A04]") {
  GIVEN ("A vector initialized to (3.0f, 4.0f, 12.0f).") {
    Vector3 v (3.0f, 4.0f, 12.0f);
    WHEN ("I find its length.") {
      float len = v.length ();
      THEN ("The length should be 13.0f.") {
	REQUIRE (13.0f == Approx (len));
      }
    }
  }

  GIVEN ("A vector initialized to (-3.0f, -4.0f, -12.0f).") {
    Vector3 v (-3.0f, -4.0f, -12.0f);
    WHEN ("I find its length.") {
      float len = v.length ();
      THEN ("The length should still be 13.0f.") {
	REQUIRE (13.0f == Approx (len));
      }
    }
  }

  GIVEN ("The zero vector.") {
    Vector3 v;
    WHEN ("I find its length.") {
      float len = v.length ();
      THEN ("The length should be 0.0f.") {
	REQUIRE (0.0f == Approx (len));
      }
    }
  }
}

SCENARIO ("Vector3 normalize.", "[Vector3][A04]") {
  GIVEN ("A vector initialized to (3.0f, 4.0f, 12.0f).") {
    Vector3 v (3.0f, 4.0f, 12.0f);
    WHEN ("I normalize it.") {
      v.normalize ();
      THEN ("Each component should be divided by the length, 13.") {
	REQUIRE (0.2307692f == Approx (v.m_x));
	REQUIRE (0.3076923f == Approx (v.m_y));
	REQUIRE (0.9230769f == Approx (v.m_z));
      }
      THEN ("The length should be 1.0f.") {
	REQUIRE (1.0f == Approx (v.length ()));
      }
    }
  }
}

SCENARIO ("Vector3 compound addition.", "[Vector3][A04]") {
  GIVEN ("Two vectors initialized to (1.5f, -2.0f, 3.0f) and (0.5f, 4.0f, -1.0f).") {
    Vector3 v1 (1.5f, -2.0f, 3.0f);
    Vector3 v2 (0.5f, 4.0f, -1.0f);
    WHEN ("I add the second to the first.") {
      Vector3& r = v1 += v2;
      THEN ("The first should be (2.0f, 2.0f, 2.0f).") {
	REQUIRE (2.0f == Approx (v1.m_x));
	REQUIRE (2.0f == Approx (v1.m_y));
	REQUIRE (2.0f == Approx (v1.m_z));
      }
      THEN ("The second should be unchanged.") {
	REQUIRE (Vector3 (0.5f, 4.0f, -1.0f) == v2);
      }
      THEN ("The first vector should have been returned.") {
	REQUIRE (&v1 == &r);
      }
    }
  }
}

SCENARIO ("Vector3 compound subtraction.", "[Vector3][A04]") {
  GIVEN ("Two vectors initialized to (1.5f, -2.0f, 3.0f) and (0.5f, 4.0f, -1.0f).") {
    Vector3 v1 (1.5f, -2.0f, 3.0f);
    Vector3 v2 (0.5f, 4.0f, -1.0f);
    WHEN ("I subtract the second from the first.") {
      Vector3& r = v1 -= v2;
      THEN ("The first should be (1.0f, -6.0f, 4.0f).") {
	REQUIRE (1.0f == Approx (v1.m_x));
	REQUIRE (-6.0f == Approx (v1.m_y));
	REQUIRE (4.0f == Approx (v1.m_z));
      }
      THEN ("The second should be unchanged.") {
	REQUIRE (Vector3 (0.5f, 4.0f, -1.0f) == v2);
      }
      THEN ("The first vector should have been returned.") {
	REQUIRE (&v1 == &r);
      }
    }
  }
}

SCENARIO ("Vector3 compound multiplication.", "[Vector3][A04]") {
  GIVEN ("A vector initialized to (1.5f, -2.0f, 3.0f).") {
    Vector3 v (1.5f, -2.0f, 3.0f);
    WHEN ("I multiply it by 2.5f.") {
      Vector3& r = v *= 2.5f;
      THEN ("It should be (3.75f, -5.0f, 7.5f).") {
	REQUIRE (3.75f == Approx (v.m_x));
	REQUIRE (-5.0f == Approx (v.m_y));
	REQUIRE (7.5f == Approx (v.m_z));
      }
      THEN ("The vector should have been returned.") {
	REQUIRE (&v == &r);
      }
    }
  }
}

SCENARIO ("Vector3 compound division.", "[Vector3][A04]") {
  GIVEN ("A vector initialized to (1.5f, -2.0f, 3.0f).") {
    Vector3 v (1.5f, -2.0f, 3.0f);
    WHEN ("I divide it by 2.0f.") {
      Vector3& r = v /= 2.0f;
      THEN ("It should be (0.75f, -1.0f, 1.5f).") {
	REQUIRE (0.75f == Approx (v.m_x));
	REQUIRE (-1.0f == Approx (v.m_y));
	REQUIRE (1.5f == Approx (v.m_z));
      }
      THEN ("The vector should have been returned.") {
	REQUIRE (&v == &r);
      }
    }
  }
}

SCENARIO ("Vector3 addition.", "[Vector3][A04]") {
  GIVEN ("Two vectors initialized to (1.5f, -2.0f, 3.0f) and (0.5f, 4.0f, -1.0f).") {
    Vector3 v1 (1.5f, -2.0f, 3.0f);
    Vector3 v2 (0.5f, 4.0f, -1.0f);
    WHEN ("I add them.") {
      Vector3 sum = v1 + v2;
      THEN ("The sum should be (2.0f, 2.0f, 2.0f).") {
	REQUIRE (2.0f == Approx (sum.m_x));
	REQUIRE (2.0f == Approx (sum.m_y));
	REQUIRE (2.0f == Approx (sum.m_z));
      }
      THEN ("The original vectors should be unchanged.") {
	REQUIRE (Vector3 (1.5f, -2.0f, 3.0f) == v1);
	REQUIRE (Vector3 (0.5f, 4.0f, -1.0f) == v2);
      }
    }
  }
}

SCENARIO ("Vector3 subtraction.", "[Vector3][A04]") {
  GIVEN ("Two vectors initialized to (1.5f, -2.0f, 3.0f) and (0.5f, 4.0f, -1.0f).") {
    Vector3 v1 (1.5f, -2.0f, 3.0f);
    Vector3 v2 (0.5f, 4.0f, -1.0f);
    WHEN ("I subtract the second from the first.") {
      Vector3 diff = v1 - v2;
      THEN ("The difference should be (1.0f, -6.0f, 4.0f).") {
	REQUIRE (1.0f == Approx (diff.m_x));
	REQUIRE (-6.0f == Approx (diff.m_y));
	REQUIRE (4.0f == Approx (diff.m_z));
      }
      THEN ("The original vectors should be unchanged.") {
	REQUIRE (Vector3 (1.5f, -2.0f, 3.0f) == v1);
	REQUIRE (Vector3 (0.5f, 4.0f, -1.0f) == v2);
      }
    }
  }
}

SCENARIO ("Vector3 unary negation.", "[Vector3][A04]") {
  GIVEN ("A vector initialized to (1.5f, -2.0f, 3.0f).") {
    Vector3 v (1.5f, -2.0f, 3.0f);
    WHEN ("I apply unary minus to it.") {
      Vector3 n = -v;
      THEN ("The result should be (-1.5f, 2.0f, -3.0f).") {
	REQUIRE (-1.5f == Approx (n.m_x));
	REQUIRE (2.0f == Approx (n.m_y));
	REQUIRE (-3.0f == Approx (n.m_z));
      }
      THEN ("The original vector should be unchanged.") {
	REQUIRE (Vector3 (1.5f, -2.0f, 3.0f) == v);
      }
    }
  }
}

SCENARIO ("Vector3 scalar multiplication.", "[Vector3][A04]") {
  GIVEN ("A vector initialized to (1.5f, -2.0f, 3.0f).") {
    Vector3 v (1.5f, -2.0f, 3.0f);
    WHEN ("I multiply 2.5f by it.") {
      Vector3 p = 2.5f * v;
      THEN ("The result should be (3.75f, -5.0f, 7.5f).") {
	REQUIRE (3.75f == Approx (p.m_x));
	REQUIRE (-5.0f == Approx (p.m_y));
	REQUIRE (7.5f == Approx (p.m_z));
      }
      THEN ("The original vector should be unchanged.") {
	REQUIRE (Vector3 (1.5f, -2.0f, 3.0f) == v);
      }
    }
    WHEN ("I multiply it by 2.5f.") {
      Vector3 p = v * 2.5f;
      THEN ("The result should be (3.75f, -5.0f, 7.5f).") {
	REQUIRE (3.75f == Approx (p.m_x));
	REQUIRE (-5.0f == Approx (p.m_y));
	REQUIRE (7.5f == Approx (p.m_z));
      }
      THEN ("The original vector should be unchanged.") {
	REQUIRE (Vector3 (1.5f, -2.0f, 3.0f) == v);
      }
    }
  }
}

SCENARIO ("Vector3 scalar division.", "[Vector3][A04]") {
  GIVEN ("A vector initialized to (1.5f, -2.0f, 3.0f).") {
    Vector3 v (1.5f, -2.0f, 3.0f);
    WHEN ("I divide it by 2.0f.") {
      Vector3 q = v / 2.0f;
      THEN ("The result should be (0.75f, -1.0f, 1.5f).") {
	REQUIRE (0.75f == Approx (q.m_x));
	REQUIRE (-1.0f == Approx (q.m_y));
	REQUIRE (1.5f == Approx (q.m_z));
      }
      THEN ("The original vector should be unchanged.") {
	REQUIRE (Vector3 (1.5f, -2.0f, 3.0f) == v);
      }
    }
  }
}

SCENARIO ("Vector3 stream insertion.", "[Vector3][A04]") {
  GIVEN ("A vector initialized with (4.3, 102345, and -1.2).") {
    Vector3 v(4.3f, 102345.0f, -1.2f);
    WHEN ("I insert it into an output stream.") {
      std::stringstream out;
      std::ostream& r = out << v;
      THEN ("It should have included each component with a precision of 2 and field width of 10.") {
	REQUIRE ("      4.30 102345.00     -1.20" == out.str ());
      }
      THEN ("The original stream should have been returned.") {
	REQUIRE (&out == &r);
      }
    }
  }
}

SCENARIO ("Vector3 equality.", "[Vector3][A04]") {
  GIVEN ("A vector initialized with (1.2, 3.4, and 0.1).") {
    Vector3 v1(1.2f, 3.4f, 0.1f);
    WHEN ("I compare with a vector initialized with (1.2, 3.4, and 0.1000000001).") {
      Vector3 v2(1.2f, 3.4f, 0.1000000001f);
      bool equal = v1 == v2;
      THEN ("They should be equal.") {
	REQUIRE (true == equal);
      }
    }
    WHEN ("I compare with a vector initialized with (1.2, 3.4, and 0.101).") {
      Vector3 v3(1.2f, 3.4f, 0.101f);
      bool equal = v1 == v3;
      THEN ("They should not be equal.") {
	REQUIRE (false == equal);
      }
    }
    WHEN ("I compare with a vector that differs only in the x component.") {
      Vector3 v4(1.3f, 3.4f, 0.1f);
      THEN ("They should not be equal.") {
	REQUIRE (false == (v1 == v4));
      }
    }
    WHEN ("I compare with a vector that differs only in the y component.") {
      Vector3 v5(1.2f, 3.5f, 0.1f);
      THEN ("They should not be equal.") {
	REQUIRE (false == (v1 == v5));
      }
    }
  }
}
