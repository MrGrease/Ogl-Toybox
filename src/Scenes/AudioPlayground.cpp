#include "Scenes/AudioPlayground.h"
#include <glm/ext/matrix_clip_space.hpp>
#include <filesystem>
#include <iostream>
#include <fstream>
#include "AssetTypes/WavFile.h"
#include <bit>
#include "Utils/Utils.h"
#include <windows.h>
#include <mmreg.h>
#define FMT_HEADER_BLOCK 0x20746D66
#define DATA_HEADER_BLOCK 0x61746164

#define REFTIMES_PER_SEC  10000000
#define REFTIMES_PER_MILLISEC  10000

#define EXIT_ON_ERROR(hres)  \
              if (FAILED(hres)) { goto Exit; }
#define SAFE_RELEASE(punk)  \
              if ((punk) != NULL)  \
                { (punk)->Release(); (punk) = NULL; }


void AudioPlayground::renderLoop(GLFWwindow* window, double currentTime, renderState& state)
{
	// No loop
}

void AudioPlayground::initOpenglProgram(GLFWwindow* window, renderState& state)
{
	setupRenderData(state);
}

void AudioPlayground::setupRenderData(renderState& state)
{
	std::vector<std::filesystem::path> pathList;
	std::filesystem::path audioFolder = ASSETS_DIR "/audio";

	for (const auto& entry : std::filesystem::directory_iterator(audioFolder))
	{
		const std::filesystem::path& filePath = entry.path();

		if (filePath.extension() == ".wav")
		{
			std::cout << "Gathering... " << filePath.filename() << std::endl;
			pathList.push_back(filePath);
		}
		else
		{
			std::cout << "Incompatible file type " << filePath.extension();
		}
	}

	std::ifstream fileStream(pathList[0], std::ios::binary);

	std::vector<unsigned char> wavBuffer((std::istreambuf_iterator<char>(fileStream)),std::istreambuf_iterator<char>());

	for (int i = 0; i < 12; i++)
	{
		std::cout << "Wav buffer byte " << i << " " << wavBuffer[i] << std::endl;
	}

	uint32_t currentHeaderBlock;
	int currentBlockIndex = 0;
	int i = 12;
	int blockStart = -1;
	int currentMode = 0;//0 for format reading

	WavFile wav;

	while (i < wavBuffer.size())
	{
		if (currentMode == 0) {
			std::copy(wavBuffer.begin() + i,
				wavBuffer.begin() + i + 4,
				(unsigned char*)&currentHeaderBlock);

			unsigned int ChunkSize = read_uint32_le(wavBuffer, i + 4);

			currentBlockIndex =  i + 8;

			switch (currentHeaderBlock)
			{
				case FMT_HEADER_BLOCK:
					std::cout << "we have found a format block" << " it is of size " << ChunkSize << std::endl;
					std::cout << "Parsing fmt block..." << std::endl;

					wav.Format = read_uint16_le(wavBuffer,currentBlockIndex);
					wav.Channels = read_uint16_le(wavBuffer, currentBlockIndex+2);
					wav.SampleRate = read_uint32_le(wavBuffer, currentBlockIndex + 4);
					wav.ByteRate = read_uint32_le(wavBuffer, currentBlockIndex + 8);
					wav.BlockAlign = read_uint16_le(wavBuffer, currentBlockIndex + 12);
					wav.BitsPerSample = read_uint16_le(wavBuffer, currentBlockIndex + 14);


					break;
				case DATA_HEADER_BLOCK:
					std::cout << "we have found a data block" << " it is of size " << ChunkSize << std::endl;

					for (int j = 0; j < ChunkSize; j++)
					{
						wav.data.push_back(wavBuffer[currentBlockIndex +j]);
					}
					std::cout << "Data block loaded" << std::endl;
					break;
				default:
					std::cout << "we have found an UNKNOWN block" << " it is of size " << ChunkSize << " ";
					std::cout << currentHeaderBlock;  // prints raw characters
					std::cout << std::endl;
					break;
			}

			//Move i to the next block
			i = i + ChunkSize + 8;
		}
	}

	//fill the wavefmx class variable
	wavefmx.wFormatTag = wav.Format;
	wavefmx.nChannels = wav.Channels;
	wavefmx.nSamplesPerSec = wav.SampleRate;
	wavefmx.nAvgBytesPerSec = wav.ByteRate;
	wavefmx.nBlockAlign = wav.BlockAlign;
	wavefmx.wBitsPerSample = wav.BitsPerSample;
	wavefmx.cbSize = 0;

	AudioSource* myAudioSource = new AudioSource(wav);

	PlayAudioStream(myAudioSource);

	delete myAudioSource;
}


void AudioPlayground::grabEvent(GLFWwindow* win)
{
}

