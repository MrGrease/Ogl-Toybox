#include "glScene.h"
#include "Lights/basicLight.h"
#include "Utils/constants.h"

class SecondShadows : public glScene {
public:
	SecondShadows() = default;
	void renderLoop(GLFWwindow* window, double currentTime, renderState& state);
	void initOpenglProgram(GLFWwindow* window, renderState& state);
	void setupRenderData(renderState& state);
	void grabEvent(GLFWwindow* win);
	static void window_size_callback(GLFWwindow* win, int newWidth, int newHeight);
	void launchProgram();
	void installLights(GLuint renderingProgram);
	void passOne(renderState& state);
	void passTwo(renderState& state);
	void setupShadowBuffers(GLFWwindow* window);
private:
	float thisAmb[4], thisDif[4], thisSpe[4];
	float thisShi, matShi;

	GLuint globalAmbLoc, mAmbLoc, mDiffLoc, mSpecLoc, mShiLoc;
	GLuint ambLoc, diffLoc, specLoc, posLoc;

	const std::vector<glm::vec3> initialLightPositions = {
	glm::vec3(-3.8f, 2.2f, 1.1f),
	};

	float globalAmbient[4] = { 0.7f, 0.7f, 0.7f, 1.0f };

	float lightMoveSpeed = 0.02;

	const float* matAmb = matAmbArr;
	const float* matDif = matDifArr;
	const float* matSpe = matSpeArr;
	int currentMode = 0;
	bool spacePressed = false;
	bool shadersSwapped = false;

	int currentControlledLight = 0;

	std::vector<basicLight> sceneLights = {
	{initialLightPositions[0],{  0.0f, 0.0f, 0.0f, 1.0f},{ 1.0f, 1.0f, 1.0f, 1.0f },{  1.0f, 1.0f, 1.0f, 1.0f }}
	};

	// shadow-related variables
	int shadowTextX = 2000; 
	int shadowTextY = 2000;
	GLuint shadowTex, shadowBuffer;
	glm::mat4 lightVmatrix;
	glm::mat4 lightPmatrix;
	glm::mat4 shadowMVP1;
	glm::mat4 shadowMVP2;

	glm::vec3 torusLoc = { 1.6f, 0.0f, -0.3f };
	glm::vec3 pyrLoc = { -1.0f, 0.1f, 0.3f };
	glm::vec3 cubeLoc = { 0.0f, -5.0f, 0.0f };
	glm::vec3 cameraLoc = { 0.0f, 0.2f, 15.0f };
	glm::vec3 origin = { 0.0f, 0.0f, 0.0f };
	glm::vec3 up = {0.0f, 1.0f, 0.0f};

	float lastTime = -1;
	float deltaTime = -1;


	float planeDegree = -61;

	bool displayShadowMap = false;
};