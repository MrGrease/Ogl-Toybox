#include <string>
#include <filesystem>
#include "MemoryManagers/assetManager.h"
#include <iostream>
#include <fstream>
#include "stb_image/stb_image.h"
#include <GL/glew.h>
#include "MemoryManagers/RenderState.h"

assetManager* assetManager::instancePtr = nullptr;
std::mutex assetManager::mtx;

std::string assetManager::readShaderFile(const std::filesystem::path& filePath)
{
	auto fileSize = std::filesystem::file_size(filePath);
	std::ifstream fileStream(filePath, std::ios::in | std::ios::binary);

	if (!fileStream)
		throw std::runtime_error("Failed to read file");

	if (!fileStream.is_open())
	{
		throw "Unable to open file.";
	}
	std::string content(fileSize, '\0');
	fileStream.read(content.data(), fileSize);

	return content;
}

void assetManager::listAllTextures()
{
	for (const auto& entry : std::filesystem::directory_iterator(TextureFolder))
	{
		const std::filesystem::path& filePath = entry.path();

		if (supportedExtensions.count(filePath.extension()) > 0)
		{
			std::cout << filePath << std::endl;
		}
	}
}

void assetManager::loadTexturesIntoAllocator()
{
	std::vector<std::filesystem::path> pathList;
	for (const auto& entry : std::filesystem::directory_iterator(TextureFolder))
	{
		const std::filesystem::path& filePath = entry.path();

		if (supportedExtensions.count(filePath.extension()) > 0)
		{
			std::cout << "Gathering... " << filePath << std::endl;
			pathList.push_back(filePath);
		}
	}

	stbi_set_flip_vertically_on_load(true);

	uint16_t i;
	FILE* f = nullptr;

	for (i = 0; i < pathList.size(); i++) {
		int width, height, nrChannels;
		errno_t err = _wfopen_s(&f, pathList[i].c_str(), L"rb");
		if (f) {
			unsigned char* data = stbi_load_from_file(f, &width, &height, &nrChannels, 0);

			void* textureData = textureAllocator.allocate(width * height * nrChannels, 1);
			memcpy(textureData, data, width * height * nrChannels);

			void* memory = (TextureInfo*)textureInfoAllocator.allocate(sizeof(TextureInfo), alignof(TextureInfo));

			TextureInfo* info = new (memory) TextureInfo();


			info->data = textureData;
			info->width = width;
			info->height = height;
			info->channels = nrChannels;

			// Copy path
			info->path = pathList[i];

			g_textureInfos[g_textureCount++] = info;

			textureHandles.emplace(info->path.filename().string(), info);

			stbi_image_free(data);
			fclose(f);
		}
		else
		{
			std::cout << "failed to open file";
		}
	}
}

const TextureInfo* assetManager::getTextureInfoByFileName(const std::string& name)
{
	if (textureHandles.count(name))
	{
		return textureHandles.at(name);
	}
	/*
	for (size_t i = 0; i < textureInfoCount; i++) {
		if (g_textureInfos[i] == nullptr)
		{
			break;
		}
		if (g_textureInfos[i]->path.filename() == name)
		{
			return g_textureInfos[i];
		}
		//std::cout << "checking..." << g_textureInfos[i]->path.filename() << "\n";
	}*/

	throw std::runtime_error("Could not find matching texture!");
}

void assetManager::generateTextureByNameAndIndex(int index, const std::string& name, renderState& state)
{
	const TextureInfo* info = getTextureInfoByFileName(name);

	GLenum format;
	if (info->channels == 1) format = GL_RED;
	else if (info->channels == 3) format = GL_RGB;
	else if (info->channels == 4) format = GL_RGBA;
	else {
		std::cout << "Unsupported channel count: " << info->channels << "\n";
		throw std::runtime_error("Unsupported channel count!");
	}
	glGenTextures(1, &state.textures[index]);
	glBindTexture(GL_TEXTURE_2D, state.textures[index]);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, info->width, info->height, 0, format, GL_UNSIGNED_BYTE, info->data);
	glGenerateMipmap(GL_TEXTURE_2D);
}
