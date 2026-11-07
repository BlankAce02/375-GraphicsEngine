/// \file MyScene.cpp
/// \brief Implementation of the MyScene class.
/// \author Calvin Becker
/// \version A06
///
/// The scene is a 3d four pointed star with some cubes orbiting it

#include <memory>

#include <glm/vec3.hpp>

#include "Mesh.hpp"
#include "MyScene.hpp"
#include "Primitives.hpp"

MyScene::MyScene (OpenGLContext* context)
  : Scene ()
{
    // 1.  Cool spikey cube star thing: a 4 triangle square front and rear with a
    //     pyramid pointing in the +Y, +X, -Y, and -X directions.
    std::unique_ptr<Mesh> star = std::make_unique<Mesh> (context);
    std::vector<float> FrontSquare {
        //-Y Triangle
        -1.0f, -1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        1.0f, -1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        0.0f, 0.0f, 1.0f,
        0.0f, 1.0f, 0.75f,
        //+X Triangle
        1.0f, -1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        0.0f, 0.0f, 1.0f,
        0.0f, 1.0f, 0.75f,
        //+Y Triangle
        1.0f, 1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        -1.0f, 1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        0.0f, 0.0f, 1.0f,
        0.0f, 1.0f, 0.75f,
        //-X Triangle
        -1.0f, 1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        -1.0f, -1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        0.0f, 0.0f, 1.0f,
        0.0f, 1.0f, 0.75f,
    };
    star->addGeometry (FrontSquare);
    std::vector<float> RearSquare {
        //-Y Triangle
        1.0f, -1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        -1.0f, -1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        0.0f, 0.0f, -1.0f,
        0.0f, 1.0f, 0.75f,
        //-X Triangle
        -1.0f, -1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        -1.0f, 1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        0.0f, 0.0f, -1.0f,
        0.0f, 1.0f, 0.75f,
        //+Y Triangle
        -1.0f, 1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        1.0f, 1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        0.0f, 0.0f, -1.0f,
        0.0f, 1.0f, 0.75f,
        //+X Triangle
        1.0f, 1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        1.0f, -1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        0.0f, 0.0f, -1.0f,
        0.0f, 1.0f, 0.75f,
    };
    star->addGeometry (RearSquare);
    std::vector<float> TopPyramid {
        //Front Triangle
        -1.0f, 1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        0.0f, 3.0f, 0.0f,
        1.0f, 0.0f, 1.0f,
        //Right Triangle
        1.0f, 1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        1.0f, 1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        0.0f, 3.0f, 0.0f,
        1.0f, 0.0f, 1.0f,
        //Rear Triangle
        1.0f, 1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        -1.0f, 1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        0.0f, 3.0f, 0.0f,
        1.0f, 0.0f, 1.0f,
        //Left Triangle
        -1.0f, 1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        -1.0f, 1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        0.0f, 3.0f, 0.0f,
        1.0f, 0.0f, 1.0f,
    };
    star->addGeometry (TopPyramid);
    std::vector<float> RightPyramid {
        //Front Triangle
        1.0f, 1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        1.0f, -1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        3.0f, 0.0f, 0.0f,
        1.0f, 0.0f, 1.0f,
        //Bottom Triangle
        1.0f, -1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        1.0f, -1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        3.0f, 0.0f, 0.0f,
        1.0f, 0.0f, 1.0f,
        //Rear Triangle
        1.0f, -1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        1.0f, 1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        3.0f, 0.0f, 0.0f,
        1.0f, 0.0f, 1.0f,
        //Top Triangle
        1.0f, 1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        3.0f, 0.0f, 0.0f,
        1.0f, 0.0f, 1.0f,
    };
    star->addGeometry (RightPyramid);
    std::vector<float> BottomPyramid {
        //Front Triangle
        1.0f, -1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        -1.0f, -1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        0.0f, -3.0f, 0.0f,
        1.0f, 0.0f, 1.0f,
        //Right Triangle
        1.0f, -1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        1.0f, -1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        0.0f, -3.0f, 0.0f,
        1.0f, 0.0f, 1.0f,
        //Rear Triangle
        -1.0f, -1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        1.0f, -1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        0.0f, -3.0f, 0.0f,
        1.0f, 0.0f, 1.0f,
        //Left Triangle
        -1.0f, -1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        -1.0f, -1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        0.0f, -3.0f, 0.0f,
        1.0f, 0.0f, 1.0f,
    };
    star->addGeometry (BottomPyramid);
    std::vector<float> LeftPyramid {
        //Front Triangle
        -1.0f, -1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        -1.0f, 1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        -3.0f, 0.0f, 0.0f,
        1.0f, 0.0f, 1.0f,
        //Bottom Triangle
        -1.0f, -1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        -1.0f, -1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        -3.0f, 0.0f, 0.0f,
        1.0f, 0.0f, 1.0f,
        //Rear Triangle
        -1.0f, 1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        -1.0f, -1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        -3.0f, 0.0f, 0.0f,
        1.0f, 0.0f, 1.0f,
        //Top Triangle
        -1.0f, 1.0f, 1.0f,
        0.0f, 1.0f, 1.0f,
        -1.0f, 1.0f, -1.0f,
        0.0f, 1.0f, 1.0f,
        -3.0f, 0.0f, 0.0f,
        1.0f, 0.0f, 1.0f
    };
    star->addGeometry (LeftPyramid);
    star->prepareVao ();
    // Turn the star so its points sit between the orbiting cubes.
    star->yaw (45.0f);
    add ("star", std::move (star));

    // 2. A collection of cubes orbiting the star thing
    std::unique_ptr<Mesh> orbit = std::make_unique<Mesh> (context);
    // Orbit +Z
    orbit->addGeometry (makeCube (glm::vec3 (0.0f, 0.0f, 4.0f), 0.75f, glm::vec3 (0.7f, 0.6f, 1.0f)));
    // Orbit +Z+X
    orbit->addGeometry (makeCube (glm::vec3 (2.83f, 0.0f, 2.83f), 0.75f, glm::vec3 (0.7f, 0.6f, 1.0f)));
    // Orbit +X
    orbit->addGeometry (makeCube (glm::vec3 (4.0f, 0.0f, 0.0f), 0.75f, glm::vec3 (0.7f, 0.6f, 1.0f)));
    // Orbit -Z+X
    orbit->addGeometry (makeCube (glm::vec3 (2.83f, 0.0f, -2.83f), 0.75f, glm::vec3 (0.7f, 0.6f, 1.0f)));
    // Orbit -Z
    orbit->addGeometry (makeCube (glm::vec3 (0.0f, 0.0f, -4.0f), 0.75f, glm::vec3 (0.7f, 0.6f, 1.0f)));
    // Orbit -Z-X
    orbit->addGeometry (makeCube (glm::vec3 (-2.83f, 0.0f, -2.83f), 0.75f, glm::vec3 (0.7f, 0.6f, 1.0f)));
    // Orbit -X
    orbit->addGeometry (makeCube (glm::vec3 (-4.0f, 0.0f, 0.0f), 0.75f, glm::vec3 (0.7f, 0.6f, 1.0f)));
    // Orbit +Z-X
    orbit->addGeometry (makeCube (glm::vec3 (-2.83f, 0.0f, 2.83f), 0.75f, glm::vec3 (0.7f, 0.6f, 1.0f)));
    orbit->prepareVao ();
    // Tilt the ring of cubes so it orbits at an angle.
    orbit->roll (20.0f);
    add ("orbit", std::move (orbit));
}