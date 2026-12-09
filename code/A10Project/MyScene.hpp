/// \file MyScene.hpp
/// \brief Declaration of MyScene class and any associated global functions.
/// \author Calvin Becker
/// \version A10

#ifndef MYSCENE_HPP
#define MYSCENE_HPP

#include <vector>

#include "Mesh.hpp"
#include "OpenGLContext.hpp"
#include "Scene.hpp"
#include "ShaderProgram.hpp"
#include "Transform.hpp"
#include "Vector3.hpp"

/// \brief One part of a hierarchical model, and the joint that attaches it
///   to its parent.
///
/// Every part of the avatar was modeled in the same space (the origin is on
///   the ground between the feet), so a part's local transform is just a
///   rotation about its joint: T(pivot) * R(angle, axis) * T(-pivot).  Its
///   world transform is its parent's world transform times that, so moving
///   or turning a parent moves and turns all of its children with it.
struct Joint
{
  /// \brief The Mesh drawn for this part (owned by the Scene, not by this).
  Mesh* mesh = nullptr;
  /// \brief The point this part rotates about, in model coordinates.
  Vector3 pivot;
  /// \brief The axis this part rotates about, in model coordinates.
  Vector3 axis = Vector3 (1.0f, 0.0f, 0.0f);
  /// \brief How far this part is currently rotated, in degrees.
  float angleDegrees = 0.0f;
  /// \brief The parts attached to this one.
  std::vector<Joint*> children;
};

/// \brief The specific Scene that this program displays.
class MyScene : public Scene
{
public:

    /// \brief Constructs the Scene, building every Mesh in it.
    /// \param context A pointer to an object through which the Meshes will be
    ///   able to make OpenGL calls.
    /// \param colorsShader The ShaderProgram that should be used for Meshes
    ///   that provide their own color information.
    /// \param normalsShader The ShaderProgram that should be used for Meshes
    ///   that provide normal vectors.
    /// \post This Scene contains a prepared Mesh for each object in the world.
    MyScene (OpenGLContext* context, ShaderProgram* colorsShader,
             ShaderProgram* normalsShader);

    /// \brief Destructs this MyScene.
    /// \post Every Mesh that was part of this Scene has been freed.
    virtual
    ~MyScene () = default;

    /// \brief Copy constructor removed because you shouldn't be copying Scenes.
    MyScene (const MyScene&) = delete;

    /// \brief Assignment operator removed because you shouldn't be assigning
    ///   Scenes.
    void
    operator= (const MyScene&) = delete;

    /// \brief Animates the Scene.
    /// \param[in] deltaTime The number of seconds since the previous update.
    /// \post The avatar has walked a little farther around its circle, its
    ///   joints have been set for this moment in its walk cycle, and every
    ///   part's world transform has been recomputed from the hierarchy.
    void
    update (double deltaTime);

private:

    /// \brief Sets the world transform of a Joint's Mesh and, recursively,
    ///   of all of its children.
    /// \param[in] joint The part to place.
    /// \param[in] parentWorld The world transform of joint's parent (or, for
    ///   the root, of the whole model).
    void
    updateJoint (Joint& joint, const Transform& parentWorld);

    /// \brief The avatar's parts.  The body is the root of the hierarchy and
    ///   the other five are its children.
    Joint m_body;
    Joint m_head;
    Joint m_rightArm;
    Joint m_leftArm;
    Joint m_rightLeg;
    Joint m_leftLeg;

    /// \brief Seconds since the Scene was created, which drives the walk.
    double m_time = 0.0;
};

#endif//MYSCENE_HPP