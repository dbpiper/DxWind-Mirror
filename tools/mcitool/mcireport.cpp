#include "stdafx.h"
#include "windows.h"
#include "mcitool.h"

#define DUMPPOSITION

char *encode(DWORD p)
{
	static char buffer[80+1];
	sprintf(buffer,"%02d:%02d:%02d", p & 0xFF, (p & 0xFF00) >> 8, (p & 0xFF0000) >> 16);
	return buffer;
}

char *mciStatus(DWORD status)
{
	char *ret;
	switch(status){
		case MCI_MODE_PLAY: ret = "play"; break;
		case MCI_MODE_PAUSE: ret = "pause"; break;
		case MCI_MODE_STOP: ret = "stop"; break;
		case MCI_MODE_NOT_READY: ret = "not ready"; break;
		case MCI_MODE_SEEK: ret = "seek"; break;
		case MCI_MODE_RECORD: ret = "record"; break;
		default: ret = "???"; break;
	}
	return ret;
}

void StatusReport()
{
	mciStatus_Type currentStatus;
	MCIERROR ret;
	DWORD t;
	t = (GetTickCount() - dwTick0) / 1000;
	MCI_STATUS_PARMS Parms;
	Parms.dwCallback = 0;
	Parms.dwItem = MCI_STATUS_MODE;
	Parms.dwReturn = 0;
	Parms.dwTrack = 0;
	ret = mciSendCommand(mciId, MCI_STATUS, MCI_WAIT | MCI_STATUS_ITEM, (DWORD_PTR)&Parms);
	if(ret) xprintf("ERROR: MCI_STATUS_MODE ret=%d %s\n", ret, mcierr(ret));
	else currentStatus.status = Parms.dwReturn;
	if(Parms.dwReturn == MCI_MODE_PLAY) {
		Parms.dwItem = MCI_STATUS_CURRENT_TRACK;
		Parms.dwReturn = 0;
		Parms.dwTrack = 0;
		ret = mciSendCommand(mciId, MCI_STATUS, MCI_WAIT | MCI_STATUS_ITEM, (DWORD_PTR)&Parms);
		if(ret) xprintf("ERROR: MCI_STATUS_CURRENT_TRACK ret=%d %s\n", ret, mcierr(ret));
		else currentStatus.track = Parms.dwReturn;
		if(gVerbose){
			Parms.dwItem = MCI_STATUS_POSITION;
			Parms.dwReturn = 0;
			Parms.dwTrack = 0;
			ret = mciSendCommand(mciId, MCI_STATUS, MCI_WAIT | MCI_STATUS_ITEM, (DWORD_PTR)&Parms);
			if(ret) xprintf("ERROR: MCI_STATUS_POSITION ret=%d %s\n", ret, mcierr(ret));
			else currentStatus.position = Parms.dwReturn;
		}
		else {
			currentStatus.position = 0; 
		}
	}
	else {
		currentStatus.position = 0; 
	}

	//if(memcmp((LPVOID)&currentStatus, (LPVOID)&lastStatus, sizeof(mciStatus_Type))){
	if ((lastStatus.status != currentStatus.status) ||
		(lastStatus.track != currentStatus.track) ||
		(lastStatus.position != currentStatus.position)){
		if(currentStatus.status == MCI_MODE_PLAY) {
			if(gVerbose){
				if(currentStatus.track != lastStatus.track) xprintf("\n");
				xprintf("@%04.4d: status=%s track=%d position(T:mm:ss]=[%s]\r", 
					t, mciStatus(currentStatus.status), currentStatus.track, encode(currentStatus.position));
			}
			else {
				xprintf("@%04.4d: status=%s track=%d\n", 
					t, mciStatus(currentStatus.status), currentStatus.track);
			}
		}
		else {
			xprintf("@%04.4d: status=%s\n",  t, mciStatus(currentStatus.status));
		}
		lastStatus = currentStatus;
	}
}
