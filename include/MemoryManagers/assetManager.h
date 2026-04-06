#pragma once
#include <filesystem>
#include <string>
#include <unordered_set>
#include "AssetTypes/importedModel.h"
#include "linearAllocator.h"
#include <mutex>
#include "renderState.h"

struct TextureInfo {
	void* data;
	int width;
	int height;
	int channels;
	std::filesystem::path path;
};

inline const std::unordered_set<std::filesystem::path> supportedExtensions =
{ ".png", ".jpg", ".jpeg", ".bmp", ".tga" };

#define textureInfoCount 4096

class assetManager
{
private:
	assetManager() :
		ModelPath(ASSETS_DIR "/Models"),
		TextureFolder(ASSETS_DIR "/Textures/lowrez"),
		shaderHome(ASSETS_DIR "/shaders/"),
		myModel(ASSETS_DIR "/Models/shuttle.obj"),
		textureInfoAllocator(10 * 1024 * 1024),
		textureAllocator(200 * 1024 * 1024)
	{
	};
	static assetManager* instancePtr;

	static std::mutex mtx;

public :
	assetManager(const assetManager& obj) = delete;

	static assetManager* getInstance()
	{
		if (instancePtr == nullptr)
		{
			std::lock_guard<std::mutex> lock(mtx);
			if (instancePtr == nullptr)
			{
				instancePtr = new assetManager();
			}
		}
		return instancePtr;
	}

	~assetManager()
	{
		g_textureCount = 0;
		textureHandles.clear();

		for (int i = 0; i < textureInfoCount; i++)
		{
			g_textureInfos[i] = nullptr;
		}

		for (int i = 0; i < myModels.size(); i++)
		{
			delete myModels[i];
		}
	}

	importedModel* requestModelByPath(const std::string& name)
	{
		importedModel* myImportedModel = new importedModel(name.c_str());
		myModels.push_back(myImportedModel);//Register to the asset managers
		return myImportedModel;
	}

	std::string readShaderFile(const std::filesystem::path& filePath);
	void listAllTextures();
	void loadTexturesIntoAllocator();
	const TextureInfo* getTextureInfoByFileName(const std::string& name);

	void generateTextureByNameAndIndex(int index, const std::string& name, renderState& state);


	std::filesystem::path ModelPath;
	std::filesystem::path TextureFolder;
	std::filesystem::path shaderHome;

	importedModel myModel;

	std::vector<importedModel*> myModels;

	TextureInfo* g_textureInfos[textureInfoCount];
	linearAllocator textureInfoAllocator;
	linearAllocator textureAllocator;
	std::unordered_map<std::string, TextureInfo*> textureHandles;

	int g_textureCount = 0;
	int currentlySelectedTexture = 0;
};