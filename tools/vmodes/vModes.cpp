
#define  _CRT_SECURE_NO_WARNINGS

#include "windows.h"
#include "stdio.h"
#include "string.h"
#include "stdlib.h"
#include "ctype.h"

#define COMPACT TRUE

char *hexdump(unsigned char *Buffer, int len)
{
	static char sHexBuffer[3*sizeof(DEVMODEA)+12];
	char *s;
	if(!Buffer) return "(NULL)";
	s=sHexBuffer;
	for (int i=0; i<len; i++){
		sprintf(s, "%02.2X,", Buffer[i]); 
		s += 3;
	}
	*(--s)=0; // eliminate last comma
	return sHexBuffer;
}

void dumpMode(int i, DEVMODEA *mode)
{
	char modeString[81];
	switch(i){
		case ENUM_CURRENT_SETTINGS:
			strcpy(modeString, "CurrentSetting");
			break;
		case ENUM_REGISTRY_SETTINGS:
			strcpy(modeString, "RegistrySetting");
			break;
		default:
			sprintf(modeString, "DisplaySetting[%i]", i);
			break;
	}
	if(COMPACT){
		printf("\t%s: bpp=%d size=(%dx%d) flags=%d freq=%d\n", 
			modeString,
			mode->dmBitsPerPel,
			mode->dmPelsWidth,
			mode->dmPelsHeight,
			mode->dmDisplayFlags,
			mode->dmDisplayFrequency);
		//printf("%s\n", hexdump((LPBYTE)mode, sizeof(DEVMODEA)));
		printf("dmFields=%#x dmColor=%d dmDuplex=%d dmYResolution=%d dmTTOption=%d dmCollate=%d\n", 
			mode->dmFields, mode->dmColor, mode->dmDuplex, mode->dmYResolution, mode->dmTTOption, mode->dmCollate);
	}
	else{
		printf("\t%s:\n", modeString);
		printf("\t\tdmBitsPerPel: %d\n", mode->dmBitsPerPel);
		printf("\t\tdmPelsWidth: %d\n", mode->dmPelsWidth);
		printf("\t\tdmPelsHeight: %d\n", mode->dmPelsHeight);
		printf("\t\tdmDisplayFlags: %#x\n", mode->dmDisplayFlags);
		printf("\t\tdmDisplayFrequency: %d\n", mode->dmDisplayFrequency);
	}
}

int main(int argc, char *argv[])
{
	DEVMODEA devMode;
	printf("------------ vModes v1.00.00\n");

	printf("------------ DisplayDevice\n");
	for(int iDisplayDevice=0; ;iDisplayDevice++){
		DISPLAY_DEVICEA DisplayDevice;
		memset(&DisplayDevice, 0, sizeof(DISPLAY_DEVICEA)); // just in case ...
		DisplayDevice.cb = sizeof(DISPLAY_DEVICEA);
		if(!EnumDisplayDevices(NULL, iDisplayDevice, &DisplayDevice, 0)) break;
		printf("DisplayDevice[%i]:\n", iDisplayDevice);
		printf("\tDevName: %.32s\n", DisplayDevice.DeviceName);
		printf("\tDevStr.: %.32s\n", DisplayDevice.DeviceString);
		printf("\tFlags  : %#x\n", DisplayDevice.StateFlags);
		printf("\tDevId  : %.128s\n", DisplayDevice.DeviceID);
		printf("\tDevKey : %.128s\n", DisplayDevice.DeviceKey);

		memset(&devMode, 0, sizeof(DEVMODEA));
		devMode.dmSize = sizeof(DEVMODEA);
		if(EnumDisplaySettings(DisplayDevice.DeviceName, ENUM_CURRENT_SETTINGS, &devMode)) dumpMode(ENUM_CURRENT_SETTINGS, &devMode);

		memset(&devMode, 0, sizeof(DEVMODEA));
		devMode.dmSize = sizeof(DEVMODEA);
		if(EnumDisplaySettings(DisplayDevice.DeviceName, ENUM_REGISTRY_SETTINGS, &devMode)) dumpMode(ENUM_REGISTRY_SETTINGS, &devMode);

		for(int iDisplayMode=0; ;iDisplayMode++){
			memset(&devMode, 0, sizeof(DEVMODEA));
			devMode.dmSize = sizeof(DEVMODEA);
			if(!EnumDisplaySettings(DisplayDevice.DeviceName, iDisplayMode, &devMode)) break;
			dumpMode(iDisplayMode, &devMode);		}
	}

	getchar();
	printf("------------ end\n");
}