void AudioPlayground::launchProgram()
{
	if (!glfwInit()) { exit(EXIT_FAILURE); }

	renderState renderState;
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	GLFWwindow* window = glfwCreateWindow(600, 600, "Audio playground", NULL, NULL);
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

void AudioPlayground::window_size_callback(GLFWwindow* win, int newWidth, int newHeight)
{
	void* raw = glfwGetWindowUserPointer(win);
	renderState* state = static_cast<renderState*>(raw);
	state->aspect = (float)newWidth / (float)newHeight;
	glViewport(0, 0, newWidth, newHeight);
	state->pMat = glm::perspective(1.0472f, state->aspect, 0.1f, 1000.0f);
}


HRESULT AudioPlayground::PlayAudioStream(AudioSource* pMySource)
{
	HRESULT hr;
	REFERENCE_TIME hnsRequestedDuration = REFTIMES_PER_SEC;
	REFERENCE_TIME hnsActualDuration;
	IMMDeviceEnumerator* pEnumerator = NULL;
	IMMDevice* pDevice = NULL;
	IAudioClient* pAudioClient = NULL;
	IAudioRenderClient* pRenderClient = NULL;
	WAVEFORMATEX* pwfx = &wavefmx;
	UINT32 bufferFrameCount;
	UINT32 numFramesAvailable;
	UINT32 numFramesPadding;
	BYTE* pData;
	DWORD flags = 0;

	hr = CoCreateInstance(
		CLSID_MMDeviceEnumerator, NULL,
		CLSCTX_ALL, IID_IMMDeviceEnumerator,
		(void**)&pEnumerator);
	EXIT_ON_ERROR(hr)

		hr = pEnumerator->GetDefaultAudioEndpoint(
			eRender, eConsole, &pDevice);
	EXIT_ON_ERROR(hr)

		hr = pDevice->Activate(
			IID_IAudioClient, CLSCTX_ALL,
			NULL, (void**)&pAudioClient);
	EXIT_ON_ERROR(hr)

		hr = pAudioClient->GetMixFormat(&pwfx);
	EXIT_ON_ERROR(hr)

		hr = pAudioClient->Initialize(
			AUDCLNT_SHAREMODE_SHARED,
			0,
			hnsRequestedDuration,
			0,
			pwfx,
			NULL);
	EXIT_ON_ERROR(hr)

		// Tell the audio source which format to use.
		//hr = pMySource->SetFormat(pwfx);
	//EXIT_ON_ERROR(hr)

		// Get the actual size of the allocated buffer.
		hr = pAudioClient->GetBufferSize(&bufferFrameCount);
	EXIT_ON_ERROR(hr)

		hr = pAudioClient->GetService(
			IID_IAudioRenderClient,
			(void**)&pRenderClient);
	EXIT_ON_ERROR(hr)

		// Grab the entire buffer for the initial fill operation.
		hr = pRenderClient->GetBuffer(bufferFrameCount, &pData);
	EXIT_ON_ERROR(hr)

		// Load the initial data into the shared buffer.
		hr = pMySource->LoadData(bufferFrameCount, pData, &flags);
	EXIT_ON_ERROR(hr)

		hr = pRenderClient->ReleaseBuffer(bufferFrameCount, flags);
	EXIT_ON_ERROR(hr)

		// Calculate the actual duration of the allocated buffer.
		hnsActualDuration = (double)REFTIMES_PER_SEC *
		bufferFrameCount / pwfx->nSamplesPerSec;

	hr = pAudioClient->Start();  // Start playing.
	EXIT_ON_ERROR(hr)


		// Each loop fills about half of the shared buffer.
		while (flags != AUDCLNT_BUFFERFLAGS_SILENT)
		{
			// Sleep for half the buffer duration.
			Sleep((DWORD)(hnsActualDuration / REFTIMES_PER_MILLISEC / 2));

			// See how much buffer space is available.
			hr = pAudioClient->GetCurrentPadding(&numFramesPadding);
			EXIT_ON_ERROR(hr)

				numFramesAvailable = bufferFrameCount - numFramesPadding;

			// Grab all the available space in the shared buffer.
			hr = pRenderClient->GetBuffer(numFramesAvailable, &pData);
			EXIT_ON_ERROR(hr)

				// Get next 1/2-second of data from the audio source.
				hr = pMySource->LoadData(numFramesAvailable, pData, &flags);
			EXIT_ON_ERROR(hr)

				hr = pRenderClient->ReleaseBuffer(numFramesAvailable, flags);
			EXIT_ON_ERROR(hr)
		}

	// Wait for last data in buffer to play before stopping.
	Sleep((DWORD)(hnsActualDuration / REFTIMES_PER_MILLISEC / 2));

	hr = pAudioClient->Stop();  // Stop playing.
	EXIT_ON_ERROR(hr)

		Exit:
	CoTaskMemFree(pwfx);
	SAFE_RELEASE(pEnumerator)
		SAFE_RELEASE(pDevice)
		SAFE_RELEASE(pAudioClient)
		SAFE_RELEASE(pRenderClient)

		return hr;
}
