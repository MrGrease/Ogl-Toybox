#include <iostream>
#include "stb_image/stb_image.h"
#include <string>
#include <filesystem>
#include <set>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <unordered_set>
#include "MemoryManagers/AssetManager.h"
#include "Scenes/AudioPlayground.h"
#include "AssetTypes/ImportedModel.h"
#include "MemoryManagers/RenderState.h"
#include "Scenes/ModelCarousel.h"
#include "Scenes/SolarSystem.h"
#include "Scenes/ShadedTorus.h"
#include "Scenes/FirstShadows.h"
#include "Scenes/SecondShadows.h"
#include "Mesh/Sphere.h"
#include "Mesh/Torus.h"
#include "Scenes/CubeMaps.h"
void drawMenu(int& argument)
{
	uint16_t selection = -1;
	
	if (argument != -1)
		selection = argument;

	while (selection != 99)
	{
		std::cout << "\nPlease make a selection\n";
		std::cout << "1. List textures in directory\n";
		std::cout << "2. Load textures into allocator\n";
		std::cout << "3. Unload textures from allocator\n";
		std::cout << "4. Launch Opengl Program\n";
		std::cout << "5. Launch Opengl Orbit Toy\n";
		std::cout << "6. Launch Gouraud shading example\n";
		std::cout << "7. Launch Shadows example\n";
		std::cout << "8. Launch Audio example\n";
		std::cout << "9. Cube map\n";
		std::cout << "99. Exit\n";

		std::cin >> selection;

		assetManager* asman = assetManager::getInstance();
		glScene* scene = nullptr;
		switch (selection) {
		case 1:
			std::cout << "Listing textures!" << std::endl;
			asman->listAllTextures();
			break;
		case 2:
			std::cout << "Loading textures into allocator from texture path..." << std::endl;
			asman->loadTexturesIntoAllocator();
			break;
		case 3:
			std::cout << "You chose three!" << std::endl;
			break;
		case 4:
			std::cout << "Launching" << std::endl;
			scene = new modelCarousel();
			scene->launchProgram();
			delete scene;
			break;
		case 5:
			std::cout << "Launching" << std::endl;
			scene = new solarSystem();
			scene->launchProgram();
			delete scene;
			break;
		case 6:
			std::cout << "Launching" << std::endl;
			scene = new ShadedTorus();
			scene->launchProgram();
			delete scene;
			break;
		case 7:
			std::cout << "Launching" << std::endl;
			scene = new SecondShadows();
			scene->launchProgram();
			delete scene;
			break;
		case 8:
			std::cout << "Launching" << std::endl;
			scene = new AudioPlayground();
			scene->launchProgram();
			delete scene;
			break;
		case 9:
			std::cout << "Launching" << std::endl;
			scene = new CubeMaps();
			scene->launchProgram();
			delete scene;
			break;
		case 99:
			std::cout << "Bye!" << std::endl;
			break;
		default:
			std::cout << "Invalid choice!" << std::endl;
			break;
		}

	}
}

int main(int argc, char* argv[])
{
	std::cout << "Welcome to the glToy app! \n" << argc;
	int argument = -1;
	if (argc == 2) {
		try {
			argument = std::stoi(argv[1]);
			std::cout << "Argument grabbed: " << argument << "\n";
		}
		catch (const std::exception&) {
			std::cerr << "No argument provided\n";
		}
	}

	drawMenu(argument);

	return 0;
}