#include "Scenes/CubeMaps.h"
#include <iostream>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <filesystem>
#include "Mesh/Sphere.h"
#include "Mesh/Torus.h"
#include "MemoryManagers/AssetManager.h"

void CubeMaps::renderLoop(GLFWwindow* window, double currentTime, renderState& state)
{
	glClear(GL_DEPTH_BUFFER_BIT);
	glClear(GL_COLOR_BUFFER_BIT);

	glUseProgram(state.renderingProgram);
	GLint loc = glGetUniformLocation(state.renderingProgram, "samp");
	glUniform1i(loc, 0);
	//Skybox

	state.mMat = glm::mat4(1.0f);

	state.mMat = glm::translate(state.mMat, glm::vec3(0,0,10));

	state.mMat = glm::rotate(state.mMat, (float)currentTime, glm::vec3(0.0f, 0.2f, 0.0f));

	glUniformMatrix4fv(state.mLoc, 1, GL_FALSE, glm::value_ptr(state.mMat));
	glUniformMatrix4fv(state.vLoc, 1, GL_FALSE, glm::value_ptr(state.vMat));
	glUniformMatrix4fv(state.pLoc, 1, GL_FALSE, glm::value_ptr(state.pMat));

	glBindVertexArray(state.vao[1]);

	glDisable(GL_DEPTH_TEST);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, state.textures[0]);
	glDrawArrays(GL_TRIANGLES, 0, state.vertexCounts[1]);
	glEnable(GL_DEPTH_TEST);

	//Scene cube
	state.mMat = glm::mat4(1.0f);

	state.mMat = glm::rotate(state.mMat, (float)currentTime, glm::vec3(0.0f, 1.0f, 0.0f));

	glUniformMatrix4fv(state.mLoc, 1, GL_FALSE, glm::value_ptr(state.mMat));
	glUniformMatrix4fv(state.vLoc, 1, GL_FALSE, glm::value_ptr(state.vMat));
	glUniformMatrix4fv(state.pLoc, 1, GL_FALSE, glm::value_ptr(state.pMat));

	glBindVertexArray(state.vao[0]);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, state.genTexture);

	glDrawArrays(GL_TRIANGLES, 0, state.vertexCounts[0]);
}

void CubeMaps::initOpenglProgram(GLFWwindow* window, renderState& state)
{
	setupRenderData(state);

	int width, height;
	glfwGetFramebufferSize(window, &width, &height);

	state.sizeX = width;
	state.sizeY = height;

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
	if (asman->g_textureInfos[currentTextureIndex]->channels == 1) format = GL_RED;
	else if (asman->g_textureInfos[currentTextureIndex]->channels == 3) format = GL_RGB;
	else if (asman->g_textureInfos[currentTextureIndex]->channels == 4) format = GL_RGBA;
	else {
		std::cout << "Unsupported channel count: " << asman->g_textureInfos[currentTextureIndex]->channels << "\n";
		return;
	}
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, asman->g_textureInfos[currentTextureIndex]->width, asman->g_textureInfos[currentTextureIndex]->height, 0, format, GL_UNSIGNED_BYTE, asman->g_textureInfos[currentTextureIndex]->data);
	glGenerateMipmap(GL_TEXTURE_2D);

	//
	//
	//

	glfwGetFramebufferSize(window, &state.width, &state.height);
	state.aspect = (float)state.width / (float)state.height;
	state.pMat = glm::perspective(1.0472f, state.aspect, 0.1f, 1000.0f);

	glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 10);
	glm::vec3 cameraTarget = glm::vec3(0.0f, 0.0f, 0.0f);
	glm::vec3 upVector = glm::vec3(0.0f, 1.0f, 0.0f);

	state.vMat = glm::lookAt(cameraPos, cameraTarget, upVector);


	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);

	state.mLoc = glGetUniformLocation(state.renderingProgram, "m_matrix");
	state.vLoc = glGetUniformLocation(state.renderingProgram, "v_matrix");
	state.pLoc = glGetUniformLocation(state.renderingProgram, "p_matrix");

	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	asman->generateTextureByNameAndIndex(0,"alien.jpg",state);
}

void CubeMaps::setupRenderData(renderState& state)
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

	float skyboxTexCoord[72] = {
 1.00f, 0.66f, 1.00f, 0.33f, 0.75f, 0.33f, // back face lower right
0.75f, 0.33f, 0.75f, 0.66f, 1.00f, 0.66f, // back face upper left
0.75f, 0.33f, 0.50f, 0.33f, 0.75f, 0.66f, // right face lower right
0.50f, 0.33f, 0.50f, 0.66f, 0.75f, 0.66f, // right face upper left
0.50f, 0.33f, 0.25f, 0.33f, 0.50f, 0.66f, // front face lower right
0.25f, 0.33f, 0.25f, 0.66f, 0.50f, 0.66f, // front face upper left
0.25f, 0.33f, 0.00f, 0.33f, 0.25f, 0.66f, // left face lower right
0.00f, 0.33f, 0.00f, 0.66f, 0.25f, 0.66f, // left face upper left
0.25f, 0.33f, 0.50f, 0.33f, 0.50f, 0.00f, // bottom face upper right
0.50f, 0.00f, 0.25f, 0.00f, 0.25f, 0.33f, // bottom face lower left
0.25f, 1.00f, 0.50f, 1.00f, 0.50f, 0.66f, // top face upper right
0.50f, 0.66f, 0.25f, 0.66f, 0.25f, 1.00f // top face lower left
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


	glBindVertexArray(state.vao[1]);
	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[2]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertexPositions), vertexPositions, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[3]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxTexCoord), skyboxTexCoord, GL_STATIC_DRAW);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(1);
}

void CubeMaps::grabEvent(GLFWwindow* win)
{

}

void CubeMaps::launchProgram()
{
	if (!glfwInit()) { exit(EXIT_FAILURE); }

	renderState renderState;

	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	GLFWwindow* window = glfwCreateWindow(1000, 1000, "Cube maps", NULL, NULL);

	glfwMakeContextCurrent(window);
	glfwSetWindowUserPointer(window, (&renderState));

	if (glewInit() != GLEW_OK) { exit(EXIT_FAILURE); }
	glfwSwapInterval(1);

	glfwSetWindowSizeCallback(window, window_size_callback);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	initOpenglProgram(window, renderState);

	while (!glfwWindowShouldClose(window))
	{
		renderLoop(window, glfwGetTime(), renderState);
		glfwSwapBuffers(window);
		glfwPollEvents();
		grabEvent(window);
	}

	glfwDestroyWindow(window);
	glfwTerminate();
	exit(EXIT_SUCCESS);
}

void CubeMaps::window_size_callback(GLFWwindow* win, int newWidth, int newHeight)
{
	void* raw = glfwGetWindowUserPointer(win);
	renderState* state = static_cast<renderState*>(raw);
	state->aspect = (float)newWidth / (float)newHeight;
	glViewport(0, 0, newWidth, newHeight);
	state->pMat = glm::perspective(1.0472f, state->aspect, 0.1f, 1000.0f);
}