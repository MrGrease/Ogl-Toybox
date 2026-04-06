#include "glScene.h"
#include "MemoryManagers/renderState.h"

#pragma once

class modelCarousel : public glScene {

public:
	modelCarousel() = default;
	void renderLoop(GLFWwindow* window, double currentTime, renderState& state);
	void initOpenglProgram(GLFWwindow* window, renderState& state);
	void setupRenderData(renderState& state);
	void grabEvent(GLFWwindow* win);
	static void window_size_callback(GLFWwindow* win, int newWidth, int newHeight);//Only static because the callback registration expects a static func, we won't have multiple instances of this anyway
	void launchProgram();
	void swapToTheNextTexture(bool forwards, renderState& state);

private:
	bool wKeyWasPressed = false;
	bool sKeyWasPressed = false;
	bool aKeyWasPressed = false;
	bool dKeyWasPressed = false;

	int currentMesh = 0;
	int maxMesh = 3;
};