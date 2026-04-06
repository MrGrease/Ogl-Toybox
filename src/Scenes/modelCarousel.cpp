#include "Scenes/ModelCarousel.h"
#include <iostream>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <filesystem>
#include "Mesh/Sphere.h"
#include "Mesh/Torus.h"
#include "MemoryManagers/AssetManager.h"

void modelCarousel::renderLoop(GLFWwindow* window, double currentTime, renderState& state)
{
	glClear(GL_DEPTH_BUFFER_BIT);
	glClear(GL_COLOR_BUFFER_BIT);

	glUseProgram(state.renderingProgram);

	state.mMat = glm::mat4(1.0f);

	state.mMat = glm::rotate(state.mMat, (float)currentTime, glm::vec3(0.0f, 1.0f, 0.0f));


	glUniformMatrix4fv(state.mLoc, 1, GL_FALSE, glm::value_ptr(state.mMat));
	glUniformMatrix4fv(state.vLoc, 1, GL_FALSE, glm::value_ptr(state.vMat));
	glUniformMatrix4fv(state.pLoc, 1, GL_FALSE, glm::value_ptr(state.pMat));

	glBindVertexArray(state.vao[currentMesh]);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, state.genTexture);

	if (currentMesh == 2)
	{
		glDrawElements(GL_TRIANGLES, state.vertexCounts[currentMesh], GL_UNSIGNED_INT, 0);
	}
	else
	{
		glDrawArrays(GL_TRIANGLES, 0, state.vertexCounts[currentMesh]);
	}

	if (currentTime - state.lastUpdate > 0.5)
	{
		swapToTheNextTexture(true, state);
		state.lastUpdate = currentTime;
	}

}

void modelCarousel::initOpenglProgram(GLFWwindow* window, renderState& state)
{
	setupRenderData(state);

	//
	//Handle Shader
	//

	state.renderingProgram = glCreateProgram();

	assetManager* asman = assetManager::getInstance();

	std::filesystem::path vertShaderPath(asman->shaderHome / "vertTexturing.glsl");
	std::filesystem::path fragShaderPath(asman->shaderHome / "fragTexturing.glsl");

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

	//
	//Create a texture
	//

	glGenTextures(1, &state.genTexture);
	glBindTexture(GL_TEXTURE_2D, state.genTexture);

	/*glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);*/


	GLenum format;
	if (asman->g_textureInfos[0]->channels == 1) format = GL_RED;
	else if (asman->g_textureInfos[0]->channels == 3) format = GL_RGB;
	else if (asman->g_textureInfos[0]->channels == 4) format = GL_RGBA;
	else {
		std::cout << "Unsupported channel count: " << asman->g_textureInfos[0]->channels << "\n";
		return;
	}
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, asman->g_textureInfos[0]->width, asman->g_textureInfos[0]->height, 0, format, GL_UNSIGNED_BYTE, asman->g_textureInfos[0]->data);
	glGenerateMipmap(GL_TEXTURE_2D);

	//
	//
	//

	glfwGetFramebufferSize(window, &state.width, &state.height);
	state.aspect = (float)state.width / (float)state.height;
	state.pMat = glm::perspective(1.0472f, state.aspect, 0.1f, 1000.0f);

	glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 400.0f);
	glm::vec3 cameraTarget = glm::vec3(0.0f, 0.0f, 0.0f);
	glm::vec3 upVector = glm::vec3(0.0f, 1.0f, 0.0f);

	state.vMat = glm::lookAt(cameraPos, cameraTarget, upVector);


	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);

	state.mLoc = glGetUniformLocation(state.renderingProgram, "m_matrix");
	state.vLoc = glGetUniformLocation(state.renderingProgram, "v_matrix");
	state.pLoc = glGetUniformLocation(state.renderingProgram, "p_matrix");
}

