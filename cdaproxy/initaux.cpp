#include <windows.h>
#include "mciproxy.h"

#define pGetProcAddress GetProcAddress

extern UINT MixerCDVolumeLevel;

void InitializeAux()
{
	int auxNumDevs;
	OutTrace("InitializeAux...\n");
	auxNumDevs = (*pauxGetNumDevs)();
	OutTraceSND("auxNumDevs=%d\n", auxNumDevs);
}