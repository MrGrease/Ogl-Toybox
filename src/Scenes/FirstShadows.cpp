#include "Scenes/FirstShadows.h"
#include <iostream>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <filesystem>
#include "Mesh/torus.h"
#include "Mesh/sphere.h"
#include "MemoryManagers/assetManager.h"
#include "Utils/constants.h"

float toRadians(float degrees) { return (degrees * 2.0f * 3.14159f) / 360.0f; }
void FirstShadows::renderLoop(GLFWwindow* window, double currentTime, renderState& state)
{
	glClear(GL_DEPTH_BUFFER_BIT);
	glClear(GL_COLOR_BUFFER_BIT);

	glm::vec3 currentLightPos = glm::vec3(sceneLights[0].position);

	lightVmatrix = glm::lookAt(currentLightPos, origin, up);
	lightPmatrix = glm::perspective(toRadians(60.0f), state.aspect, 0.1f, 1000.0f);

	// make the custom frame buffer current, and associate it with the shadow texture
	glBindFramebuffer(GL_FRAMEBUFFER, shadowBuffer);
	glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, shadowTex, 0);

	glDrawBuffer(GL_NONE);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_POLYGON_OFFSET_FILL);	// for reducing
	glPolygonOffset(2.0f, 4.0f);		//  shadow artifacts

	passOne(state);

	glDisable(GL_POLYGON_OFFSET_FILL);	// artifact reduction, continued

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, shadowTex);

	glDrawBuffer(GL_FRONT);

	passTwo(state);

}

void FirstShadows::initOpenglProgram(GLFWwindow* window, renderState& state)
{
	setupRenderData(state);
	setupShadowBuffers(window);

	//
	//Handle Shader
	//

	state.renderingProgram = glCreateProgram();

	assetManager* asman = assetManager::getInstance();

	std::filesystem::path vertShaderPath(asman->shaderHome / "vsshadowmap.glsl");
	std::filesystem::path fragShaderPath(asman->shaderHome / "fsshadowmap.glsl");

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

	state.altProgram = glCreateProgram();

	std::filesystem::path vertShaderPath2(asman->shaderHome / "vsblinphongshadow.glsl");
	std::filesystem::path fragShaderPath2(asman->shaderHome / "fragblinphongshadow.glsl");

	std::string vertShaderContent2 = asman->readShaderFile(vertShaderPath2);
	std::string fragShaderContent2 = asman->readShaderFile(fragShaderPath2);

	vShader = glCreateShader(GL_VERTEX_SHADER);
	fShader = glCreateShader(GL_FRAGMENT_SHADER);

	vsrc = vertShaderContent2.c_str();
	glShaderSource(vShader, 1, &vsrc, nullptr);

	fsrc = fragShaderContent2.c_str();
	glShaderSource(fShader, 1, &fsrc, nullptr);

	glCompileShader(vShader);
	glCompileShader(fShader);

	glAttachShader(state.altProgram, vShader);
	glAttachShader(state.altProgram, fShader);
	glLinkProgram(state.altProgram);

	success = 0;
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

	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);
}

void FirstShadows::setupRenderData(renderState& state)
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

	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[0]);
	glBufferData(GL_ARRAY_BUFFER, torusPValues.size() * 4, &torusPValues[0], GL_STATIC_DRAW);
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

	assetManager* asman = assetManager::getInstance();
	importedModel* myImportedModel = asman->requestModelByPath(ASSETS_DIR "/Models/pyr.obj");


	std::vector<glm::vec3> vert = myImportedModel->getVertices();
	std::vector<glm::vec2> tex = myImportedModel->getTextureCoords();
	std::vector<glm::vec3> norm = myImportedModel->getNormals();
	int numObjVertices = myImportedModel->getNumVertices();

	std::vector<float> PPValues;
	std::vector<float> PTValues;
	std::vector<float> PNValues;

	for (int i = 0; i < numObjVertices; i++) {
		PPValues.push_back((vert[i]).x);
		PPValues.push_back((vert[i]).y);
		PPValues.push_back((vert[i]).z);
		PTValues.push_back((tex[i]).s);
		PTValues.push_back((tex[i]).t);
		PNValues.push_back((norm[i]).x);
		PNValues.push_back((norm[i]).y);
		PNValues.push_back((norm[i]).z);
	}

	glBindVertexArray(state.vao[1]);
	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[4]);
	glBufferData(GL_ARRAY_BUFFER, PPValues.size() * 4, &PPValues[0], GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(0);

	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[5]);
	glBufferData(GL_ARRAY_BUFFER, PTValues.size() * 4, &PTValues[0], GL_STATIC_DRAW);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(1);

	glBindBuffer(GL_ARRAY_BUFFER, state.vbo[6]);
	glBufferData(GL_ARRAY_BUFFER, PNValues.size() * 4, &PNValues[0], GL_STATIC_DRAW);
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(2);

	state.vertexCounts[1] = numObjVertices;
}

