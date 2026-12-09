// This file contains parts that should be added to your Material class.
// Don't actually put this file into your project -- just copy from it.
// You will also need to #include <assimp/material.h> in Material.hpp.


// This one should be public:


  /// \brief Constructs a Material from one loaded by the Asset Importer
  ///   library.
  /// \param[in] material A pointer to the material from a model file.
  /// \post Each property that material contains has been copied:
  ///   AI_MATKEY_COLOR_AMBIENT into the ambient reflection,
  ///   AI_MATKEY_COLOR_DIFFUSE into the diffuse reflection,
  ///   AI_MATKEY_COLOR_SPECULAR into the specular reflection,
  ///   AI_MATKEY_SHININESS into the specular power, and
  ///   AI_MATKEY_COLOR_EMISSIVE into the emissive intensity.
  /// \post Each property that material does not contain has the same value
  ///   that the default constructor would give it.
  /// \post If material's shininess is less than 1, it is treated as missing.
  ///   (Some exporters write 0 to mean "not shiny", but a specular power of 0
  ///   would make the whole surface reflect specular light as brightly as
  ///   possible.)
  explicit
  Material (const aiMaterial* material);
