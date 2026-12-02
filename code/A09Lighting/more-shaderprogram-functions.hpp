// This file contains functions that should be added to your ShaderProgram
//   class.  All three should be public.
// Don't actually put this file into your project -- just copy from it.
// You will also need to #include "Vector3.hpp" in ShaderProgram.hpp.


  /// \brief Sets the value of a uniform 3-D vector of floats.
  /// \param[in] uniform The name of the uniform.
  /// \param[in] value The vector to use.
  /// \pre This ShaderProgram is enabled.
  /// \post If an attached shader has declared the uniform variable, it now
  ///   holds value.  (If none has, nothing happens.)
  void
  setUniformVector3 (const std::string& uniform, const Vector3& value);

  /// \brief Sets the value of a uniform float.
  /// \param[in] uniform The name of the uniform.
  /// \param[in] value The number to use.
  /// \pre This ShaderProgram is enabled.
  /// \post If an attached shader has declared the uniform variable, it now
  ///   holds value.  (If none has, nothing happens.)
  void
  setUniformFloat (const std::string& uniform, float value);

  /// \brief Sets the value of a uniform int.
  /// \param[in] uniform The name of the uniform.
  /// \param[in] value The number to use.
  /// \pre This ShaderProgram is enabled.
  /// \post If an attached shader has declared the uniform variable, it now
  ///   holds value.  (If none has, nothing happens.)
  void
  setUniformInt (const std::string& uniform, int value);
