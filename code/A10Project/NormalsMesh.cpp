/// \file NormalsMesh.cpp
/// \brief Definitions of NormalsMesh class member and associated global
///   functions.
/// \author Chad Hogg & Calvin Becker
/// \version A09

#include <iostream>
#include <vector>

#include <assimp/scene.h>
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>

#include "NormalsMesh.hpp"

/// The number of floats in a normal vector (X, Y, Z).
const unsigned int NORMALS_PER_VERTEX = 3;

NormalsMesh::NormalsMesh (OpenGLContext* context, ShaderProgram* shader)
  : Mesh (context, shader), m_material ()
{
}

NormalsMesh::NormalsMesh (OpenGLContext* context, ShaderProgram* shader, std::string filename, unsigned int meshNum)
  : NormalsMesh (context, shader)
{
  Assimp::Importer importer;
  unsigned int flags =
    aiProcess_Triangulate              // convert all shapes to triangles
    | aiProcess_GenSmoothNormals       // create vertex normals if not there
    | aiProcess_JoinIdenticalVertices; // combine vertices for indexing
  const aiScene* scene = importer.ReadFile (filename,
					    flags);
  if (scene == nullptr)
  {
    auto error = importer.GetErrorString ();
    std::cerr << "Failed to load model " << filename << " with error " << error << std::endl;
  }
  else
  {
    if(meshNum >= scene->mNumMeshes)
    {
      std::cerr << "Could not read mesh " << meshNum << " from " << filename << " because it only has " << scene->mNumMeshes << " meshes." << std::endl;
    }
    else
    {
      const aiMesh* mesh = scene->mMeshes[meshNum];
      if (mesh->mMaterialIndex < scene->mNumMaterials)
      {
        m_material = Material (scene->mMaterials[mesh->mMaterialIndex]);
      }
      std::vector<float> vertexData;
      std::vector<unsigned int> indexes;
      for (unsigned vertexNum = 0; vertexNum < mesh->mNumVertices; ++vertexNum)
      {
	vertexData.push_back (mesh->mVertices[vertexNum].x);
	vertexData.push_back (mesh->mVertices[vertexNum].y);
	vertexData.push_back (mesh->mVertices[vertexNum].z);
	vertexData.push_back (mesh->mNormals[vertexNum].x);
	vertexData.push_back (mesh->mNormals[vertexNum].y);
	vertexData.push_back (mesh->mNormals[vertexNum].z);
      }
      for (unsigned int faceNum = 0; faceNum < mesh->mNumFaces; ++faceNum)
      {
	const aiFace& face = mesh->mFaces[faceNum];
	for (unsigned int indexNum = 0; indexNum < 3; ++indexNum)
	{
	  unsigned int vertexNum = face.mIndices[indexNum];
	  indexes.push_back (vertexNum);
	}
      }
      addGeometry (vertexData);
      addIndices (indexes);
    }
  }
}

NormalsMesh::~NormalsMesh ()
{
}

unsigned int
NormalsMesh::getFloatsPerVertex () const
{
  return Mesh::getFloatsPerVertex () + NORMALS_PER_VERTEX;
}

void
NormalsMesh::enableAttributes ()
{
  Mesh::enableAttributes ();
  // Normals go at attribute index 2 (index 1 is reserved for colors), to
  //   match the "location = 2" in Vec3Norm.vert.
  const GLint NORMAL_ATTRIB_INDEX = 2;
  m_context->enableVertexAttribArray (NORMAL_ATTRIB_INDEX);
  // Normals have 3 parts, each are floats, are interleaved with positions,
  //   and start right after the position in each vertex.
  m_context->vertexAttribPointer (NORMAL_ATTRIB_INDEX, NORMALS_PER_VERTEX,
				  GL_FLOAT, GL_FALSE,
				  getFloatsPerVertex () * sizeof(float),
				  reinterpret_cast<void*> (Mesh::getFloatsPerVertex () * sizeof(float)));
}

void
NormalsMesh::setMaterial (const Material& material)
{
  m_material = material;
}

void
NormalsMesh::setUniforms (ShaderProgram* shader)
{
  m_material.setUniforms (shader);
  shader->setUniformInt ("uHasTexture", 0);
}
