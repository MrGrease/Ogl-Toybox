#include "Scenes/ShadedTorus.h"
#include <iostream>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <filesystem>
#include "Mesh/torus.h"
#include "Mesh/sphere.h"
#include "MemoryManagers/assetManager.h"

void ShadedTorus::renderLoop(GLFWwindow* window, double currentTime, renderState& state)
{
	glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
	glClear(GL_DEPTH_BUFFER_BIT);
	glClear(GL_COLOR_BUFFER_BIT);
	
	if (shadersSwapped)
	{
		SwapShaders(state);
		shadersSwapped = false;
	}

	if (currentMode == 0) {
		glUseProgram(state.renderingProgram);
	}
	else
	{
		glUseProgram(state.altProgram);
	}

	installLights(state);

	glm::vec3 cameraPos(0.0f, 2.0f, 1.0f);
	glm::vec3 cameraLookingAt(0.0f, 0.0f, -1.0f);
	glm::vec3 worldUp(0.0f, 1.0f, 0.0f);

	state.vMat = glm::lookAt(cameraPos, cameraLookingAt, worldUp);

	state.mMat = glm::translate(glm::mat4(1.0f), glm::vec3(0, 0, -1));

	state.mMat = glm::rotate(state.mMat, (float)currentTime, glm::vec3(0.0f, 1.0f, 0.0f));

	state.invTrMat = glm::transpose(glm::inverse(state.mMat));

	glUniformMatrix4fv(state.mLoc, 1, GL_FALSE, glm::value_ptr(state.mMat));
	glUniformMatrix4fv(state.vLoc, 1, GL_FALSE, glm::value_ptr(state.vMat));
	glUniformMatrix4fv(state.pLoc, 1, GL_FALSE, glm::value_ptr(state.pMat));
	glUniformMatrix4fv(state.nLoc, 1, GL_FALSE, glm::value_ptr(state.invTrMat));

	glBindVertexArray(state.vao[0]);

	glDrawElements(GL_TRIANGLES, state.vertexCounts[0],GL_UNSIGNED_INT,0);
}