void modelCarousel::setupRenderData(renderState& state)
{
	// Cube vertex positions (36 vertices, 6 faces × 2 triangles × 3 vertices)
	// Each face is composed of 2 triangles (6 vertices)
	float vertexPositions[108] = {
		// FRONT FACE (-Z)
		-1.0f,  1.0f, -1.0f,  // Top left
		-1.0f, -1.0f, -1.0f,  // Bottom left
		 1.0f, -1.0f, -1.0f,  // Bottom right
		 1.0f, -1.0f, -1.0f,  // Bottom right
		 1.0f,  1.0f, -1.0f,  // Top right
		-1.0f,  1.0f, -1.0f,  // Top left

		// RIGHT FACE (+X)
		 1.0f, -1.0f, -1.0f,  // Bottom left
		 1.0f, -1.0f,  1.0f,  // Bottom right
		 1.0f,  1.0f, -1.0f,  // Top left
		 1.0f, -1.0f,  1.0f,  // Bottom right
		 1.0f,  1.0f,  1.0f,  // Top right
		 1.0f,  1.0f, -1.0f,  // Top left

		 // BACK FACE (+Z)
		  1.0f, -1.0f,  1.0f,  // Bottom left
		 -1.0f, -1.0f,  1.0f,  // Bottom right
		  1.0f,  1.0f,  1.0f,  // Top left
		 -1.0f, -1.0f,  1.0f,  // Bottom right
		 -1.0f,  1.0f,  1.0f,  // Top right
		  1.0f,  1.0f,  1.0f,  // Top left

		  // LEFT FACE (-X)
		  -1.0f, -1.0f,  1.0f,  // Bottom left
		  -1.0f, -1.0f, -1.0f,  // Bottom right
		  -1.0f,  1.0f,  1.0f,  // Top left
		  -1.0f, -1.0f, -1.0f,  // Bottom right
		  -1.0f,  1.0f, -1.0f,  // Top right
		  -1.0f,  1.0f,  1.0f,  // Top left

		  // BOTTOM FACE (-Y)
		  -1.0f, -1.0f,  1.0f,  // Back left
		   1.0f, -1.0f,  1.0f,  // Back right
		   1.0f, -1.0f, -1.0f,  // Front right
		   1.0f, -1.0f, -1.0f,  // Front right
		  -1.0f, -1.0f, -1.0f,  // Front left
		  -1.0f, -1.0f,  1.0f,  // Back left

		  // TOP FACE (+Y)
		  -1.0f,  1.0f, -1.0f,  // Front left
		   1.0f,  1.0f, -1.0f,  // Front right
		   1.0f,  1.0f,  1.0f,  // Back right
		   1.0f,  1.0f,  1.0f,  // Back right
		  -1.0f,  1.0f,  1.0f,  // Back left
		  -1.0f,  1.0f, -1.0f   // Front left
	};

	// Texture coordinates (36 vertices × 2 coords)
	// Standard UV mapping: (0,0) = bottom-left, (1,1) = top-right
	float cubeTextCoord[72] = {
		// FRONT FACE
		0.0f, 1.0f,  // Top left
		0.0f, 0.0f,  // Bottom left
		1.0f, 0.0f,  // Bottom right
		1.0f, 0.0f,  // Bottom right
		1.0f, 1.0f,  // Top right
		0.0f, 1.0f,  // Top left

		// RIGHT FACE
		0.0f, 0.0f,  // Bottom left
		1.0f, 0.0f,  // Bottom right
		0.0f, 1.0f,  // Top left
		1.0f, 0.0f,  // Bottom right
		1.0f, 1.0f,  // Top right
		0.0f, 1.0f,  // Top left

		// BACK FACE
		0.0f, 0.0f,  // Bottom left
		1.0f, 0.0f,  // Bottom right
		0.0f, 1.0f,  // Top left
		1.0f, 0.0f,  // Bottom right
		1.0f, 1.0f,  // Top right
		0.0f, 1.0f,  // Top left

		// LEFT FACE
		0.0f, 0.0f,  // Bottom left
		1.0f, 0.0f,  // Bottom right
		0.0f, 1.0f,  // Top left
		1.0f, 0.0f,  // Bottom right
		1.0f, 1.0f,  // Top right
		0.0f, 1.0f,  // Top left

		// BOTTOM FACE
		0.0f, 1.0f,  // Back left
		1.0f, 1.0f,  // Back right
		1.0f, 0.0f,  // Front right
		1.0f, 0.0f,  // Front right
		0.0f, 0.0f,  // Front left
		0.0f, 1.0f,  // Back left

		// TOP FACE
		0.0f, 0.0f,  // Front left
		1.0f, 0.0f,  // Front right
		1.0f, 1.0f,  // Back right
		1.0f, 1.0f,  // Back right
		0.0f, 1.0f,  // Back left
		0.0f, 0.0f   // Front left
	};

	glGenVertexArrays(numVAOs, state.vao);
	glBindVertexArray(state.vao[0]);
	glGenBuffers(numVBOs, state.vbo);

	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[0]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertexPositions), vertexPositions, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[1]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(cubeTextCoord), cubeTextCoord, GL_STATIC_DRAW);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(1);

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
	state.vertexCounts[1] = pvalues.size() / 3;

	glBindVertexArray(state.vao[1]);
	// put the vertices into buffer #2
	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[2]);
	glBufferData(GL_ARRAY_BUFFER, pvalues.size() * 4, &pvalues[0], GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(0);
	// put the texture coordinates into buffer #3
	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[3]);
	glBufferData(GL_ARRAY_BUFFER, tvalues.size() * 4, &tvalues[0], GL_STATIC_DRAW);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(1);
	// put the normals into buffer #4
	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[4]);
	glBufferData(GL_ARRAY_BUFFER, nvalues.size() * 4, &nvalues[0], GL_STATIC_DRAW);
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(2);


	torus myTorus;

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


	glBindVertexArray(state.vao[2]);
	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[5]); // vertex positions
	glBufferData(GL_ARRAY_BUFFER, torusPValues.size() * 4, &torusPValues[0], GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[6]); // texture coordinates
	glBufferData(GL_ARRAY_BUFFER, torusTValues.size() * 4, &torusTValues[0], GL_STATIC_DRAW);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(1);
	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[7]); // normal vectors
	glBufferData(GL_ARRAY_BUFFER, torusNValues.size() * 4, &torusNValues[0], GL_STATIC_DRAW);
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(2);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, state.vbo[8]); // indices
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, torusIndices.size() * 4, &torusIndices[0], GL_STATIC_DRAW);

	state.vertexCounts[2] = myTorus.getNumIndices();

	//Get space shuttle

	assetManager* asman = assetManager::getInstance();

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

	glBindVertexArray(state.vao[3]);

	//VBO for vertex locations
	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[9]);
	glBufferData(GL_ARRAY_BUFFER, shuttlePValues.size() * 4, &shuttlePValues[0], GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(0);

	//VBO for texture coodrinates
	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[10]);
	glBufferData(GL_ARRAY_BUFFER, shuttleTValues.size() * 4, &shuttleTValues[0], GL_STATIC_DRAW);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(1);

	//VBO for normal vectors
	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[11]);
	glBufferData(GL_ARRAY_BUFFER, shuttleNValues.size() * 4, &shuttleNValues[0], GL_STATIC_DRAW);
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(2);

	state.vertexCounts[3] = numObjVertices;
}

