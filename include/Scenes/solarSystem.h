#pragma once
#include "glScene.h"
#include <stack>

class solarSystem : public glScene
{
public:
	solarSystem() =default;
	void renderLoop(GLFWwindow* window, double currentTime, renderState& state);
	void initOpenglProgram(GLFWwindow* window, renderState& state);
	void setupRenderData(renderState& state);
	void grabEvent(GLFWwindow* win);
	static void window_size_callback(GLFWwindow* win, int newWidth, int newHeight);//Only static because the callback registration expects a static func, we won't have multiple instances of this anyway
	void launchProgram();

private:
	std::stack<glm::mat4> mvStack;
};