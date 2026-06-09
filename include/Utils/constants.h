#pragma once

inline constexpr float toRadians(float degrees) { return (degrees * 2.0f * 3.14159f) / 360.0f; }

// gold material properties
inline constexpr float matAmbArr[4] = { 0.2473f, 0.1995f, 0.0745f, 1.0f };
inline constexpr float matDifArr[4] = { 0.7516f, 0.6065f, 0.2265f, 1.0f };
inline constexpr float matSpeArr[4] = { 0.6283f, 0.5558f, 0.3661f, 1.0f };

// Bronze
inline constexpr float bMatAmb[4] = { 0.2125f, 0.1275f, 0.0540f, 1.0f };
inline constexpr float bMatDif[4] = { 0.7140f, 0.4284f, 0.1814f, 1.0f };
inline constexpr float bMatSpe[4] = { 0.3936f, 0.2719f, 0.1667f, 1.0f };
inline constexpr float bMatShi = 25.6f;

// Gold
inline constexpr float gMatAmb[4] = { 0.2473f, 0.1995f, 0.0745f, 1.0f };
inline constexpr float gMatDif[4] = { 0.7516f, 0.6065f, 0.2265f, 1.0f };
inline constexpr float gMatSpe[4] = { 0.6283f, 0.5559f, 0.3661f, 1.0f };
inline constexpr float gMatShi = 51.2f;

inline glm::mat4 biasMatrix = glm::mat4(
	0.5f, 0.0f, 0.0f, 0.0f,
	0.0f, 0.5f, 0.0f, 0.0f,
	0.0f, 0.0f, 0.5f, 0.0f,
	0.5f, 0.5f, 0.5f, 1.0f);