void modelCarousel::grabEvent(GLFWwindow* win)
{
	void* raw = glfwGetWindowUserPointer(win);
	renderState* state = static_cast<renderState*>(raw);

	// W key - previous texture
	bool sKeyPressed = (glfwGetKey(win, GLFW_KEY_S) == GLFW_PRESS);
	if (sKeyPressed && !sKeyWasPressed) {
		currentMesh > 0 ? --currentMesh : currentMesh = maxMesh;
	}
	sKeyWasPressed = sKeyPressed;

	// S key - next texture
	bool wKeyPressed = (glfwGetKey(win, GLFW_KEY_W) == GLFW_PRESS);
	if (wKeyPressed && !wKeyWasPressed) {
		currentMesh < maxMesh ? ++currentMesh : currentMesh = 0;
	}
	wKeyWasPressed = wKeyPressed;

	// A key - previous texture
	bool aKeyPressed = (glfwGetKey(win, GLFW_KEY_A) == GLFW_PRESS);
	if (aKeyPressed && !aKeyWasPressed) {
		swapToTheNextTexture(false, *state);
	}
	aKeyWasPressed = aKeyPressed;

	// D key - next texture
	bool dKeyPressed = (glfwGetKey(win, GLFW_KEY_D) == GLFW_PRESS);
	if (dKeyPressed && !dKeyWasPressed) {
		swapToTheNextTexture(true, *state);
	}
	dKeyWasPressed = dKeyPressed;
}

void modelCarousel::swapToTheNextTexture(bool forwards, renderState& state)
{
	glBindTexture(GL_TEXTURE_2D, state.genTexture);

	assetManager* asman = assetManager::getInstance();

	if (forwards)
	{
		asman->currentlySelectedTexture == asman->g_textureCount - 1 ? asman->currentlySelectedTexture = 0 : asman->currentlySelectedTexture++;
	}
	else
	{
		asman->currentlySelectedTexture == 0 ? asman->currentlySelectedTexture = 0 : asman->currentlySelectedTexture--;
	}

	GLenum format;
	if (asman->g_textureInfos[asman->currentlySelectedTexture]->channels == 1) format = GL_RED;
	else if (asman->g_textureInfos[asman->currentlySelectedTexture]->channels == 3) format = GL_RGB;
	else if (asman->g_textureInfos[asman->currentlySelectedTexture]->channels == 4) format = GL_RGBA;
	else {
		std::cout << "Unsupported channel count: " << asman->g_textureInfos[asman->currentlySelectedTexture]->channels << "\n";
		return;
	}


	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, asman->g_textureInfos[asman->currentlySelectedTexture]->width, asman->g_textureInfos[asman->currentlySelectedTexture]->height, 0, format, GL_UNSIGNED_BYTE, asman->g_textureInfos[asman->currentlySelectedTexture]->data);
	glGenerateMipmap(GL_TEXTURE_2D);

}

void modelCarousel::launchProgram()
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

void modelCarousel::window_size_callback(GLFWwindow* win, int newWidth, int newHeight) {
	void* raw = glfwGetWindowUserPointer(win);
	renderState* state = static_cast<renderState*>(raw);
	state->aspect = (float)newWidth / (float)newHeight;
	glViewport(0, 0, newWidth, newHeight);
	state->pMat = glm::perspective(1.0472f, state->aspect, 0.1f, 1000.0f);
}