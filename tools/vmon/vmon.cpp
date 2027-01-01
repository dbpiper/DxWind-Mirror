// dlldump.cpp : Defines the entry point for the console application.
//

#include <windows.h>
#include <winnt.h>
#include <assert.h>
#include <ctime>
#include "stdafx.h"

void DumpMode(DEVMODE DevMode) 
{
	char timeString[80];
	time_t _tm =time(NULL);
	struct tm *curtime = localtime(&_tm);
	strcpy(timeString, asctime(curtime));
	timeString[strlen(timeString)-1] = 0;
	printf("%s: size (W x H)=(%d x %d) bpp=%d freq=%dHz\n",
		timeString,
		DevMode.dmPelsWidth,
		DevMode.dmPelsHeight,
		DevMode.dmBitsPerPel,
		DevMode.dmDisplayFrequency);
	fflush(stdout);
}

int main(int argc, char* argv[])
{
	DEVMODE DevMode, NewMode;
	memset(&DevMode, 0, sizeof(DevMode));
	DevMode.dmSize = sizeof(DevMode);

	EnumDisplaySettings(NULL, ENUM_CURRENT_SETTINGS, &DevMode);
	printf("Initial display settings dev=\"%ls\":\n", DevMode.dmDeviceName);
	DumpMode(DevMode);

	while(1){
		//MSG Msg;
		//if(GetMessageW(&Msg, 0, WM_DISPLAYCHANGE, WM_DISPLAYCHANGE)){
		//	memset(&DevMode, 0, sizeof(DevMode));
		//	DevMode.dmSize = sizeof(DevMode);
		//	EnumDisplaySettings(NULL, ENUM_CURRENT_SETTINGS, &DevMode);
		//	printf("Changed display settings dev=\"%ls\":\n", DevMode.dmDeviceName);
		//	DumpMode(DevMode);
		//}
		//else {
			Sleep(1000);
			memset(&NewMode, 0, sizeof(NewMode));
			NewMode.dmSize = sizeof(NewMode);
			EnumDisplaySettings(NULL, ENUM_CURRENT_SETTINGS, &NewMode);
			if(memcmp(&DevMode, &NewMode, sizeof(DEVMODE))){
				printf("Changed display settings:\n");
				DumpMode(NewMode);
				memcpy(&DevMode, &NewMode, sizeof(DEVMODE));
			}
		//}
	}

	return 0;
}

