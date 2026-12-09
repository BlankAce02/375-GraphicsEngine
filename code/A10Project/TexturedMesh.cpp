/// \file TexturedMesh.cpp
/// \brief Definitions of TexturedMesh class member and associated global
///   functions.
/// \author Chad Hogg & Calvin Becker
/// \version A10

#include <iostream>
#include <vector>

#include <assimp/scene.h>
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>

#include "TexturedMesh.hpp"

/// The number of floats in a pair of texture coordinates (S, T).
const unsigned int TEXCOORDS_PER_VERTEX = 2;

/// The vertex attribute index for texture coordinates, to match the
///   "location = 3" in Phong.vert.
const GLint TEXCOORD_ATTRIB_INDEX = 3;

TexturedMesh::TexturedMesh (OpenGLContext* context, ShaderProgram* shader)
  : NormalsMesh (context, shader), m_texture (nullptr)
{
}

TexturedMesh::TexturedMesh (OpenGLContext* context, ShaderProgram* shader,
                            std::string fileName, unsigned int meshNum)
  : TexturedMesh (context, shader)
{
  Assimp::Importer importer;
  unsigned int flags =
    aiProcess_Triangulate              // convert all shapes to triangles
    | aiProcess_GenSmoothNormals       // create vertex normals if not there
    | aiProcess_JoinIdenticalVertices; // combine vertices for indexing
  const aiScene* scene = importer.ReadFile (fileName, flags);
  if (scene == nullptr)
  {
    std::cerr << "Failed to load model " << fileName << " with error "
              << importer.GetErrorString () << std::endl;
    return;
  }
  if (meshNum >= scene->mNumMeshes)
  {
    std::cerr << "Could not read mesh " << meshNum << " from " << fileName
              << " because it only has " << scene->mNumMeshes << " meshes."
              << std::endl;
    return;
  }

  const aiMesh* mesh = scene->mMeshes[meshNum];
  bool hasTexCoords = mesh->HasTextureCoords (0);

  // Geometry: x, y, z, nx, ny, nz, s, t for each vertex.
  std::vector<float> vertexData;
  std::vector<unsigned int> indexes;
  for (unsigned int vertexNum = 0; vertexNum < mesh->mNumVertices; ++vertexNum)
  {
    vertexData.push_back (mesh->mVertices[vertexNum].x);
    vertexData.push_back (mesh->mVertices[vertexNum].y);
    vertexData.push_back (mesh->mVertices[vertexNum].z);
    vertexData.push_back (mesh->mNormals[vertexNum].x);
    vertexData.push_back (mesh->mNormals[vertexNum].y);
    vertexData.push_back (mesh->mNormals[vertexNum].z);
    if (hasTexCoords)
    {
      vertexData.push_back (mesh->mTextureCoords[0][vertexNum].x);
      vertexData.push_back (mesh->mTextureCoords[0][vertexNum].y);
    }
    else
    {
      vertexData.push_back (0.0f);
      vertexData.push_back (0.0f);
    }
  }
  for (unsigned int faceNum = 0; faceNum < mesh->mNumFaces; ++faceNum)
  {
    const aiFace& face = mesh->mFaces[faceNum];
    for (unsigned int indexNum = 0; indexNum < 3; ++indexNum)
    {
      indexes.push_back (face.mIndices[indexNum]);
    }
  }
  addGeometry (vertexData);
  addIndices (indexes);

  // Material, and its diffuse texture if it has one.
  if (mesh->mMaterialIndex < scene->mNumMaterials)
  {
    const aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];
    setMaterial (Material (material));

    aiString textureName;
    if (material->Get (AI_MATKEY_TEXTURE (aiTextureType_DIFFUSE, 0),
                       textureName) == AI_SUCCESS)
    {
      // The texture's name is relative to the model file's directory, so
      //   keep everything in fileName up to and including its last slash.
      std::string directory = "";
      std::string::size_type slash = fileName.find_last_of ("/\\");
      if (slash != std::string::npos)
      {
        directory = fileName.substr (0, slash + 1);
      }
      m_texture = std::make_shared<Texture> (m_context,
                                             directory + textureName.C_Str ());
    }
  }
}

TexturedMesh::~TexturedMesh ()
{
}

unsigned int
TexturedMesh::getFloatsPerVertex () const
{
  return NormalsMesh::getFloatsPerVertex () + TEXCOORDS_PER_VERTEX;
}

void
TexturedMesh::setTexture (std::shared_ptr<Texture> texture)
{
  m_texture = texture;
}

std::shared_ptr<Texture>
TexturedMesh::getTexture () const
{
  return m_texture;
}

void
TexturedMesh::enableAttributes ()
{
  NormalsMesh::enableAttributes ();
  m_context->enableVertexAttribArray (TEXCOORD_ATTRIB_INDEX);
  // Texture coordinates have 2 parts, each are floats, are interleaved with
  //   the rest, and start right after the normal in each vertex.
  m_context->vertexAttribPointer (TEXCOORD_ATTRIB_INDEX, TEXCOORDS_PER_VERTEX,
                                  GL_FLOAT, GL_FALSE,
                                  getFloatsPerVertex () * sizeof (float),
                                  reinterpret_cast<void*> (
                                    NormalsMesh::getFloatsPerVertex ()
                                    * sizeof (float)));
}

void
TexturedMesh::setUniforms (ShaderProgram* shader)
{
  // Material uniforms, and uHasTexture = 0.
  NormalsMesh::setUniforms (shader);
  if (m_texture != nullptr)
  {
    m_context->activeTexture (GL_TEXTURE0);
    m_context->bindTexture (GL_TEXTURE_2D, m_texture->getId ());
    shader->setUniformInt ("uTexture", 0);
    shader->setUniformInt ("uHasTexture", 1);
  }
}
