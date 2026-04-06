#pragma once
#include <cstdint>
#include <vector>

struct WavFile
{
	uint16_t Format;
	uint16_t Channels;
	uint32_t SampleRate;
	uint32_t ByteRate;
	uint16_t BlockAlign;
	uint16_t BitsPerSample;
	std::vector<unsigned char> data;
};