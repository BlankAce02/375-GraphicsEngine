/// \file MyScene.cpp
/// \brief Implementation of the MyScene class.
/// \author Calvin Becker
/// \version A09
///
/// The scene is a 3d four pointed star with some cubes orbiting it, a row of
///   four cubes showing off the different coloring/lighting approaches, and an
///   imported bear model, lit by a directional light, a point light, and a
///   spot light.

#include <memory>


#include <cmath>
#include <numbers>
#include <vector>

#include "ColorsMesh.hpp"
#include "Geometry.hpp"
#include "LightSource.hpp"
#include "Material.hpp"
#include "Mesh.hpp"
#include "MyScene.hpp"
#include "NormalsMesh.hpp"
#include "Primitives.hpp"
#include "TexturedMesh.hpp"

MyScene::MyScene (OpenGLContext* context, ShaderProgram* colorsShader,
                  ShaderProgram* normalsShader)
  : Scene ()
{
    setLightingShader (normalsShader);
    // Daytime: strong ambient so no side of the character is in full shadow.
    setAmbientIntensity (Vector3 (0.45f, 0.45f, 0.45f));

    // The sun: high, in front, and a little to the right.
    addLight (std::make_unique<DirectionalLightSource> (
        Vector3 (0.7f, 0.7f, 0.65f),      // intensity (slightly warm)
        Vector3 (-0.4f, -1.0f, -0.5f)));  // direction the light travels

    // Sky fill: a cooler, dimmer light from behind and the other side, so
    //   the back and left of the character are lit too.
    addLight (std::make_unique<DirectionalLightSource> (
        Vector3 (0.35f, 0.38f, 0.45f),    // intensity (slightly blue)
        Vector3 (0.5f, -0.3f, 0.8f)));    // direction the light travels


    // 1. My Minecraft Avatar model: a character built from my own skin in
    //    Blockbench and exported as an OBJ.  The file alternates each body
    //    part with its outer overlay layer (part, layer, part, ...), so only
    //    the six body parts (even mesh numbers) are loaded.  Each part is a
    //    separate TexturedMesh so it can move on its own; together they form
    //    a hierarchy, with the body as the root and the head, arms, and legs
    //    as its children, each rotating about its own joint (neck, shoulder,
    //    or hip).  The skin is pixel art, so its texture uses nearest-neighbor
    //    filtering to stay sharp instead of blurring.
    const std::string BODY_PARTS[] = {"head", "body", "rightArm", "leftArm", "rightLeg", "leftLeg"};
    for (unsigned int meshNum = 0; meshNum < 12; meshNum+=2)
    {
      std::unique_ptr<TexturedMesh> avatar = std::make_unique<TexturedMesh> (
        context, normalsShader, "models/MineCraftSkin/model.obj", meshNum);
      avatar->prepareVao ();
      // Minecraft skins are pixel art: sample the nearest texel instead of
      //   blending neighbors, so each skin pixel stays a crisp square.
      if (avatar->getTexture () != nullptr)
      {
        context->bindTexture (GL_TEXTURE_2D, avatar->getTexture ()->getId ());
        context->texParameteri (GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        context->texParameteri (GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
      }
      // (Where each part goes is set every frame by the hierarchy in update.)
      add (BODY_PARTS[meshNum/2], std::move (avatar));
    }

    // Build the hierarchy.  Pivots are the joints in model units (Blockbench
    //   pixels / 16): neck at y = 24 px, shoulders at x = +-5, y = 22 px, and
    //   hips at x = +-1.9, y = 12 px.  The right side is +x in this model.
    m_body.mesh = getMesh ("body");
    m_body.pivot = Vector3 (0.0f, 0.75f, 0.0f);

    m_head.mesh = getMesh ("head");
    m_head.pivot = Vector3 (0.0f, 1.5f, 0.0f);
    m_head.axis = Vector3 (0.0f, 1.0f, 0.0f);       // the head turns side to side

    m_rightArm.mesh = getMesh ("rightArm");
    m_rightArm.pivot = Vector3 (0.3125f, 1.375f, 0.0f);
    m_leftArm.mesh = getMesh ("leftArm");
    m_leftArm.pivot = Vector3 (-0.3125f, 1.375f, 0.0f);

    m_rightLeg.mesh = getMesh ("rightLeg");
    m_rightLeg.pivot = Vector3 (0.11875f, 0.75f, 0.0f);
    m_leftLeg.mesh = getMesh ("leftLeg");
    m_leftLeg.pivot = Vector3 (-0.11875f, 0.75f, 0.0f);

    m_body.children = {&m_head, &m_rightArm, &m_leftArm, &m_rightLeg, &m_leftLeg};

    // Place everything once so the first frame is already correct.
    update (0.0);

    // 2. A grass-green floor: one big square, level with the character's feet.
    std::unique_ptr<TexturedMesh> floor = std::make_unique<TexturedMesh> (
      context, normalsShader, "models/quad/quad.obj", 0);
    floor->prepareVao ();
    floor->setMaterial (Material (
      Vector3 (0.35f, 0.65f, 0.25f),   // ambient
      Vector3 (0.35f, 0.65f, 0.25f),   // diffuse
      Vector3 (0.05f, 0.05f, 0.05f),   // specular (grass isn't shiny)
      10.0f,                           // specular power
      Vector3 (0.0f, 0.0f, 0.0f)));    // emissive
    floor->moveWorld (-3.0f, Vector3 (0.0f, 1.0f, 0.0f));  // the feet are at y = -3
    floor->scaleLocal (40.0f);
    add ("floor", std::move (floor));


    /*Old Scene// 0. Lighting.  Every lit Mesh is drawn with the normals shader, so that
    //    is where the Scene sends its light information.
    setLightingShader (normalsShader);
    setAmbientIntensity (Vector3 (0.35f, 0.35f, 0.35f));

    // A dim white "sun" shining down, away from the camera, and a bit left.
    addLight (std::make_unique<DirectionalLightSource> (
        Vector3 (0.7f, 0.7f, 0.7f),     // intensity
        Vector3 (-0.3f, -1.0f, -0.6f)));  // direction the light travels

    // A warm bulb above and in front of the row of cubes.
    addLight (std::make_unique<PointLightSource> (
        Vector3 (0.8f, 0.75f, 0.7f),     // intensity
        Vector3 (0.0f, 4.0f, 8.0f),     // position
        Vector3 (1.0f, 0.02f, 0.005f)));  // k_c, k_l, k_q

    // A white spot light in front of the bear, aimed at its chest.
    addLight (std::make_unique<SpotLightSource> (
        Vector3 (0.6f, 0.6f, 0.6f),     // intensity
        Vector3 (5.5f, -0.5f, 6.0f),    // position
        Vector3 (1.0f, 0.01f, 0.002f),  // k_c, k_l, k_q
        Vector3 (0.0f, 0.0f, -1.0f),    // direction the cone points
        25.0f,                          // cutoff angle, in degrees
        30.0f));                        // falloff

    
    // 1.  Cool spikey cube star thing: a 4 triangle square front and rear with a
    //     pyramid pointing in the +Y, +X, -Y, and -X directions.
    std::unique_ptr<Mesh> star = std::make_unique<ColorsMesh> (context, colorsShader);
    // Every piece is collected into one vector so they can be indexed together.
    std::vector<float> starGeometry;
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
    starGeometry.insert (starGeometry.end (), FrontSquare.begin (), FrontSquare.end ());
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
    starGeometry.insert (starGeometry.end (), RearSquare.begin (), RearSquare.end ());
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
    starGeometry.insert (starGeometry.end (), TopPyramid.begin (), TopPyramid.end ());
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
    starGeometry.insert (starGeometry.end (), RightPyramid.begin (), RightPyramid.end ());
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
    starGeometry.insert (starGeometry.end (), BottomPyramid.begin (), BottomPyramid.end ());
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
    starGeometry.insert (starGeometry.end (), LeftPyramid.begin (), LeftPyramid.end ());
    addIndexedGeometry (*star, starGeometry, star->getFloatsPerVertex ());
    star->prepareVao ();
    // Turn the star so its points sit between the orbiting cubes.
    star->yaw (45.0f);
    add ("star", std::move (star));

    // 2. A collection of cubes orbiting the star thing
    std::unique_ptr<Mesh> orbit = std::make_unique<ColorsMesh> (context, colorsShader);
    // Every cube is collected into one vector so they can be indexed together.
    std::vector<float> orbitGeometry;
    auto addToOrbit = [&orbitGeometry] (const std::vector<float>& cube)
    {
        orbitGeometry.insert (orbitGeometry.end (), cube.begin (), cube.end ());
    };
    // Orbit +Z
    addToOrbit (makeCube (Vector3 (0.0f, 0.0f, 4.0f), 0.75f, Vector3 (0.7f, 0.6f, 1.0f)));
    // Orbit +Z+X
    addToOrbit (makeCube (Vector3 (2.83f, 0.0f, 2.83f), 0.75f, Vector3 (0.7f, 0.6f, 1.0f)));
    // Orbit +X
    addToOrbit (makeCube (Vector3 (4.0f, 0.0f, 0.0f), 0.75f, Vector3 (0.7f, 0.6f, 1.0f)));
    // Orbit -Z+X
    addToOrbit (makeCube (Vector3 (2.83f, 0.0f, -2.83f), 0.75f, Vector3 (0.7f, 0.6f, 1.0f)));
    // Orbit -Z
    addToOrbit (makeCube (Vector3 (0.0f, 0.0f, -4.0f), 0.75f, Vector3 (0.7f, 0.6f, 1.0f)));
    // Orbit -Z-X
    addToOrbit (makeCube (Vector3 (-2.83f, 0.0f, -2.83f), 0.75f, Vector3 (0.7f, 0.6f, 1.0f)));
    // Orbit -X
    addToOrbit (makeCube (Vector3 (-4.0f, 0.0f, 0.0f), 0.75f, Vector3 (0.7f, 0.6f, 1.0f)));
    // Orbit +Z-X
    addToOrbit (makeCube (Vector3 (-2.83f, 0.0f, 2.83f), 0.75f, Vector3 (0.7f, 0.6f, 1.0f)));
    addIndexedGeometry (*orbit, orbitGeometry, orbit->getFloatsPerVertex ());
    orbit->prepareVao ();
    // Tilt the ring of cubes so it orbits at an angle.
    orbit->roll (20.0f);
    add ("orbit", std::move (orbit));

    // 3. A row of four unit cubes above the star, comparing the ways a Mesh
    //    can get its colors.  From left to right: random face colors, random
    //    vertex colors, computed face normals, and computed vertex normals.
    std::vector<Triangle> cubeFaces = buildCube ();
    const float CUBE_ROW_HEIGHT = 4.5f;

    std::unique_ptr<Mesh> faceColorsCube = std::make_unique<ColorsMesh> (context, colorsShader);
    addIndexedGeometry (*faceColorsCube,
                        dataWithFaceColors (cubeFaces, generateRandomFaceColors (cubeFaces)),
                        faceColorsCube->getFloatsPerVertex ());
    faceColorsCube->prepareVao ();
    faceColorsCube->moveWorld (-4.5f, Vector3 (1.0f, 0.0f, 0.0f));
    faceColorsCube->moveWorld (CUBE_ROW_HEIGHT, Vector3 (0.0f, 1.0f, 0.0f));
    add ("cube1FaceColors", std::move (faceColorsCube));

    std::unique_ptr<Mesh> vertexColorsCube = std::make_unique<ColorsMesh> (context, colorsShader);
    addIndexedGeometry (*vertexColorsCube,
                        dataWithVertexColors (cubeFaces, generateRandomVertexColors (cubeFaces)),
                        vertexColorsCube->getFloatsPerVertex ());
    vertexColorsCube->prepareVao ();
    vertexColorsCube->moveWorld (-1.5f, Vector3 (1.0f, 0.0f, 0.0f));
    vertexColorsCube->moveWorld (CUBE_ROW_HEIGHT, Vector3 (0.0f, 1.0f, 0.0f));
    add ("cube2VertexColors", std::move (vertexColorsCube));

    std::vector<Vector3> cubeFaceNormals = computeFaceNormals (cubeFaces);

    // The two normals cubes are NormalsMeshes so they can have Materials.
    std::unique_ptr<NormalsMesh> faceNormalsCube = std::make_unique<NormalsMesh> (context, normalsShader);
    // Mostly reflects blue light, with a fairly sharp white highlight.
    faceNormalsCube->setMaterial (Material (
        Vector3 (0.05f, 0.05f, 0.25f),  // ambient
        Vector3 (0.1f, 0.2f, 0.9f),     // diffuse
        Vector3 (0.7f, 0.7f, 0.7f),     // specular
        32.0f,                          // specular power
        Vector3 (0.0f, 0.0f, 0.0f)));   // emissive
    addIndexedGeometry (*faceNormalsCube,
                        dataWithFaceNormals (cubeFaces, cubeFaceNormals),
                        faceNormalsCube->getFloatsPerVertex ());
    faceNormalsCube->prepareVao ();
    faceNormalsCube->moveWorld (1.5f, Vector3 (1.0f, 0.0f, 0.0f));
    faceNormalsCube->moveWorld (CUBE_ROW_HEIGHT, Vector3 (0.0f, 1.0f, 0.0f));
    add ("cube3FaceNormals", std::move (faceNormalsCube));

    std::unique_ptr<NormalsMesh> vertexNormalsCube = std::make_unique<NormalsMesh> (context, normalsShader);
    // Mostly reflects green light ("emerald": shininess 0.6 * 128 = 76.8).
    vertexNormalsCube->setMaterial (Material (
        Vector3 (0.0215f, 0.1745f, 0.0215f),   // ambient
        Vector3 (0.07568f, 0.61424f, 0.07568f), // diffuse
        Vector3 (0.633f, 0.727811f, 0.633f),    // specular
        76.8f,                                  // specular power
        Vector3 (0.0f, 0.0f, 0.0f)));           // emissive
    addIndexedGeometry (*vertexNormalsCube,
                        dataWithVertexNormals (cubeFaces, computeVertexNormals (cubeFaces, cubeFaceNormals)),
                        vertexNormalsCube->getFloatsPerVertex ());
    vertexNormalsCube->prepareVao ();
    vertexNormalsCube->moveWorld (4.5f, Vector3 (1.0f, 0.0f, 0.0f));
    vertexNormalsCube->moveWorld (CUBE_ROW_HEIGHT, Vector3 (0.0f, 1.0f, 0.0f));
    add ("cube4VertexNormals", std::move (vertexNormalsCube));

    // 4. A bear imported from a model file.  It is about 20 units tall in the
    //    file, so it is shrunk and parked to the right of the star.
    std::unique_ptr<Mesh> bear = std::make_unique<NormalsMesh> (context, normalsShader, "models/bear.obj", 0);
    bear->prepareVao ();
    bear->moveWorld (5.5f, Vector3 (1.0f, 0.0f, 0.0f));
    bear->moveWorld (-2.0f, Vector3 (0.0f, 1.0f, 0.0f));
    bear->scaleLocal (0.15f);
    add ("bear", std::move (bear));

    // 5. The crate model from A10: two wooden crates with textures and a red
    //    plastic cube between them, with materials read from crate.mtl.  The
    //    file has three meshes (x from -4 to 4), which move together.
    const std::string CRATE_NAMES[] = {"crateLight", "cratePlastic", "crateDark"};
    for (unsigned int meshNum = 0; meshNum < 3; ++meshNum)
    {
      std::unique_ptr<Mesh> crate = std::make_unique<TexturedMesh> (
        context, normalsShader, "models/crate/crate.obj", meshNum);
      crate->prepareVao ();
      crate->moveWorld (-4.0f, Vector3 (0.0f, 1.0f, 0.0f));
      add (CRATE_NAMES[meshNum], std::move (crate));
    }*/

    
}

void
MyScene::update (double deltaTime)
{
  m_time += deltaTime;
  float t = static_cast<float> (m_time);

  // Walk cycle: arms and legs swing back and forth, each arm opposite the
  //   leg on its own side, like a real walk.
  const float STEP_SPEED = 5.0f;     // radians of the swing per second
  const float SWING_DEGREES = 30.0f; // how far each limb swings
  float swing = SWING_DEGREES * std::sin (t * STEP_SPEED);
  m_rightArm.angleDegrees = swing;
  m_leftArm.angleDegrees = -swing;
  m_rightLeg.angleDegrees = -swing;
  m_leftLeg.angleDegrees = swing;

  // The head slowly looks left and right.
  m_head.angleDegrees = 25.0f * std::sin (t * 0.8f);

  // The whole avatar walks counterclockwise (seen from above) around a circle
  //   on the floor, turned to face the way it is walking.
  const float RADIUS = 5.0f;
  const float CIRCLE_SPEED = 0.4f;   // radians around the circle per second
  const float SCALE = 3.0f;          // the model is 2 units tall; make it 6
  const float FLOOR_Y = -3.0f;
  float theta = t * CIRCLE_SPEED;
  // The model faces -z.  Turning it by (180 - theta) degrees about y points
  //   it along the circle's direction of travel, (-sin theta, 0, cos theta).
  float facingDegrees = 180.0f - theta * 180.0f / std::numbers::pi_v<float>;

  Transform placement;
  placement.setPosition (RADIUS * std::cos (theta), FLOOR_Y,
                         RADIUS * std::sin (theta));
  placement.rotateLocal (facingDegrees, Vector3 (0.0f, 1.0f, 0.0f));
  placement.scaleLocal (SCALE);

  // Place the root; it places all of its children.
  updateJoint (m_body, placement);
}

void
MyScene::updateJoint (Joint& joint, const Transform& parentWorld)
{
  // local = T(pivot) * R(angle, axis) * T(-pivot): move the joint to the
  //   origin, rotate, and move it back, so the part swings about the joint.
  Transform local;
  local.setPosition (joint.pivot);
  local.rotateLocal (joint.angleDegrees, joint.axis);
  Transform fromPivot;
  fromPivot.setPosition (-joint.pivot);
  local.combine (fromPivot);

  // A part's world transform is its parent's world transform times its own
  //   local one.  This one line is what makes it a hierarchy.
  Transform world = parentWorld * local;
  if (joint.mesh != nullptr)
  {
    joint.mesh->setWorld (world);
  }
  for (Joint* child : joint.children)
  {
    updateJoint (*child, world);
  }
}
