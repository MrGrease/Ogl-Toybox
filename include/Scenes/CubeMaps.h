#include "glScene.h"

class CubeMaps : public glScene {
public:
	CubeMaps() = default;
	void renderLoop(GLFWwindow* window, double currentTime, renderState& state);
	void initOpenglProgram(GLFWwindow* window, renderState& state);
	void setupRenderData(renderState& state);
	void grabEvent(GLFWwindow* win);
	void launchProgram();
	static void window_size_callback(GLFWwindow* win, int newWidth, int newHeight);

private:
	int currentTextureIndex = 10;
};