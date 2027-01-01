// mcitool.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include "windows.h"
#include "mcitool.h"

HWND hNotifyWindow = NULL;
DWORD dwTick0 = 0;
BOOL gVerbose = FALSE;
BOOL gLogging = FALSE;

void WaitForSpace()
{
	xprintf("press ESC key to stop ... \n");
	while(TRUE){
		if (GetKeyState(27) & 0x8000) break;
		Sleep(50); 
	}
	fflush(stdin);
}

char gInputString[1024+1];

DWORD WINAPI GetInput(LPVOID arg)
{
	char s[1024+1];
	while(TRUE) {
		printf("> ");
		gets_s(s, 1024);
		if(!strncmp(s, "sleep ", strlen("sleep "))) {
			int sleepTime = atoi(s + strlen("sleep "));
			xprintf("sleeping %d seconds\n", sleepTime); 
			Sleep(1000 * sleepTime);
			strcpy(s, "");
			continue;
		}
		//if((s[0] == 'q') || (s[0] == 'Q')) {
		//	break;
		//}
		strcpy_s(gInputString, 1024, s);
	}
	return 0;
}

mciStatus_Type lastStatus;

void mciparser(HWND hwnd)
{
	char s[1024+1];
	char r[1024+1];
	MCIERROR ret;
	dwTick0 = GetTickCount();
	lastStatus.status = -1; // invalid value
	gInputString[0] = 0;
	while(1){
		Sleep(1000);

		StatusReport();

		if(strlen(gInputString) == 0) continue;
		strcpy_s(s, 1024, gInputString);
		strcpy_s(gInputString, 1024, "");
		xprintf("< %s\n", s);

		if((s[0] == 'q') || (s[0] == 'Q')) {
			break;
		}
		if(!strncmp(s, "cd ", strlen("cd "))){
			xprintf("cd \"%s\"\n", &s[3]);
			if(SetCurrentDirectory(&s[3])) {
				char wdir[MAX_PATH+1];
				GetCurrentDirectory(MAX_PATH, wdir);
				xprintf("successfully moved to \"%s\"\n", wdir);
			}
			else {
				xprintf("ERROR: err=%d\n", GetLastError());
			}
			continue;
		}
		//if(!strncmp(s, "sleep ", strlen("sleep "))) {
		//	int sleepTime = atoi(s + strlen("sleep "));
		//	xprintf("SLEEP %d\n", sleepTime); 
		//	Sleep(1000 * sleepTime);
		//	continue;
		//}
		else if(s[0] == '!') {
			mciParseForCommand(&s[1], hwnd);
			continue;
		}
		else {
			strcpy_s(r, 1024, "****"); // mark return buffer
			ret=mciSendStringA(s, r, 1024, hwnd);
			if(ret){
				DWORD err, herr;
				err = ret & 0xFFFF;
				herr = (ret >> 16) & 0xFFFF;
				xprintf("ERROR: ret=%d %s\n", err, mcierr(err));
				if(herr) xprintf("SPECIFIC ERROR: %d\n", herr);
			}
			else {
				xprintf("SUCCESS: \"%s\"\n", r);
				if(!strncmp(s, "open", strlen("open"))) mciId = atoi(r);
				if(!strncmp(s, "close", strlen("close"))) mciId = (DWORD)-1;
			}
		}
	}
}

int _tmain(int argc, _TCHAR* argv[])
{
	printf("mcitool: (C)gho 2017-2021\n"
		"\nSyntax: mcitool [-l][-v]\n"
		"-l: log to mcitool.log\n"
		"-v: verbose output\n\n"
		"enter mci string, cd <path> to change working directory, sleep <n> to wait n seconds or q to quit\n"
		"strings beginning with '!' are sent to mciSendCommand\n\n");
	printf("example:\n"
		"\topen cdaudio\n"
		"\tset cdaudio time format tmsf\n"
		"\tplay cdaudio from 6 to 7 notify\n"
		"\tstop cdaudio\n"
		"\tclose cdaudio\n\n");
	for(int i=1; i<argc; i++){
		char *arg = argv[i];
		if(!strcmp(arg, "-v")) gVerbose = TRUE;
		if(!strcmp(arg, "-l")) gLogging = TRUE;
	}
	CreateThread(NULL, 0, DumpMCIMessages, GetConsoleHwnd(), 0, 0);
	//CreateThread(NULL, 0, StatusReport, &mciId, 0, 0);
	CreateThread(NULL, 0, GetInput, NULL, 0, 0);
	Sleep(200);
	mciparser(hNotifyWindow);
	return 0;
}

