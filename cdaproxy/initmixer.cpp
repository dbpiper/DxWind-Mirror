#include <windows.h>
#include "mciproxy.h"

#define pGetProcAddress GetProcAddress

extern UINT MixerCDMuteID;
extern UINT MixerCDVolumeID;
extern BOOL MixerCDMuteStatus;
extern UINT MixerCDVolumeLevel;

void InitializeMixer()
{
	HMIXER        mixerHandle;
	MIXERCAPS     mixcaps;
	MIXERLINE     mixerline;
	MMRESULT	  err;	
	//MIXERCONTROL mixerControl;
	MIXERLINECONTROLS mixerLineControls;
	MIXERCONTROLDETAILS_UNSIGNED mixerVolume;
	MIXERCONTROLDETAILS_BOOLEAN mixerMute;
	HMODULE hmod;

	typedef MMRESULT (WINAPI *mixerOpen_Type)(LPHMIXER, UINT, DWORD_PTR, DWORD_PTR, DWORD);
	mixerOpen_Type pmixerOpen;
	typedef MMRESULT (WINAPI *mixerClose_Type)(HMIXER);
	mixerClose_Type pmixerClose;
	typedef MMRESULT (WINAPI *mixerGetDevCapsA_Type)(UINT_PTR, LPMIXERCAPSA, UINT);
	mixerGetDevCapsA_Type pmixerGetDevCapsA;
	typedef UINT (WINAPI *mixerGetNumDevs_Type)(void);
	mixerGetNumDevs_Type pmixerGetNumDevs;
	typedef MMRESULT (WINAPI *mixerGetLineInfoA_Type)(HMIXEROBJ, LPMIXERLINEA, DWORD);
	mixerGetLineInfoA_Type pmixerGetLineInfoA;
	typedef MMRESULT (WINAPI *mixerGetLineControlsA_Type)(HMIXEROBJ, LPMIXERLINECONTROLS, DWORD);
	mixerGetLineControlsA_Type pmixerGetLineControlsA;

	OutTrace("InitializeMixer...\n");
	// defaults for Win7+
	MixerCDMuteID = 0x3;
	MixerCDVolumeID = 0x4;

	hmod=LoadLibraryA("winmm.dll");
	if(!hmod) return;
	pmixerOpen=(mixerOpen_Type)(*pGetProcAddress)(hmod,"mixerOpen");
	pmixerClose=(mixerClose_Type)(*pGetProcAddress)(hmod,"mixerClose");
	pmixerGetDevCapsA=(mixerGetDevCapsA_Type)(*pGetProcAddress)(hmod,"mixerGetDevCapsA");
	pmixerGetNumDevs=(mixerGetNumDevs_Type)(*pGetProcAddress)(hmod,"mixerGetNumDevs");
	pmixerGetLineInfoA=(mixerGetLineInfoA_Type)(*pGetProcAddress)(hmod,"mixerGetLineInfoA");
	pmixerGetLineControlsA=(mixerGetLineControlsA_Type)(*pGetProcAddress)(hmod,"mixerGetLineControlsA");
	FreeLibrary(hmod);
	if(!(pmixerOpen && pmixerClose && pmixerGetDevCapsA && pmixerGetNumDevs && pmixerGetLineInfoA && pmixerGetLineControlsA)) return;

	UINT mixCount = (*pmixerGetNumDevs)();
	if(mixCount < 1) return; // no mixers ??
	err = (*pmixerGetDevCapsA)(0, &mixcaps, sizeof(MIXERCAPS));
	if(err) return;
	err = (*pmixerOpen)(&mixerHandle, 0, 0, 0, MIXER_OBJECTF_MIXER);
	if(err) return;
	// Get info about a "CD" type of source line 
	memset(&mixerline, 0, sizeof(MIXERLINE));
	mixerline.cbStruct = sizeof(MIXERLINE);
	mixerline.dwComponentType = MIXERLINE_COMPONENTTYPE_SRC_COMPACTDISC; 
	err = (*pmixerGetLineInfoA)((HMIXEROBJ)mixerHandle, &mixerline, MIXER_GETLINEINFOF_COMPONENTTYPE);
	if(err) return;
	OutTrace("Mixer CD controls: LineID=%d\n", mixerline.dwLineID);
	memset(&mixerLineControls, 0, sizeof(MIXERLINECONTROLS));
	mixerLineControls.cbStruct = sizeof(MIXERLINECONTROLS);
	mixerLineControls.cControls = 1;
	mixerLineControls.dwLineID = mixerline.dwLineID;
	mixerLineControls.pamxctrl = (LPMIXERCONTROLA)&mixerVolume;
	mixerLineControls.cbmxctrl = sizeof(MIXERCONTROLDETAILS_UNSIGNED);
	mixerLineControls.dwControlType = MIXERCONTROL_CONTROLTYPE_VOLUME;
	err = (*pmixerGetLineControlsA)((HMIXEROBJ)mixerHandle, &mixerLineControls, MIXER_GETLINECONTROLSF_ONEBYTYPE);
	if(!err) MixerCDVolumeID = mixerLineControls.dwLineID;
	mixerLineControls.pamxctrl = (LPMIXERCONTROLA)&mixerMute;
	mixerLineControls.cbmxctrl = sizeof(MIXERCONTROLDETAILS_BOOLEAN);
	mixerLineControls.dwControlType = MIXERCONTROL_CONTROLTYPE_MUTE;
	err = (*pmixerGetLineControlsA)((HMIXEROBJ)mixerHandle, &mixerLineControls, MIXER_GETLINECONTROLSF_ONEBYTYPE);
	if(!err) MixerCDMuteID = mixerLineControls.dwLineID;
	(*pmixerClose)(mixerHandle);
	OutTrace("Mixer CD controls: Volume=%d Mute=%d\n", MixerCDVolumeID, MixerCDMuteID);
	//OutTrace("Mixer CD values: Volume=%#x Mute=%#x\n", mixerVolume.dwValue, mixerVolume.dwValue);
	// to be saved ...
	BOOL MixerCDMuteStatus = FALSE;
	UINT MixerCDVolumeLevel = 0xFFFF;
}
