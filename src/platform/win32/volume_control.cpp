#include "volume_control.h"




#define MICROSOFT_WINDOWS_WINBASE_H_DEFINE_INTERLOCKED_CPLUSPLUS_OVERLOADS 0

#include <initguid.h>
#include <audioclient.h>
#include <audiopolicy.h>
#include <mmdeviceapi.h>

static ISimpleAudioVolume *GetSimpleAudioVolume();

DEFINE_GUID(IID_IMMDeviceEnumerator, 0XA95664D2, 0X9614, 0X4F35, 0XA7, 0X46, 0XDE, 0X8D, 0XB6, 0X36, 0X17, 0XE6);
DEFINE_GUID(CLSID_MMDeviceEnumerator, 0XBCDE0395, 0XE52F, 0X467C, 0X8E, 0X3D, 0XC4, 0X57, 0X92, 0X91, 0X69, 0X2E);
DEFINE_GUID(IID_IAudioSessionManager, 0X77AA99A0, 0X1BD6, 0X484F, 0X8B, 0XC7, 0X2C, 0X65, 0X4C, 0X9A, 0X9B, 0X6F);

static void InitializeCom(void) {
  static bool com_initialized;
  if (!com_initialized)
    com_initialized = SUCCEEDED(CoInitialize(NULL));
}

int GetApplicationVolume(void) {
  ISimpleAudioVolume *simple_audio_volume = GetSimpleAudioVolume();
  if (!simple_audio_volume)
    return false;
  float volume_level = -1;
  HRESULT result = simple_audio_volume->GetMasterVolume(&volume_level);
  simple_audio_volume->Release();
  return (int)(volume_level * 100);
}

bool SetApplicationVolume(int volume_level) {
  ISimpleAudioVolume *simple_audio_volume = GetSimpleAudioVolume();
  if (!simple_audio_volume)
    return false;
  HRESULT result = simple_audio_volume->SetMasterVolume((float)(volume_level / 100.0), NULL);
  simple_audio_volume->Release();
  return SUCCEEDED(result);
}

bool SetApplicationMuted(bool muted) {
  ISimpleAudioVolume *simple_audio_volume = GetSimpleAudioVolume();
  if (!simple_audio_volume)
    return false;
  HRESULT result = simple_audio_volume->SetMute(muted, NULL);
  simple_audio_volume->Release();
  return SUCCEEDED(result);
}

static ISimpleAudioVolume *GetSimpleAudioVolume(void) {
  HRESULT result;
  IMMDeviceEnumerator *device_enumerator = NULL;
  IMMDevice *device = NULL;
  IAudioSessionManager *audio_session_manager = NULL;
  ISimpleAudioVolume *simple_audio_volume = NULL;

  InitializeCom();
  
  result = CoCreateInstance(CLSID_MMDeviceEnumerator,
      NULL, CLSCTX_INPROC_SERVER, IID_IMMDeviceEnumerator, (void**)&device_enumerator);
  if (FAILED(result) || device_enumerator == NULL)
    goto done;
  
  result = device_enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &device);
  if (FAILED(result) || device == NULL)
    goto done;
  
  result = device->Activate(IID_IAudioSessionManager, CLSCTX_INPROC_SERVER, NULL, (void**)&audio_session_manager);
  if (FAILED(result) || audio_session_manager == NULL)
    goto done;
  result = audio_session_manager->GetSimpleAudioVolume(&GUID_NULL, 0, &simple_audio_volume);

done:
  if (device_enumerator) device_enumerator->Release();
  if (device) device->Release();
  if (audio_session_manager) audio_session_manager->Release();

  return simple_audio_volume;
}