void ShadedTorus::initOpenglProgram(GLFWwindow* window, renderState& state)
{
	setupRenderData(state);

	//
	//Handle Shader
	//

	state.renderingProgram = glCreateProgram();

	assetManager* asman = assetManager::getInstance();

	std::filesystem::path vertShaderPath(asman->shaderHome / "trash/vsblinphongtwolightspot.glsl");
	std::filesystem::path fragShaderPath(asman->shaderHome / "trash/fsblinphongtwolightspot.glsl");
	//std::filesystem::path vertShaderPath(asman->shaderHome / "vsgreasephong.glsl");
	//std::filesystem::path fragShaderPath(asman->shaderHome / "fraggreasephong.glsl");
	//std::filesystem::path vertShaderPath(asman->shaderHome / "vsblinphong.glsl");
	//std::filesystem::path fragShaderPath(asman->shaderHome / "fragblinphong.glsl");took

	std::string vertShaderContent = asman->readShaderFile(vertShaderPath);
	std::string fragShaderContent = asman->readShaderFile(fragShaderPath);

	GLuint vShader, fShader;

	vShader = glCreateShader(GL_VERTEX_SHADER);
	fShader = glCreateShader(GL_FRAGMENT_SHADER);

	const char* vsrc = vertShaderContent.c_str();
	glShaderSource(vShader, 1, &vsrc, nullptr);

	const char* fsrc = fragShaderContent.c_str();
	glShaderSource(fShader, 1, &fsrc, nullptr);

	glCompileShader(vShader);
	glCompileShader(fShader);

	glAttachShader(state.renderingProgram, vShader);
	glAttachShader(state.renderingProgram, fShader);
	glLinkProgram(state.renderingProgram);

	GLint success = 0;
	glGetShaderiv(vShader, GL_COMPILE_STATUS, &success);

	if (!success)
	{
		GLint logLength = 0;
		glGetShaderiv(vShader, GL_INFO_LOG_LENGTH, &logLength);

		std::vector<char> infoLog(logLength);
		glGetShaderInfoLog(vShader, logLength, nullptr, infoLog.data());

		std::cerr << "ERROR::SHADER_COMPILATION_FAILED\n"
			<< "Shader: " << "" << "\n"
			<< infoLog.data() << std::endl;
	}
	glGetShaderiv(fShader, GL_COMPILE_STATUS, &success);

	if (!success)
	{
		GLint logLength = 0;
		glGetShaderiv(fShader, GL_INFO_LOG_LENGTH, &logLength);

		std::vector<char> infoLog(logLength);
		glGetShaderInfoLog(fShader, logLength, nullptr, infoLog.data());

		std::cerr << "ERROR::SHADER_COMPILATION_FAILED\n"
			<< "Shader: " << "" << "\n"
			<< infoLog.data() << std::endl;
	}

	glfwGetFramebufferSize(window, &state.width, &state.height);
	state.aspect = (float)state.width / (float)state.height;
	state.pMat = glm::perspective(1.0472f, state.aspect, 0.1f, 1000.0f);

	state.mLoc = glGetUniformLocation(state.renderingProgram, "m_matrix");
	state.vLoc = glGetUniformLocation(state.renderingProgram, "v_matrix");
	state.pLoc = glGetUniformLocation(state.renderingProgram, "p_matrix");
	state.nLoc = glGetUniformLocation(state.renderingProgram, "norm_matrix");

	state.altProgram = glCreateProgram();

	std::filesystem::path vertShaderPath2(asman->shaderHome / "vsgouraud.glsl");
	std::filesystem::path fragShaderPath2(asman->shaderHome / "fragouraud.glsl");

	std::string vertShaderContent2 = asman->readShaderFile(vertShaderPath2);
	std::string fragShaderContent2 = asman->readShaderFile(fragShaderPath2);

	GLuint vShader2, fShader2;

	vShader2 = glCreateShader(GL_VERTEX_SHADER);
	fShader2 = glCreateShader(GL_FRAGMENT_SHADER);

	const char* vsrc2 = vertShaderContent2.c_str();
	glShaderSource(vShader2, 1, &vsrc2, nullptr);

	const char* fsrc2 = fragShaderContent2.c_str();
	glShaderSource(fShader2, 1, &fsrc2, nullptr);

	glCompileShader(vShader2);
	glCompileShader(fShader2);

	glAttachShader(state.altProgram, vShader2);
	glAttachShader(state.altProgram, fShader2);
	glLinkProgram(state.altProgram);


	glfwGetFramebufferSize(window, &state.width, &state.height);
	state.aspect = (float)state.width / (float)state.height;
	state.pMat = glm::perspective(1.0472f, state.aspect, 0.1f, 1000.0f);


	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);
}

void ShadedTorus::SwapShaders(renderState& state)
{
	if(currentMode==0){
		state.mLoc = glGetUniformLocation(state.renderingProgram, "m_matrix");
		state.vLoc = glGetUniformLocation(state.renderingProgram, "v_matrix");
		state.pLoc = glGetUniformLocation(state.renderingProgram, "p_matrix");
		state.nLoc = glGetUniformLocation(state.renderingProgram, "norm_matrix");
	}
	else
	{
		state.mLoc = glGetUniformLocation(state.altProgram, "m_matrix");
		state.vLoc = glGetUniformLocation(state.altProgram, "v_matrix");
		state.pLoc = glGetUniformLocation(state.altProgram, "p_matrix");
		state.nLoc = glGetUniformLocation(state.altProgram, "norm_matrix");
	}
}

