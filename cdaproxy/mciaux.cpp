#include <windows.h>
#include "mciproxy.h"
#include "mciplayer.h"

#define ApiName(s) char *ApiRef = s
#define dprintf(...) OutTrace(__VA_ARGS__)

UINT VirtualCDAuxDeviceId = 0;
extern DWORD VirtualCDAudioDeviceId;
extern void emuSetVolume(UINT);

MMRESULT WINAPI extauxGetDevCapsA(UINT_PTR uDeviceID, LPAUXCAPSA lpCaps, UINT cbCaps)
{
	MMRESULT ret;
	ApiName("auxGetDevCapsA");

	dprintf("%s: uDeviceID=%#x cbCaps=%d\n", ApiRef, uDeviceID, cbCaps);
#ifndef DXW_NOTRACES
	if(cbCaps != sizeof(AUXCAPSA)) dprintf("%s: mismatched cbCaps expected=%d\n", ApiRef, sizeof(AUXCAPSA));
#endif

	if(!emulateCDAux) return (*pauxGetDevCapsA)(uDeviceID, lpCaps, cbCaps);

	if(uDeviceID == VirtualCDAuxDeviceId) {
		lpCaps->wMid = 2 /*MM_CREATIVE*/;
		lpCaps->wPid = 401 /*MM_CREATIVE_AUX_CD*/;
		lpCaps->vDriverVersion = 1;
		strcpy(lpCaps->szPname, "dxwnd virtual CD");
		lpCaps->wTechnology = AUXCAPS_CDAUDIO;
		lpCaps->dwSupport = AUXCAPS_VOLUME|AUXCAPS_LRVOLUME;
		lpCaps->wReserved1 = 0;

		ret = MMSYSERR_NOERROR;
	}
	else {
		ret = (*pauxGetDevCapsA)(uDeviceID, lpCaps, cbCaps);
		if((ret == 2) && ((uDeviceID == 0) || (uDeviceID == 0xFFFFFFFF))){
			lpCaps->wMid = 2 /*MM_CREATIVE*/;
			lpCaps->wPid = 409 /*MM_CREATIVE_SB16_MIXER*/;
			lpCaps->vDriverVersion = 1;
			strcpy(lpCaps->szPname, "dxwnd virtual mixer");
			lpCaps->wTechnology = AUXCAPS_AUXIN;
			lpCaps->dwSupport = AUXCAPS_VOLUME|AUXCAPS_LRVOLUME;
			lpCaps->wReserved1 = 0;

			ret = MMSYSERR_NOERROR;		
		}
	}

	if(ret){
		OutTraceE("%s: ERROR res=%#x(%s)\n", ApiRef, ret, mmErrorString(ret));
		return ret;
	}

	dprintf("> Mid = %#x\n", lpCaps->wMid);
	dprintf("> Pid = %#x\n", lpCaps->wPid);
	dprintf("> DriverVersion = %#x\n", lpCaps->vDriverVersion);
	dprintf("> Pname = %s\n", lpCaps->szPname);
	dprintf("> Technology = %#x\n", lpCaps->wTechnology);
	dprintf("> Reserved1 = %#x\n", lpCaps->wReserved1);
	dprintf("> Support = %#x\n", lpCaps->dwSupport);
	return ret;
}

MMRESULT WINAPI extauxGetVolume(UINT uDeviceID, LPDWORD lpdwVolume)
{
	MMRESULT res;
	ApiName("auxGetVolume");

	OutTraceSND("%s: uDeviceId=%#x\n", ApiRef, uDeviceID);

	if(!emulateCDAux) return (*pauxGetVolume)(uDeviceID, lpdwVolume);

	if(uDeviceID == VirtualCDAuxDeviceId){
		// "Outlaws" calls auxGetVolume before any mciSendCommand call, 
		// so you have to initialize also here.
		if(!pplr_pump) player_init();

		int volume;
		volume = (*pplr_getvolume)();

		dprintf("> volume=%d%%\n", volume);
		int lvol = (volume * 0xFFFF) / 100;
		*lpdwVolume = (lvol & 0xFFFF) | (lvol & 0xFFFF)<<16;
		dprintf("> volume=%#x\n", *lpdwVolume);
    
		return MMSYSERR_NOERROR;
	}

	res = (*pauxGetVolume)(uDeviceID, lpdwVolume);
	if(res) OutTraceE("%s: ERROR res=%#x(%s)\n", ApiRef, res, mmErrorString(res));
	return res;
}

MMRESULT WINAPI extauxSetVolume(UINT uDeviceID, DWORD dwVolume)
{
	MMRESULT res;
	ApiName("auxSetVolume");

	OutTraceSND("%s: uDeviceId=%#x dwVolume=%#x\n", ApiRef, uDeviceID, dwVolume);

	if(!emulateCDAux) return (*pauxSetVolume)(uDeviceID, dwVolume);

	if(uDeviceID == VirtualCDAuxDeviceId){

		// "Outlaws" calls auxSetVolume before any mciSendCommand call, 
		// so you have to initialize also here.
		if(!pplr_pump) player_init();

		unsigned short left = LOWORD(dwVolume);
		unsigned short right = HIWORD(dwVolume);

		dprintf("> left : %ud (%04X)\n", left, left);
		dprintf("> right: %ud (%04X)\n", right, right);

		//if(dxw.dwFlags9 & LOCKVOLUME) {
		//	dprintf("> volume LOCKED\n");
		//	return MMSYSERR_NOERROR;
		//}

		int volume = ((unsigned int)left * 100) / 0xFFFF;

		//if(dxw.dwFlags10 & SETCDVOLUME) volume = dxw.FixedVolume;

		emuSetVolume(volume);
		dprintf("> Volume=%d%%\n", volume);

		return MMSYSERR_NOERROR;
	}

	res = (*pauxSetVolume)(uDeviceID, dwVolume);
	if(res) OutTraceE("%s: ERROR res=%#x(%s)\n", ApiRef, res, mmErrorString(res));
	return res;
}

UINT WINAPI extauxGetNumDevs(void)
{
	ApiName("auxGetNumDevs");
	UINT ret;

	ret = (*pauxGetNumDevs)();
	OutTraceSND("%s: ret=%d\n", ApiRef, ret);

	if(emulateCDAux){
		// v2.05.36: pretend there's ALWAYS a first device id = 0 for the audio mixer
		if (ret == 0) {
			ret = 1;
			OutTraceSND("%s: adding fake MIXER aux id=0\n", ApiRef);
		}
		VirtualCDAuxDeviceId = ret;
		ret++;
		OutTraceSND("%s: adding fake CD aux id=%d ret=%d\n", 
			ApiRef, VirtualCDAudioDeviceId, ret);
	}

	return ret;
}
