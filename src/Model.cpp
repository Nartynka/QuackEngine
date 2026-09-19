#include "Model.h"

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>

#include "Log.h"
#include "Texture.h"

namespace Quack
{
	Model::Model(const char* path)
	{
		LoadModel(path);
	}

	Model::~Model() = default;

	void Model::Draw(Shader& shader) const
	{
		for (auto& mesh : meshes)
			mesh.Draw(shader);
	}

	void Model::LoadModel(std::string path)
	{
		Assimp::Importer importer;
		const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate /*| aiProcess_FlipUVs */| aiProcess_JoinIdenticalVertices | aiProcess_GenNormals /*| aiProcess_OptimizeMeshes*/);

		if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
		{
			QUACK_ERROR("ERROR ASSIMP: {}", importer.GetErrorString());
			return;
		}
		directory = path.substr(0, path.find_last_of('/')+1);
		fileName = path.substr(path.find_last_of('/')+1);

		QUACK_GOOD("******************************************");
		QUACK_GOOD("Parsing {} with {} meshes & {} materials", fileName, scene->mNumMeshes, scene->mNumMaterials);
		ProcessNode(scene->mRootNode, scene);
	}

	void Model::ProcessNode(aiNode* node, const aiScene* scene)
	{
		//QUACK_LOG("Node has {} meshes & {} children", node->mNumMeshes, node->mNumChildren);

		// process all the node's meshes (if any)
		for (unsigned int i = 0; i < node->mNumMeshes; i++)
		{
			// retrieve the mesh from scene by id on the child
			aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];

			meshes.push_back(ProcessMesh(mesh, scene));
		}
		// then do the same for each of its children
		for (unsigned int i = 0; i < node->mNumChildren; i++)
		{
			ProcessNode(node->mChildren[i], scene);
		}
	}

	Mesh Model::ProcessMesh(aiMesh* mesh, const aiScene* scene)
	{
		std::vector<Vertex> vertices;
		std::vector<int> indices;
		std::vector<const Texture*> texturesPtr;

		QUACK_LOG("Mesh {} '{}'", meshes.size(), mesh->mName.C_Str());
		QUACK_LOG("	Vertices: {}, Bones: {}", mesh->mNumVertices, mesh->mNumBones);

		// process vertex positions and texture coordinates
		for (unsigned int i = 0; i < mesh->mNumVertices; i++)
		{
			Vertex vertex;
			vertex.position = { mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z };

			if (mesh->HasNormals())
			{
				vertex.normal = { mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z};
			}
			else
			{
				QUACK_WARN("No normals found");
				vertex.normal = { 1.0f, 0.0f, 0.0f };
			}

			if (mesh->HasTextureCoords(0))
			{
				//QUACK_GOOD("Texture coord found! u: {}, v: {}", mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y);
				vertex.texCoords = { mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y };
			}
			else
			{
				QUACK_WARN("No texture coord found");
				vertex.texCoords = { 0.0f, 0.0f };
			}

			vertices.push_back(vertex);
		}

		// process indices
		// each mesh contains an array of faces (triangles here) that contains the indices of the vertices we need
		for (unsigned int i = 0; i < mesh->mNumFaces; i++)
		{
			aiFace face = mesh->mFaces[i];

			for (unsigned int j = 0; j < face.mNumIndices; j++)
				indices.push_back(face.mIndices[j]);
		}

		// process materials
		if (mesh->mMaterialIndex >= 0)
		{
			aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];

			//QUACK_LOG("	has {} diffuse texutures", material->GetTextureCount(aiTextureType_DIFFUSE));
			//QUACK_LOG("	has {} specular texutures", material->GetTextureCount((aiTextureType)(aiTextureType_DIFFUSE+1)));
			//QUACK_LOG("	has {} ambient texutures", material->GetTextureCount((aiTextureType)(aiTextureType_DIFFUSE + 2)));
			//QUACK_LOG("	has {} emissive texutures", material->GetTextureCount((aiTextureType)(aiTextureType_DIFFUSE + 3)));
			//QUACK_LOG("	has {} height texutures", material->GetTextureCount((aiTextureType)(aiTextureType_DIFFUSE+4)));
			//QUACK_LOG("	has {} normal texutures", material->GetTextureCount((aiTextureType)(aiTextureType_DIFFUSE+5)));
			//QUACK_LOG("	has {} shininess texutures", material->GetTextureCount((aiTextureType)(aiTextureType_DIFFUSE+6)));
			//QUACK_LOG("	has {} opacity texutures", material->GetTextureCount((aiTextureType)(aiTextureType_DIFFUSE+7)));
			//QUACK_LOG("	has {} displacament texutures", material->GetTextureCount((aiTextureType)(aiTextureType_DIFFUSE+8)));
			//QUACK_LOG("	has {} lightmap texutures", material->GetTextureCount((aiTextureType)(aiTextureType_DIFFUSE+9)));
			//QUACK_LOG("	has {} reflection texutures", material->GetTextureCount((aiTextureType)(aiTextureType_DIFFUSE+10)));
			//QUACK_LOG("	has {} base color texutures", material->GetTextureCount((aiTextureType)(aiTextureType_DIFFUSE+11)));
			//QUACK_LOG("	has {} normal camera texutures", material->GetTextureCount((aiTextureType)(aiTextureType_DIFFUSE+12)));
			//QUACK_LOG("	has {} emission color texutures", material->GetTextureCount((aiTextureType)(aiTextureType_DIFFUSE+13)));
			//QUACK_LOG("	has {} metalness texutures", material->GetTextureCount((aiTextureType)(aiTextureType_DIFFUSE+14)));
			//QUACK_LOG("	has {} diffuse roughness texutures", material->GetTextureCount((aiTextureType)(aiTextureType_DIFFUSE+15)));
			//QUACK_LOG("	has {} ao texutures", material->GetTextureCount((aiTextureType)(aiTextureType_DIFFUSE+16)));
			//QUACK_LOG("	has {} unknown texutures", material->GetTextureCount((aiTextureType)(aiTextureType_DIFFUSE+17)));
			//QUACK_LOG("");

			// @TODO: Other textures, normals etc.

			// Diffuse
			if (const Texture* diffuesMap = LoadMaterialTexture(material, aiTextureType_DIFFUSE, "textureDiffuse"))
				texturesPtr.push_back(diffuesMap);

			// Specular
			if (const Texture* specularMap = LoadMaterialTexture(material, aiTextureType_SPECULAR, "textureSpecular"))
				texturesPtr.push_back(specularMap);
		}


		if(texturesPtr.empty())
			QUACK_ERROR("Textures for {} are empty!!", mesh->mName.C_Str());

		return Mesh{ vertices, indices, texturesPtr };
	}

	const Texture* Model::LoadMaterialTexture(aiMaterial* material, aiTextureType type, std::string typeName)
	{
		if (material->GetTextureCount(type) < 1)
		{
			QUACK_WARN("	Mesh doesn't have any {} textures", typeName);
			return nullptr;
		}

		aiString fileName;
		material->GetTexture(type, 0, &fileName);

		std::string path = directory + fileName.C_Str();

		for (const Texture* text : textures)
		{
			if (path == text->path)
			{
				QUACK_LOG("	No new {} maps found!", typeName);
				return text;
			}
		}

		Texture* newTexture = new Texture(Texture::LoadFromFile(path.c_str()), typeName, path);

		textures.push_back(newTexture);

		return newTexture;
	}

}
