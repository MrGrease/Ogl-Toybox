#pragma once
#include "basicLight.h"
#include <cmath>
#include <glm/trigonometric.hpp>

struct spotLight : public basicLight {
	glm::vec3 direction;
	float cutoff;
	float exponent;

	//Converts the given cutoff angle to a cut off factor that can be used to directly compare
	float getCutoffFactor()
	{
		return std::cos(glm::radians(cutoff));
	}

	spotLight(const glm::vec3& p, const std::array<float, 4>& a, const std::array<float, 4>& d, const std::array<float, 4>& s, const glm::vec3& dir,float cut,float expo) :
		basicLight(p,a,d,s),direction(dir),cutoff(cut),exponent(expo)
	{
	}
};