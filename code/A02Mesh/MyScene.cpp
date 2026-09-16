/// \file MyScene.cpp
/// \brief Implementation of the MyScene class.
/// \author Calvin Becker
/// \version A02

#include <memory>
#include <vector>

#include "Mesh.hpp"
#include "MyScene.hpp"

MyScene::MyScene (OpenGLContext* context)
  : Scene ()
{
  // 1. Create a new Mesh object (this handles genVertexArrays and genBuffers)
  std::unique_ptr<Mesh> triangleMesh = std::make_unique<Mesh> (context);

  // 2. Define the triangle's vertices (X, Y, Z, R, G, B)
  std::vector<float> triVertices {
      0.0f, 5.0f, 0.0f,
      1.0f, 0.0f, 0.0f,
      -5.0f, -5.0f, 0.0f,
      0.0f, 1.0f, 0.0f,
      5.0f, -5.0f, 0.0f,
      0.0f, 0.0f, 1.0f
  };

  // 3. Give the data to the mesh, and tell it to send it to the GPU
  triangleMesh->addGeometry (triVertices);
  triangleMesh->prepareVao ();

  // 4. Hand the mesh to the Scene we are, which takes ownership of it
  add ("triangle", std::move (triangleMesh));
}