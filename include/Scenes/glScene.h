#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "MemoryManagers/renderState.h"


class glScene
{
public:
	virtual void renderLoop(GLFWwindow* window, double currentTime, renderState& state) = 0;
	virtual void initOpenglProgram(GLFWwindow* window, renderState& state) = 0;
	virtual void setupRenderData(renderState& state) = 0;
	virtual void grabEvent(GLFWwindow* win) = 0;
	virtual void launchProgram() = 0;
};