void ShadedTorus::setupRenderData(renderState& state)
{
	torus myTorus(0.5f, 0.2f, 48);

	std::vector<int> torusIndices = myTorus.getIndices();
	std::vector<glm::vec3> torusVertices = myTorus.getVertices();
	std::vector<glm::vec2> torusTexCoords = myTorus.getTexCoords();
	std::vector<glm::vec3> torusNormals = myTorus.getNormals();

	std::vector<float> torusPValues;
	std::vector<float> torusTValues;
	std::vector<float> torusNValues;

	int torusNumVertices = myTorus.getNumVertices();

	for (int i = 0; i < torusNumVertices; i++) {
		torusPValues.push_back(torusVertices[i].x);
		torusPValues.push_back(torusVertices[i].y);
		torusPValues.push_back(torusVertices[i].z);

		torusTValues.push_back(torusTexCoords[i].s);
		torusTValues.push_back(torusTexCoords[i].t);

		torusNValues.push_back(torusNormals[i].x);
		torusNValues.push_back(torusNormals[i].y);
		torusNValues.push_back(torusNormals[i].z);
	}


	glGenVertexArrays(numVAOs, state.vao);
	glBindVertexArray(state.vao[0]);
	glGenBuffers(numVBOs, state.vbo);

	glBindBuffer(GL_ARRAY_BUFFER,state.vbo[0]);
	glBufferData(GL_ARRAY_BUFFER, torusPValues.size() * 4 ,&torusPValues[0], GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(0);

	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[1]);
	glBufferData(GL_ARRAY_BUFFER, torusTValues.size() * 4, &torusTValues[0], GL_STATIC_DRAW);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(1);

	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[2]);
	glBufferData(GL_ARRAY_BUFFER, torusNValues.size() * 4, &torusNValues[0], GL_STATIC_DRAW);
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(2);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, state.vbo[3]); // indices
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, torusIndices.size() * 4, &torusIndices[0], GL_STATIC_DRAW);

	state.vertexCounts[0] = torusIndices.size();
}

void ShadedTorus::grabEvent(GLFWwindow* win)
{
	void* raw = glfwGetWindowUserPointer(win);
	renderState* state = static_cast<renderState*>(raw);

	// Space key - swap shader
	bool spaceKeyPressed = (glfwGetKey(win, GLFW_KEY_SPACE) == GLFW_PRESS);
	if (spaceKeyPressed && !spacePressed) {
		currentMode == 0 ? currentMode = 1 : currentMode = 0;
		shadersSwapped = true;
	}


	if (glfwGetKey(win, GLFW_KEY_W) == GLFW_PRESS)
		sceneLights[currentControlledLight].position.x += lightMoveSpeed;

	if (glfwGetKey(win, GLFW_KEY_S) == GLFW_PRESS)
		sceneLights[currentControlledLight].position.x -= lightMoveSpeed;

	if (glfwGetKey(win, GLFW_KEY_A) == GLFW_PRESS)
		sceneLights[currentControlledLight].position.z += lightMoveSpeed;

	if (glfwGetKey(win, GLFW_KEY_D) == GLFW_PRESS)
		sceneLights[currentControlledLight].position.z -= lightMoveSpeed;

	if (glfwGetKey(win, GLFW_KEY_Q) == GLFW_PRESS)
		sceneLights[currentControlledLight].position.y += lightMoveSpeed;

	if (glfwGetKey(win, GLFW_KEY_Z) == GLFW_PRESS)
		sceneLights[currentControlledLight].position.y -= lightMoveSpeed;

	spacePressed = spaceKeyPressed;
}

void ShadedTorus::window_size_callback(GLFWwindow* win, int newWidth, int newHeight)
{
	void* raw = glfwGetWindowUserPointer(win);
	renderState* state = static_cast<renderState*>(raw);
	state->aspect = (float)newWidth / (float)newHeight;
	glViewport(0, 0, newWidth, newHeight);
	state->pMat = glm::perspective(1.0472f, state->aspect, 0.1f, 1000.0f);
}

void ShadedTorus::launchProgram()
{
	if (!glfwInit()) { exit(EXIT_FAILURE); }

	renderState renderState;

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	GLFWwindow* window = glfwCreateWindow(600, 600, "Gouraud Shaded Torus", NULL, NULL);
	glfwMakeContextCurrent(window);
	glfwSetWindowUserPointer(window, (&renderState));


	if (glewInit() != GLEW_OK) { exit(EXIT_FAILURE); }
	glfwSwapInterval(1);

	glfwSetWindowSizeCallback(window, window_size_callback);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	initOpenglProgram(window, renderState);

	while (!glfwWindowShouldClose(window)) {
		renderLoop(window, glfwGetTime(), renderState);
		glfwSwapBuffers(window);
		glfwPollEvents();
		grabEvent(window);
	}

	glfwDestroyWindow(window);
	glfwTerminate();
	exit(EXIT_SUCCESS);
}


