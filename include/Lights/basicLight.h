#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <array>
struct basicLight
{
public:
	glm::vec3 position;
	std::array<float, 4> ambient;
	std::array<float, 4> diffuse;
	std::array<float, 4> specular;

	basicLight(const glm::vec3& p,const std::array<float,4>& a, const std::array<float, 4>& d, const std::array<float, 4>& s) :
	position(p),ambient(a),diffuse(d),specular(s)
	{
	}
};