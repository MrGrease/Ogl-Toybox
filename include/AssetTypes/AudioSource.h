#include <Audioclient.h>
#include "WavFile.h"
#include <mmdeviceapi.h>
#include <audioclient.h>
class AudioSource {
public:
	AudioSource(WavFile wav);
	
	HRESULT SetFormat(WAVEFORMATEX* pwfx);
	HRESULT LoadData(UINT32 bufferFrameCount, BYTE* pData, DWORD* flags);


	WavFile wavSource;

	UINT32 currentPosition = 0;
};