#include "Scenes/solarSystem.h"
#include <iostream>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <filesystem>
#include "Mesh/torus.h"
#include "Mesh/sphere.h"
#include "MemoryManagers/assetManager.h"

void solarSystem::renderLoop(GLFWwindow* window, double currentTime, renderState& state)
{
	assetManager* asman = assetManager::getInstance();

	glClear(GL_DEPTH_BUFFER_BIT);
	glClear(GL_COLOR_BUFFER_BIT);
	glEnable(GL_CULL_FACE);

	glUseProgram(state.renderingProgram);
	glUniformMatrix4fv(state.pLoc, 1, GL_FALSE, glm::value_ptr(state.pMat));

	glm::vec3 cameraPos(0.0f, 2.0f, 5.0f);
	glm::vec3 cameraLookingAt(0.0f, 0.0f, 0.0f);
	glm::vec3 worldUp(0.0f, 1.0f, 0.0f);

	state.vMat = glm::lookAt(cameraPos, cameraLookingAt, worldUp);
	glUniformMatrix4fv(state.vLoc, 1, GL_FALSE, glm::value_ptr(state.vMat));

	while (!mvStack.empty()) mvStack.pop();
	mvStack.push(state.vMat);

	mvStack.push(mvStack.top());
	mvStack.top() *= glm::translate(glm::mat4(1.0), glm::vec3(0, 0, 0));
	mvStack.push(mvStack.top());
	mvStack.top() *= glm::rotate(glm::mat4(1.0f), (float)currentTime, glm::vec3(0.0f, 0.0f, 1.0f));

	glUniformMatrix4fv(state.mLoc, 1, GL_FALSE, glm::value_ptr(mvStack.top()));

	glBindVertexArray(state.vao[0]);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, state.textures[0]);

	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);
	glFrontFace(GL_CCW); // the pyramid vertices have counter-clockwise winding order

	glDrawArrays(GL_TRIANGLES, 0, state.vertexCounts[0]);
	mvStack.pop();

	mvStack.push(mvStack.top());
	mvStack.top() *= glm::translate(glm::mat4(1.0f), glm::vec3(sin((float)currentTime) * 4.0, 0.0f, cos((float)currentTime) * 4.0));
	mvStack.push(mvStack.top());
	mvStack.top() *= glm::rotate(glm::mat4(1.0f), (float)currentTime, glm::vec3(0.0, 1.0, 0.0));

	glUniformMatrix4fv(state.mLoc, 1, GL_FALSE, glm::value_ptr(mvStack.top()));

	glBindVertexArray(state.vao[0]);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, state.textures[1]);

	glDrawArrays(GL_TRIANGLES, 0, state.vertexCounts[0]);
	mvStack.pop();

	mvStack.push(mvStack.top());
	mvStack.top() *= glm::translate(glm::mat4(1.0f), glm::vec3(sin((float)currentTime) * 2.0f, 0.0f, cos((float)currentTime) * 2.0f));
	mvStack.push(mvStack.top());
	mvStack.top() *= glm::rotate(glm::mat4(1.0f), (float)currentTime, glm::vec3(0.0f, 0.0f, 1.0f));
	mvStack.top() *= glm::scale(glm::mat4(1.0f), glm::vec3(0.25f, 0.25f, 0.25f));

	glUniformMatrix4fv(state.mLoc, 1, GL_FALSE, glm::value_ptr(mvStack.top()));

	glBindVertexArray(state.vao[0]);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, state.textures[2]);

	glDrawArrays(GL_TRIANGLES, 0, state.vertexCounts[0]);

	mvStack.pop();
	mvStack.pop();
	mvStack.pop();
	mvStack.push(mvStack.top());
	mvStack.top() *= glm::translate(glm::mat4(1.0f), glm::vec3(2.0f * sin((float)currentTime * 0.5f) * cos((float)currentTime), 2.0f * cos((float)currentTime * 0.5f), 2.0f * sin((float)currentTime * 0.5f) * sin((float)currentTime)));
	mvStack.push(mvStack.top());
	mvStack.top() *= glm::rotate(glm::mat4(1.0f), (float)currentTime, glm::vec3(0.0f, 0.0f, 1.0f));

	glUniformMatrix4fv(state.mLoc, 1, GL_FALSE, glm::value_ptr(mvStack.top()));

	glBindVertexArray(state.vao[1]);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, state.textures[3]);

	glDrawArrays(GL_TRIANGLES, 0, state.vertexCounts[1]);

	mvStack.pop();
	mvStack.pop();
}

