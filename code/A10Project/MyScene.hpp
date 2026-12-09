/// \file MyScene.hpp
/// \brief Declaration of MyScene class and any associated global functions.
/// \author Calvin Becker
/// \version A09

#ifndef MYSCENE_HPP
#define MYSCENE_HPP

#include "OpenGLContext.hpp"
#include "Scene.hpp"
#include "ShaderProgram.hpp"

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

};

#endif//MYSCENE_HPP