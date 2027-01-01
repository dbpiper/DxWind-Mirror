#include "stdafx.h"
#include "windows.h"
#include "mcitool.h"

DWORD mciId = (DWORD)-1;

static void printMciError(MCIERROR ret)
{
	DWORD err, herr;
	err = ret & 0xFFFF;
	herr = (ret >> 16) & 0xFFFF;
	xprintf("ERROR: ret=%d %s\n", err, mcierr(err));
	if(herr) xprintf("SPECIFIC ERROR: %d\n", herr);
}

void mciParseForCommand(char *cmdstring, HWND hwnd)
{
	char command[20+1];
	char args[80+1];
	int cmd = 0;
	MCIERROR ret;

	strcpy_s(args, 80, "");
	strcpy_s(command, 20, "");
	int n = sscanf_s(cmdstring, "%20s", &command);
	if(n<1) return;
	if(!strcmp(command, "open")) cmd = MCI_OPEN; 
	if(!strcmp(command, "close")) cmd = MCI_CLOSE; 
	if(!strcmp(command, "stop")) cmd = MCI_STOP; 
	if(!strcmp(command, "pause")) cmd = MCI_PAUSE; 
	if(!strcmp(command, "play")) cmd = MCI_PLAY; 
	if(!strcmp(command, "resume")) cmd = MCI_RESUME; 
	if(strlen(cmdstring) > (strlen(command) + 1)){
		strcpy_s(args, 80, cmdstring + strlen(command) + 1);
	}
	//xprintf("DEBUG> cmd=\"%s\" args=\"%s\"\n", command, args);

	if(!cmd) {
		xprintf("UNIMPLEMENTED!\n");
		return;
	}

	switch(cmd){
		case MCI_OPEN:
			{
				MCI_OPEN_PARMSA Param;
				Param.dwCallback = 0;
				Param.lpstrAlias = "";
				Param.lpstrDeviceType = "cdaudio";
				Param.lpstrElementName = "";
				Param.wDeviceID = 0;
				ret = mciSendCommandA(0, MCI_OPEN, MCI_OPEN_TYPE, (DWORD_PTR)&Param);
				if(ret){
					printMciError(ret);
				}
				else {
					mciId = Param.wDeviceID;
					xprintf("SUCCESS: mciId=%#x\n", mciId);
				}
			}
			break;
		case MCI_CLOSE:
		case MCI_PAUSE:
		case MCI_RESUME:
		case MCI_STOP:
			{
				MCI_GENERIC_PARMS Param;
				Param.dwCallback = 0;
				DWORD dwFlags = 0;
				char *pNotify = strstr(cmdstring, "notify");
				if(pNotify) {
					dwFlags |= MCI_NOTIFY;
					Param.dwCallback = (DWORD_PTR)hwnd;
					xprintf("> notify hwnd=%#x\n", Param.dwCallback);
				}
				ret = mciSendCommandA(mciId, cmd, dwFlags, (DWORD_PTR)&Param);
				if(ret){
					printMciError(ret);
				}
				else {
					if(cmd == MCI_CLOSE) mciId = (DWORD)-1;
					xprintf("SUCCESS\n");
				}
			}
			break;
		case MCI_PLAY:
			{
				char *pFrom   = strstr(cmdstring, "from ");
				char *pTo	  = strstr(cmdstring, "to ");
				char *pNotify = strstr(cmdstring, "notify");
				DWORD dwFlags;
				MCI_PLAY_PARMS Param;
				Param.dwCallback = 0;
				Param.dwFrom = 0;
				Param.dwTo = 0;
				dwFlags = 0;
				if(pFrom) {
					dwFlags |= MCI_FROM;
					Param.dwFrom = atoi(pFrom + strlen("from "));
					xprintf("> from=%d\n", Param.dwFrom);
				}
				if(pTo) {
					dwFlags |= MCI_TO;
					Param.dwTo = atoi(pTo + strlen("to "));
					xprintf("> to=%d\n", Param.dwTo);
				}
				if(pNotify) {
					dwFlags |= MCI_NOTIFY;
					Param.dwCallback = (DWORD_PTR)hwnd;
					xprintf("> notify hwnd=%#x\n", Param.dwCallback);
				}
				ret = mciSendCommandA(mciId, MCI_PLAY, dwFlags, (DWORD_PTR)&Param);
				if(ret){
					printMciError(ret);
				}
				else {
					xprintf("SUCCESS\n");
				}
			}
			break;
		default:
			xprintf("UNIMPLEMENTED!\n");
			break;
	}
}
