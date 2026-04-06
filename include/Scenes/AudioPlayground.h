#include "glScene.h"
#include "Utils/constants.h"
#include <windows.h>
#include <mmreg.h>
#include <Audioclient.h>
#include "AssetTypes/AudioSource.h"
#include <mmdeviceapi.h>
class AudioPlayground : public glScene {
public:
	AudioPlayground() = default;
	virtual void renderLoop(GLFWwindow* window, double currentTime, renderState& state);
	virtual void initOpenglProgram(GLFWwindow* window, renderState& state);
	virtual void setupRenderData(renderState& state);
	virtual void grabEvent(GLFWwindow* win);
	virtual void launchProgram();
	static void window_size_callback(GLFWwindow* win, int newWidth, int newHeight);
	HRESULT PlayAudioStream(AudioSource* pMySource);

	WAVEFORMATEX wavefmx;
};