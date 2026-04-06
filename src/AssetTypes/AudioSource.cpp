#include "AssetTypes/AudioSource.h"

AudioSource::AudioSource(WavFile wav)
{
	wavSource = wav;
}

HRESULT AudioSource::SetFormat(WAVEFORMATEX* pwfx)
{
	return E_NOTIMPL;
}

HRESULT AudioSource::LoadData(UINT32 bufferFrameCount, BYTE* pData, DWORD* flags)
{
	UINT32 bytesToCopy = bufferFrameCount * wavSource.BlockAlign;
	

	if (currentPosition+bytesToCopy > wavSource.data.size())
	{
		if (currentPosition < wavSource.data.size())
		{
			std::vector<unsigned char> temp;

			for (int i = currentPosition; i < wavSource.data.size(); i++)
			{
				temp.push_back(wavSource.data[i]);
			}

			for (int i = wavSource.data.size(); i < bytesToCopy; i++)
			{
				temp.push_back(0);
			}

			memcpy(pData, temp.data(), bytesToCopy);
		}
		else
		{
			*flags = AUDCLNT_BUFFERFLAGS_SILENT;
			memset(pData, 0, bytesToCopy);
		}
	}
	else
	{
		memcpy(pData, wavSource.data.data() + currentPosition, bytesToCopy);
	}

	currentPosition += bytesToCopy;

	return S_OK;
}
