#pragma once

#include <vector>
#include "glm/vec3.hpp"
#include "glm/vec2.hpp"

class importedModel
{
private:
	int numVertices;
	std::vector<glm::vec3> vertices;
	std::vector<glm::vec2> texCoords;
	std::vector<glm::vec3> normalVecs;
public:
	importedModel(const char* filePath);
	const int& getNumVertices() const;
	const std::vector<glm::vec3>& getVertices() const;
	const std::vector<glm::vec2>& getTextureCoords() const;
	const std::vector<glm::vec3>& getNormals() const;
};

class modelImporter
{
private:
	//values as read in from the obj file
	std::vector<float> vertVals;
	std::vector<float> stVals;
	std::vector<float> normVals;

	//values stored for later use as vertex attributes
	std::vector<float> triangleVerts;
	std::vector<float> textureCoords;
	std::vector<float> normals;
public:
	modelImporter();
	void parseOBJ(const char* filePath);
	int getNumVertices() const;
	const std::vector<float>& getVertices() const;
	const std::vector<float>& getTextureCoordinates() const;
	const std::vector<float>& getNormals() const;
};