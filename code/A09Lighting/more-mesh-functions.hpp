// This file contains a function that should be added to your Mesh class.
// Don't actually put this file into your project -- just copy from it.


// This one should be protected:


  /// \brief Sets any uniforms that are specific to this kind of Mesh.
  /// \param[in] shader The ShaderProgram that this Mesh is drawn with.
  /// \pre shader is enabled.
  /// \post A plain Mesh has no uniforms of its own, so nothing has happened.
  ///   Subclasses may override this to set their own uniforms.
  /// This should only be called from the middle of draw().
  virtual void
  setUniforms (ShaderProgram* shader);
