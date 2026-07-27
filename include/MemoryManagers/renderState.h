#pragma once
#include <GL/glew.h>
#include <glm/ext/matrix_float4x4.hpp>

#define numVAOs 4
#define numVBOs 13
#define numTextures 5
#define numPrograms 10

struct renderState
{
	long vertexCounts[4] = { 36,36,0 };

	GLuint renderingProgram,altProgram;//two main programs
	GLuint programs[numPrograms];//anything extra
	
	GLuint vao[numVAOs];
	GLuint vbo[numVBOs];

	GLuint vLoc, mLoc, pLoc,nLoc;
	int width, height;
	float aspect;
	glm::mat4 pMat, vMat, mMat, mvMat, invTrMat;

	GLuint genTexture;//Singular texture
	GLuint textures[numTextures];

	double lastUpdate = 0.5;

	bool viewPortSizeUpdated = false;

	int sizeX, sizeY;
};