void FirstShadows::setupShadowBuffers(GLFWwindow* window) {
	int width, height;
	glfwGetFramebufferSize(window, &width, &height);
	screenSizeX = width;
	screenSizeY = height;

	glGenFramebuffers(1, &shadowBuffer);

	glGenTextures(1, &shadowTex);
	glBindTexture(GL_TEXTURE_2D, shadowTex);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT32,
		screenSizeX, screenSizeY, 0, GL_DEPTH_COMPONENT, GL_FLOAT, 0);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);

	// may reduce shadow border artifacts
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}
void FirstShadows::grabEvent(GLFWwindow* win)
{
	//No events!
}

void FirstShadows::window_size_callback(GLFWwindow* win, int newWidth, int newHeight)
{
	void* raw = glfwGetWindowUserPointer(win);
	renderState* state = static_cast<renderState*>(raw);
	state->aspect = (float)newWidth / (float)newHeight;
	glViewport(0, 0, newWidth, newHeight);
	state->pMat = glm::perspective(1.0472f, state->aspect, 0.1f, 1000.0f);
}

void FirstShadows::launchProgram()
{
	if (!glfwInit()) { exit(EXIT_FAILURE); }

	renderState renderState;
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	GLFWwindow* window = glfwCreateWindow(600, 600, "First shadows",NULL,NULL);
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

void FirstShadows::installLights(GLuint renderingProgram)
{
	float lightPos[3];
	lightPos[0] = sceneLights[0].position.x;
	lightPos[1] = sceneLights[0].position.y;
	lightPos[2] = sceneLights[0].position.z;

	matAmb = thisAmb;
	matDif = thisDif;
	matSpe = thisSpe;
	matShi = thisShi;

	// get the locations of the light and material fields in the shader
	globalAmbLoc = glGetUniformLocation(renderingProgram, "globalAmbient");
	ambLoc = glGetUniformLocation(renderingProgram, "light.ambient");
	diffLoc = glGetUniformLocation(renderingProgram, "light.diffuse");
	specLoc = glGetUniformLocation(renderingProgram, "light.specular");
	posLoc = glGetUniformLocation(renderingProgram, "light.position");
	mAmbLoc = glGetUniformLocation(renderingProgram, "material.ambient");
	mDiffLoc = glGetUniformLocation(renderingProgram, "material.diffuse");
	mSpecLoc = glGetUniformLocation(renderingProgram, "material.specular");
	mShiLoc = glGetUniformLocation(renderingProgram, "material.shininess");

	//  set the uniform light and material values in the shader
	glProgramUniform4fv(renderingProgram, globalAmbLoc, 1, globalAmbient);
	glProgramUniform4fv(renderingProgram, ambLoc, 1, sceneLights[0].ambient.data());
	glProgramUniform4fv(renderingProgram, diffLoc, 1, sceneLights[0].diffuse.data());
	glProgramUniform4fv(renderingProgram, specLoc, 1, sceneLights[0].specular.data());
	glProgramUniform3fv(renderingProgram, posLoc, 1, lightPos);
	glProgramUniform4fv(renderingProgram, mAmbLoc, 1, matAmb);
	glProgramUniform4fv(renderingProgram, mDiffLoc, 1, matDif);
	glProgramUniform4fv(renderingProgram, mSpecLoc, 1, matSpe);
	glProgramUniform1f(renderingProgram, mShiLoc, matShi);
}


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

void FirstShadows::passOne(renderState& state) {
	glUseProgram(state.renderingProgram);

	// draw the torus

	state.mMat = glm::translate(glm::mat4(1.0f), torusLoc);
	state.mMat = glm::rotate(state.mMat, toRadians(25.0f), glm::vec3(1.0f, 0.0f, 0.0f));

	shadowMVP1 = lightPmatrix * lightVmatrix * state.mMat;
	GLuint sLoc = glGetUniformLocation(state.renderingProgram, "shadowMVP");
	glUniformMatrix4fv(sLoc, 1, GL_FALSE, glm::value_ptr(shadowMVP1));


	glBindVertexArray(state.vao[0]);

	glClear(GL_DEPTH_BUFFER_BIT);
	glEnable(GL_CULL_FACE);
	glFrontFace(GL_CCW);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);

	glDrawElements(GL_TRIANGLES, state.vertexCounts[0], GL_UNSIGNED_INT, 0);

	// draw the pyramid

	state.mMat = glm::translate(glm::mat4(1.0f), pyrLoc);
	state.mMat = glm::rotate(state.mMat, toRadians(30.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	state.mMat = glm::rotate(state.mMat, toRadians(40.0f), glm::vec3(0.0f, 1.0f, 0.0f));

	shadowMVP1 = lightPmatrix * lightVmatrix * state.mMat;
	glUniformMatrix4fv(sLoc, 1, GL_FALSE, glm::value_ptr(shadowMVP1));

	glBindVertexArray(state.vao[1]);

	glEnable(GL_CULL_FACE);
	glFrontFace(GL_CCW);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);

	glDrawArrays(GL_TRIANGLES, 0, state.vertexCounts[1]);
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

void FirstShadows::passTwo(renderState& state) {
	glUseProgram(state.altProgram);

	state.mLoc = glGetUniformLocation(state.altProgram, "m_matrix");
	state.vLoc = glGetUniformLocation(state.altProgram, "v_matrix");
	state.pLoc = glGetUniformLocation(state.altProgram, "p_matrix");
	state.nLoc = glGetUniformLocation(state.altProgram, "norm_matrix");
	GLuint sLoc = glGetUniformLocation(state.altProgram, "shadowMVP");

	// draw the torus

	thisAmb[0] = bMatAmb[0]; thisAmb[1] = bMatAmb[1]; thisAmb[2] = bMatAmb[2];  // bronze
	thisDif[0] = bMatDif[0]; thisDif[1] = bMatDif[1]; thisDif[2] = bMatDif[2];
	thisSpe[0] = bMatSpe[0]; thisSpe[1] = bMatSpe[1]; thisSpe[2] = bMatSpe[2];
	thisShi = bMatShi;

	state.vMat = glm::translate(glm::mat4(1.0f), glm::vec3(-cameraLoc.x, -cameraLoc.y, -cameraLoc.z));

	state.mMat = glm::translate(glm::mat4(1.0f), torusLoc);
	state.mMat = glm::rotate(state.mMat, toRadians(25.0f), glm::vec3(1.0f, 0.0f, 0.0f));

	glm::vec3 currentLightPos = glm::vec3(sceneLights[0].position);
	installLights(state.altProgram);

	state.invTrMat = glm::transpose(glm::inverse(state.mMat));
	shadowMVP2 = biasMatrix * lightPmatrix * lightVmatrix * state.mMat;

	glUniformMatrix4fv(state.mLoc, 1, GL_FALSE, glm::value_ptr(state.mMat));
	glUniformMatrix4fv(state.vLoc, 1, GL_FALSE, glm::value_ptr(state.vMat));
	glUniformMatrix4fv(state.pLoc, 1, GL_FALSE, glm::value_ptr(state.pMat));
	glUniformMatrix4fv(state.nLoc, 1, GL_FALSE, glm::value_ptr(state.invTrMat));
	glUniformMatrix4fv(sLoc, 1, GL_FALSE, glm::value_ptr(shadowMVP2));

	glBindVertexArray(state.vao[0]);

	glClear(GL_DEPTH_BUFFER_BIT);
	glEnable(GL_CULL_FACE);
	glFrontFace(GL_CCW);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);

	glDrawElements(GL_TRIANGLES, state.vertexCounts[0], GL_UNSIGNED_INT, 0);

	// draw the pyramid

	thisAmb[0] = gMatAmb[0]; thisAmb[1] = gMatAmb[1]; thisAmb[2] = gMatAmb[2];  // gold
	thisDif[0] = gMatDif[0]; thisDif[1] = gMatDif[1]; thisDif[2] = gMatDif[2];
	thisSpe[0] = gMatSpe[0]; thisSpe[1] = gMatSpe[1]; thisSpe[2] = gMatSpe[2];
	thisShi = gMatShi;

	glBindVertexArray(state.vao[1]);

	state.mMat = glm::translate(glm::mat4(1.0f), pyrLoc);
	state.mMat = glm::rotate(state.mMat, toRadians(30.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	state.mMat = glm::rotate(state.mMat, toRadians(40.0f), glm::vec3(0.0f, 1.0f, 0.0f));

	currentLightPos = glm::vec3(sceneLights[0].position);
	installLights(state.altProgram);

	state.invTrMat = glm::transpose(glm::inverse(state.mMat));
	shadowMVP2 = biasMatrix * lightPmatrix * lightVmatrix * state.mMat;

	glUniformMatrix4fv(state.mLoc, 1, GL_FALSE, glm::value_ptr(state.mMat));
	glUniformMatrix4fv(state.vLoc, 1, GL_FALSE, glm::value_ptr(state.vMat));
	glUniformMatrix4fv(state.pLoc, 1, GL_FALSE, glm::value_ptr(state.pMat));
	glUniformMatrix4fv(state.nLoc, 1, GL_FALSE, glm::value_ptr(state.invTrMat));
	glUniformMatrix4fv(sLoc, 1, GL_FALSE, glm::value_ptr(shadowMVP2));

	glEnable(GL_CULL_FACE);
	glFrontFace(GL_CCW);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);

	glDrawArrays(GL_TRIANGLES, 0, state.vertexCounts[1]);
}
