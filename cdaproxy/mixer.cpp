#include <windows.h>
#include "mciproxy.h"

UINT MixerCDMuteID;
UINT MixerCDVolumeID;
BOOL MixerCDMuteStatus;
UINT MixerCDVolumeLevel = 0xFFFF;

extern BOOL IsWithinMCICall;
extern void (*pplr_setvolume)(int);

void emuSetVolume(UINT nVolume)
{
	IsWithinMCICall = TRUE;
	(*pplr_setvolume)(nVolume);
	IsWithinMCICall = FALSE;
}

MMRESULT WINAPI extmixerGetControlDetailsA(HMIXEROBJ hmxobj, LPMIXERCONTROLDETAILS pmxcd, DWORD fdwDetails)
{
	MMRESULT ret;
	char *ApiRef = "mixerGetControlDetailsA";

	if(!emulateCDMixer) return (*pmixerGetControlDetailsA)(hmxobj, pmxcd, fdwDetails);

#ifndef DXW_NOTRACES
	char *sDetails[] = {"MIXER", "WAVEOUT", "WAVEIN", "MIDIOUT", "MIDIIN", "AUX", "", ""};
	OutTraceSND("%s: hmxobj=%#x details=%#x(%s:%s%s)\n", 
		ApiRef, hmxobj, fdwDetails, 
		fdwDetails & MIXER_SETCONTROLDETAILSF_CUSTOM ? "CUSTOM" : "VALUE",
		fdwDetails & MIXER_OBJECTF_HANDLE ? "H" : "",
		sDetails[(fdwDetails & 0x70000000) >> 28]
		);
	if(IsTraceSND){
		OutTrace("< cbStruct=%d\n", pmxcd->cbStruct);
		OutTrace("< dwControlID=%#x\n", pmxcd->dwControlID);
		OutTrace("< cChannels=%d\n", pmxcd->cChannels);
		if(fdwDetails & MIXER_SETCONTROLDETAILSF_CUSTOM){
			OutTrace("< hwndOwner=%#x\n", pmxcd->hwndOwner);
		}
		else {
			OutTrace("< cMultipleItems=%d\n", pmxcd->cMultipleItems);
		}
	}
	OutTrace("< cbDetails=%d\n", pmxcd->cbDetails);
#endif // DXW_NOTRACES

	if(emulateCDMixer && 
		((fdwDetails == 0x80000000) || (fdwDetails == 0x00000000))){
		if(pmxcd->dwControlID == MixerCDMuteID){
			*(DWORD *)(pmxcd->paDetails) = (DWORD)MixerCDMuteStatus;
			OutTraceSND("%s: EMULATE CD GET MUTE %d\n", ApiRef, MixerCDMuteStatus);
			return MMSYSERR_NOERROR;
		}
		if(pmxcd->dwControlID == MixerCDVolumeID){
			*(DWORD *)(pmxcd->paDetails) = MixerCDVolumeLevel;
			DWORD nVolume = (MixerCDVolumeLevel * 100) / 0xFFFF;
			OutTraceSND("%s: EMULATE CD GET VOLUME %d%%\n", ApiRef, nVolume);
			return MMSYSERR_NOERROR;
		}
	}

	ret = (*pmixerGetControlDetailsA)(hmxobj, pmxcd, fdwDetails);
	if(ret) {
		OutTraceE("%s: ERROR res=%#x(%s)\n", ApiRef, ret, mmErrorString(ret));
		return ret;
	}

//#ifndef DXW_NOTRACES
//	if(IsDebugSND) dumpMixerControlDetails(pmxcd, fdwDetails);
//#endif // DXW_NOTRACES

	return ret;
}

MMRESULT WINAPI extmixerSetControlDetails(HMIXEROBJ hmxobj, LPMIXERCONTROLDETAILS pmxcd, DWORD fdwDetails)
{
	MMRESULT ret;
	char *ApiRef = "mixerSetControlDetails";

#ifndef DXW_NOTRACES
	char *sDetails[] = {"MIXER", "WAVEOUT", "WAVEIN", "MIDIOUT", "MIDIIN", "AUX", "", ""};
	OutTraceSND("%s: hmxobj=%#x details=%#x(%s:%s%s)\n", 
		ApiRef, hmxobj, fdwDetails, 
		fdwDetails & MIXER_SETCONTROLDETAILSF_CUSTOM ? "CUSTOM" : "VALUE",
		fdwDetails & MIXER_OBJECTF_HANDLE ? "H" : "",
		sDetails[(fdwDetails & 0x70000000) >> 28]
		);
	//if(IsDebugSND) dumpMixerControlDetails(pmxcd, fdwDetails);
#endif // DXW_NOTRACES

	if(emulateCDMixer && 
		((fdwDetails == 0x80000000) || (fdwDetails == 0x00000000))){
		if(pmxcd->dwControlID == MixerCDMuteID){
			BOOL bMute = (BOOL)*(DWORD *)(pmxcd->paDetails);
			OutTraceSND("%s: EMULATE CD SET MUTE %d\n", ApiRef, bMute);
			if(bMute) {
				MixerCDMuteStatus = TRUE;
				emuSetVolume(0);
			}
			else {
				UINT nVolume;
				MixerCDMuteStatus = FALSE;
				nVolume = (MixerCDVolumeLevel * 100) / 0xFFFF;
				emuSetVolume(nVolume);
			}
			return MMSYSERR_NOERROR;
		}
		if(pmxcd->dwControlID == MixerCDVolumeID){
			MixerCDVolumeLevel = *(DWORD *)(pmxcd->paDetails);
			if(!MixerCDMuteStatus){ // v2.05.58 fix
				DWORD nVolume = (MixerCDVolumeLevel * 100) / 0xFFFF;
				OutTraceSND("%s: EMULATE CD SET VOLUME %d%%\n", ApiRef, nVolume);
				emuSetVolume(nVolume);
			}
			return MMSYSERR_NOERROR;
		}
	}

	ret = (*pmixerSetControlDetails)(hmxobj, pmxcd, fdwDetails);
	if(ret) {
		OutTraceE("%s: ERROR res=%#x(%s)\n", ApiRef, ret, mmErrorString(ret));
	}
	return ret;
}