void solarSystem::initOpenglProgram(GLFWwindow* window, renderState& state)
{
	setupRenderData(state);

	//
	//Handle Shader
	//

	state.renderingProgram = glCreateProgram();

	assetManager* asman = assetManager::getInstance();

	std::filesystem::path vertShaderPath(asman->shaderHome / "vert42OrbitTextured.glsl");
	std::filesystem::path fragShaderPath(asman->shaderHome / "frag42OrbitTextured.glsl");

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


	glfwGetFramebufferSize(window, &state.width, &state.height);
	state.aspect = (float)state.width / (float)state.height;
	state.pMat = glm::perspective(1.0472f, state.aspect, 0.1f, 1000.0f);

	state.mLoc = glGetUniformLocation(state.renderingProgram, "m_matrix");
	state.vLoc = glGetUniformLocation(state.renderingProgram, "v_matrix");
	state.pLoc = glGetUniformLocation(state.renderingProgram, "proj_matrix");

}

void solarSystem::setupRenderData(renderState& state)
{
	assetManager* asman = assetManager::getInstance();


	glGenVertexArrays(2, state.vao);
	glBindVertexArray(state.vao[0]);
	glGenBuffers(numVBOs, state.vbo);

	sphere mySphere(100);

	std::vector<int> ind = mySphere.getIndices();
	std::vector<glm::vec3> vert = mySphere.getVertices();
	std::vector<glm::vec2> tex = mySphere.getTexCoords();
	std::vector<glm::vec3> norm = mySphere.getNormals();
	std::vector<float> pvalues; // vertex positions
	std::vector<float> tvalues; // texture coordinates
	std::vector<float> nvalues; // normal vectors
	int numIndices = mySphere.getNumIndices();
	for (int i = 0; i < numIndices; i++) {
		pvalues.push_back((vert[ind[i]]).x);
		pvalues.push_back((vert[ind[i]]).y);
		pvalues.push_back((vert[ind[i]]).z);
		tvalues.push_back((tex[ind[i]]).s);
		tvalues.push_back((tex[ind[i]]).t);
		nvalues.push_back((norm[ind[i]]).x);
		nvalues.push_back((norm[ind[i]]).y);
		nvalues.push_back((norm[ind[i]]).z);
	}
	state.vertexCounts[0] = pvalues.size() / 3;

	glBindVertexArray(state.vao[0]);
	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[0]);
	glBufferData(GL_ARRAY_BUFFER, pvalues.size() * 4, &pvalues[0], GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(0);

	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[1]);
	glBufferData(GL_ARRAY_BUFFER, tvalues.size() * 4, &tvalues[0], GL_STATIC_DRAW);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(1);


	std::vector<glm::vec3> shuttlevert = asman->myModel.getVertices();
	std::vector<glm::vec2> shuttletex = asman->myModel.getTextureCoords();
	std::vector<glm::vec3> shuttlenorm = asman->myModel.getNormals();
	int numObjVertices = asman->myModel.getNumVertices();

	std::vector<float> shuttlePValues;
	std::vector<float> shuttleTValues;
	std::vector<float> shuttleNValues;

	for (int i = 0; i < numObjVertices; i++) {
		shuttlePValues.push_back((shuttlevert[i]).x);
		shuttlePValues.push_back((shuttlevert[i]).y);
		shuttlePValues.push_back((shuttlevert[i]).z);
		shuttleTValues.push_back((shuttletex[i]).s);
		shuttleTValues.push_back((shuttletex[i]).t);
		shuttleNValues.push_back((shuttlenorm[i]).x);
		shuttleNValues.push_back((shuttlenorm[i]).y);
		shuttleNValues.push_back((shuttlenorm[i]).z);
	}

	state.vertexCounts[1] = shuttlePValues.size() / 3;

	glBindVertexArray(state.vao[1]);
	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[2]);
	glBufferData(GL_ARRAY_BUFFER, shuttlePValues.size() * 4, &shuttlePValues[0], GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(0);

	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[3]);
	glBufferData(GL_ARRAY_BUFFER, shuttleTValues.size() * 4, &shuttleTValues[0], GL_STATIC_DRAW);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(1);



	asman->generateTextureByNameAndIndex(0, "sun.jpg", state);
	asman->generateTextureByNameAndIndex(1, "world.jpg", state);
	asman->generateTextureByNameAndIndex(2, "moon.jpg", state);
	asman->generateTextureByNameAndIndex(3, "spstob_1.jpg", state);
}

void solarSystem::grabEvent(GLFWwindow* win)
{
	//Do nothing
}

void solarSystem::window_size_callback(GLFWwindow* win, int newWidth, int newHeight)
{
	void* raw = glfwGetWindowUserPointer(win);
	renderState* state = static_cast<renderState*>(raw);
	state->aspect = (float)newWidth / (float)newHeight;
	glViewport(0, 0, newWidth, newHeight);
	state->pMat = glm::perspective(1.0472f, state->aspect, 0.1f, 1000.0f);
}

void solarSystem::launchProgram()
{
	if (!glfwInit()) { exit(EXIT_FAILURE); }

	renderState renderState;

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	GLFWwindow* window = glfwCreateWindow(600, 600, "Texture Loader", NULL, NULL);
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
