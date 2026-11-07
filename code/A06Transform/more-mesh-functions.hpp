// This file contains functions that should be added to your Mesh class.
// Don't actually put this file into your project -- just copy from it.

  /// \brief Gets the mesh's world matrix.
  /// \return The world matrix.
  Transform
  getWorld () const;

  /// \brief Moves the mesh right (locally).
  /// \param[in] distance The distance to move the mesh.
  /// \post The mesh has been moved.
  void
  moveRight (float distance);

  /// \brief Moves the mesh up (locally).
  /// \param[in] distance The distance to move the mesh.
  /// \post The mesh has been moved.
  void
  moveUp (float distance);

  /// \brief Moves the mesh back (locally).
  /// \param[in] distance The distance to move the mesh.
  /// \post The mesh has been moved.
  void
  moveBack (float distance);

  /// \brief Moves the mesh in some world direction.
  /// \param[in] distance How far to move the mesh.
  /// \param[in] worldDirection The (world) direction to move the mesh in.
  /// \post The mesh has been moved.
  void
  moveWorld (float distance, const Vector3& worldDirection);

  /// \brief Rotates the mesh around its own local right axis.
  /// \param[in] angleDegrees How much to rotate.
  /// \post The mesh has been rotated.
  void
  pitch (float angleDegrees);

  /// \brief Rotates the mesh around its own local up axis.
  /// \param[in] angleDegrees How much to rotate.
  /// \post The mesh has been rotated.
  void
  yaw (float angleDegrees);

  /// \brief Rotates the mesh around its own local back axis.
  /// \param[in] angleDegrees How much to rotate.
  /// \post The mesh has been rotated.
  void
  roll (float angleDegrees);

  /// \brief Rotates the mesh around some local direction.
  /// \param[in] angleDegrees How much to rotate.
  /// \param[in] axis The (local) direction to rotate around.
  /// \post The mesh has been rotated.
  void
  rotateLocal (float angleDegrees, const Vector3& axis);

  /// \brief Rotates the mesh around some world direction, through the world
  ///   origin.  (A mesh that is not at the origin will orbit it.)
  /// \param[in] angleDegrees How much to rotate.
  /// \param[in] axis The (world) direction to rotate around.
  /// \post The mesh has been rotated, and its position has moved around the
  ///   world origin.
  void
  rotateWorld (float angleDegrees, const Vector3& axis);

  /// \brief Aligns the mesh with the world Y axis.
  /// \post The mesh's local up axis is (0, 1, 0).
  /// \post The mesh's local right and back axes are perpendicular to each other
  ///   and to its local up axis.
  void
  alignWithWorldY ();

  /// \brief Scales the mesh (locally).
  /// \param[in] scale The amount to scale.
  /// \post The mesh has been scaled.
  void
  scaleLocal (float scale);

  /// \brief Scales the mesh (locally).
  /// \param[in] scaleX the amount to scale in the local right direction.
  /// \param[in] scaleY The amount to scale in the local up direction.
  /// \param[in] scaleZ The amount to scale in the local back direction.
  /// \post The mesh has been scaled.
  void
  scaleLocal (float scaleX, float scaleY, float scaleZ);
    




