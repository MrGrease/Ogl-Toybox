#include "glScene.h"
#include "MemoryManagers/renderState.h"
#include "Lights/basicLight.h"
#include "Lights/spotLight.h"
#include "Utils/constants.h"
#pragma once

class ShadedTorus : public glScene {

public:
	ShadedTorus() = default;
	void renderLoop(GLFWwindow* window, double currentTime, renderState& state);
	void initOpenglProgram(GLFWwindow* window, renderState& state);
	void setupRenderData(renderState& state);
	void grabEvent(GLFWwindow* win);
	static void window_size_callback(GLFWwindow* win, int newWidth, int newHeight);//Only static because the callback registration expects a static func, we won't have multiple instances of this anyway
	void launchProgram();
	void swapToTheNextTexture(bool forwards, renderState& state);
	void installLights(renderState& state);
	void SwapShaders(renderState& state);
private: 
	// locations for shader uniform variables
	GLuint globalAmbLoc, mAmbLoc, mDiffLoc, mSpecLoc, mShiLoc;

	GLuint ambLoc, diffLoc, specLoc, posLoc;
	GLuint ambLoc2, diffLoc2, specLoc2, posLoc2;
	GLuint ambLoc3, diffLoc3, specLoc3, posLoc3 ,dirLoc3, cutoffLoc3,expoLoc3;

	const std::vector<glm::vec3> initialLightPositions = {
		glm::vec3(5.0f, 2.0f, 2.0f),
		glm::vec3(4.0f, 5.0f, 6.0f),
		glm::vec3(0.0f, 2.0f, 0.0f)
	};

	// white light properties

	float globalAmbient[4] = {0.7f, 0.7f, 0.7f, 1.0f};
	/*
	float lightAmbient[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
	float lightDiffuse[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
	float lightSpecular[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
	*/

	float lightMoveSpeed = 1.0;

	const float* matAmb = matAmbArr;
	const float* matDif = matDifArr;
	const float* matSpe = matSpeArr;
	float  matShi = 51.2f;
	int currentMode = 0;
	bool spacePressed = false;
	bool shadersSwapped = false;

	int currentControlledLight = 0;


	std::vector<basicLight> sceneLights = {
		{initialLightPositions[0],{ 0.0f, 0.0f, 0.0f, 1.0f },{ 1.0f, 1.0f, 1.0f, 1.0f },{ 1.0f, 1.0f, 1.0f, 1.0f }},
		{initialLightPositions[1],{ 0.0f, 0.0f, 0.0f, 1.0f },{ 1.0f, 0.0f, 1.0f, 1.0f },{ 1.0f, 0.0f, 1.0f, 1.0f }}
	};

	std::vector<spotLight> sceneSpotlights = {
		{initialLightPositions[2],{ 0.0f, 0.0f, 0.0f, 1.0f },{ 0.0f, 1.0f, 0.0f, 1.0f },{ 1.0f, 1.0f, 1.0f, 1.0f },glm::normalize(glm::vec3(0.0f, 0.0f, -1.0f) - initialLightPositions[2]),35 ,100} };
};