void ShadedTorus::installLights(renderState& state) {
	// save the light position in a float array

	if (currentMode == 0) {
		// get the locations of the light and material fields in the shader
		globalAmbLoc = glGetUniformLocation(state.renderingProgram, "globalAmbient");

		ambLoc = glGetUniformLocation(state.renderingProgram, "light.ambient");
		diffLoc = glGetUniformLocation(state.renderingProgram, "light.diffuse");
		specLoc = glGetUniformLocation(state.renderingProgram, "light.specular");
		posLoc = glGetUniformLocation(state.renderingProgram, "light.position");

		ambLoc2 = glGetUniformLocation(state.renderingProgram, "light2.ambient");
		diffLoc2 = glGetUniformLocation(state.renderingProgram, "light2.diffuse");
		specLoc2 = glGetUniformLocation(state.renderingProgram, "light2.specular");
		posLoc2 = glGetUniformLocation(state.renderingProgram, "light2.position");

		ambLoc3 = glGetUniformLocation(state.renderingProgram, "light3.ambient");
		diffLoc3 = glGetUniformLocation(state.renderingProgram, "light3.diffuse");
		specLoc3 = glGetUniformLocation(state.renderingProgram, "light3.specular");
		posLoc3 = glGetUniformLocation(state.renderingProgram, "light3.position");
		dirLoc3 = glGetUniformLocation(state.renderingProgram, "light3.direction");
		cutoffLoc3 = glGetUniformLocation(state.renderingProgram, "light3.cutofffactor");
		expoLoc3 = glGetUniformLocation(state.renderingProgram, "light3.exponent");

		mAmbLoc = glGetUniformLocation(state.renderingProgram, "material.ambient");
		mDiffLoc = glGetUniformLocation(state.renderingProgram, "material.diffuse");
		mSpecLoc = glGetUniformLocation(state.renderingProgram, "material.specular");
		mShiLoc = glGetUniformLocation(state.renderingProgram, "material.shininess");
		// set the uniform light and material values in the shader
		glProgramUniform4fv(state.renderingProgram, globalAmbLoc, 1, globalAmbient);

		glProgramUniform4fv(state.renderingProgram, ambLoc, 1, sceneLights[0].ambient.data());
		glProgramUniform4fv(state.renderingProgram, diffLoc, 1, sceneLights[0].diffuse.data());
		glProgramUniform4fv(state.renderingProgram, specLoc, 1, sceneLights[0].specular.data());
		glProgramUniform3fv(state.renderingProgram, posLoc, 1, glm::value_ptr(sceneLights[0].position));

		glProgramUniform4fv(state.renderingProgram, ambLoc2, 1, sceneLights[1].ambient.data());
		glProgramUniform4fv(state.renderingProgram, diffLoc2, 1, sceneLights[1].diffuse.data());
		glProgramUniform4fv(state.renderingProgram, specLoc2, 1, sceneLights[1].specular.data());
		glProgramUniform3fv(state.renderingProgram, posLoc2, 1, glm::value_ptr(sceneLights[1].position));

		glProgramUniform4fv(state.renderingProgram, ambLoc3, 1, sceneSpotlights[0].ambient.data());
		glProgramUniform4fv(state.renderingProgram, diffLoc3, 1, sceneSpotlights[0].diffuse.data());
		glProgramUniform4fv(state.renderingProgram, specLoc3, 1, sceneSpotlights[0].specular.data());
		glProgramUniform3fv(state.renderingProgram, posLoc3, 1, glm::value_ptr(sceneSpotlights[0].position));
		glProgramUniform3fv(state.renderingProgram, dirLoc3, 1, glm::value_ptr(sceneSpotlights[0].direction));
		glProgramUniform1f(state.renderingProgram, cutoffLoc3, sceneSpotlights[0].getCutoffFactor());
		glProgramUniform1f(state.renderingProgram, expoLoc3, sceneSpotlights[0].exponent);

		glProgramUniform4fv(state.renderingProgram, mAmbLoc, 1, matAmb);
		glProgramUniform4fv(state.renderingProgram, mDiffLoc, 1, matDif);
		glProgramUniform4fv(state.renderingProgram, mSpecLoc, 1, matSpe);
		glProgramUniform1f(state.renderingProgram, mShiLoc, matShi);
	}
	else
	{ 
		// get the locations of the light and material fields in the shader
		globalAmbLoc = glGetUniformLocation(state.altProgram, "globalAmbient");

		ambLoc = glGetUniformLocation(state.altProgram, "light.ambient");
		diffLoc = glGetUniformLocation(state.altProgram, "light.diffuse");
		specLoc = glGetUniformLocation(state.altProgram, "light.specular");
		posLoc = glGetUniformLocation(state.altProgram, "light.position");

		ambLoc2 = glGetUniformLocation(state.altProgram, "light2.ambient");
		diffLoc2 = glGetUniformLocation(state.altProgram, "light2.diffuse");
		specLoc2 = glGetUniformLocation(state.altProgram, "light2.specular");
		posLoc2 = glGetUniformLocation(state.altProgram, "light2.position");

		ambLoc3 = glGetUniformLocation(state.altProgram, "light3.ambient");
		diffLoc3 = glGetUniformLocation(state.altProgram, "light3.diffuse");
		specLoc3 = glGetUniformLocation(state.altProgram, "light3.specular");
		posLoc3 = glGetUniformLocation(state.altProgram, "light3.position");
		dirLoc3 = glGetUniformLocation(state.altProgram, "light3.direction");
		cutoffLoc3 = glGetUniformLocation(state.altProgram, "light3.cutofffactor");
		expoLoc3= glGetUniformLocation(state.altProgram, "light3.exponent");

		mAmbLoc = glGetUniformLocation(state.altProgram, "material.ambient");
		mDiffLoc = glGetUniformLocation(state.altProgram, "material.diffuse");
		mSpecLoc = glGetUniformLocation(state.altProgram, "material.specular");
		mShiLoc = glGetUniformLocation(state.altProgram, "material.shininess");
		// set the uniform light and material values in the shader
		glProgramUniform4fv(state.altProgram, globalAmbLoc, 1, globalAmbient);

		glProgramUniform4fv(state.altProgram, ambLoc, 1, sceneLights[0].ambient.data());
		glProgramUniform4fv(state.altProgram, diffLoc, 1, sceneLights[0].diffuse.data());
		glProgramUniform4fv(state.altProgram, specLoc, 1, sceneLights[0].specular.data());
		glProgramUniform3fv(state.altProgram, posLoc, 1, glm::value_ptr(sceneLights[0].position));

		glProgramUniform4fv(state.altProgram, ambLoc2, 1, sceneLights[1].ambient.data());
		glProgramUniform4fv(state.altProgram, diffLoc2, 1, sceneLights[1].diffuse.data());
		glProgramUniform4fv(state.altProgram, specLoc2, 1, sceneLights[1].specular.data());
		glProgramUniform3fv(state.altProgram, posLoc2, 1, glm::value_ptr(sceneLights[1].position));

		glProgramUniform4fv(state.altProgram, ambLoc3, 1, sceneSpotlights[0].ambient.data());
		glProgramUniform4fv(state.altProgram, diffLoc3, 1, sceneSpotlights[0].diffuse.data());
		glProgramUniform4fv(state.altProgram, specLoc3, 1, sceneSpotlights[0].specular.data());
		glProgramUniform3fv(state.altProgram, posLoc3, 1, glm::value_ptr(sceneSpotlights[0].position));
		glProgramUniform3fv(state.altProgram, dirLoc3, 1, glm::value_ptr(sceneSpotlights[0].direction));
		glProgramUniform1f(state.altProgram, cutoffLoc3, sceneSpotlights[0].getCutoffFactor());
		glProgramUniform1f(state.altProgram, expoLoc3, sceneSpotlights[0].exponent);

		glProgramUniform4fv(state.altProgram, mAmbLoc, 1, matAmb);
		glProgramUniform4fv(state.altProgram, mDiffLoc, 1, matDif);
		glProgramUniform4fv(state.altProgram, mSpecLoc, 1, matSpe);
		glProgramUniform1f(state.altProgram, mShiLoc, matShi);
	}
}