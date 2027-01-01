#define  _CRT_SECURE_NO_WARNINGS

#include "windows.h"
#include "stdio.h"
#include "varargs.h"
#include "mciplayer.h"

#define DXWMAXLOGSIZE 4096

#define WINMMLOGGING
#ifdef WINMMLOGGING
void OutTrace(const char *format, ...)
{
	va_list al;
	static FILE *fp=NULL; // GHO: thread safe???
	char sBuf[DXWMAXLOGSIZE+1];

	// enable logging only when log=1 in winmm.ini
	static int bLogging = 0xFF;
	static DWORD dwTick0;
	if(bLogging == 0xFF){
		bLogging = GetPrivateProfileInt(gWinmmRoom, "log", 0, gIniPath);
		dwTick0 = GetTickCount();
	}
	if(!bLogging) return;

	if (fp == NULL) {
		fp = fopen(".\\winmm.log", "w+");
		if(fp == NULL) return;
	}

	if(bLogging > 1){
		DWORD tCount = GetTickCount() - dwTick0;
		fprintf(fp, "[%05.5d:%03.3d] ", tCount/1000, tCount%1000);
	}
	va_start(al, format);
	vsprintf_s(sBuf, DXWMAXLOGSIZE, format, al);
	sBuf[DXWMAXLOGSIZE]=0; // just in case of log truncation
	va_end(al);
	fputs(sBuf, fp);
	fflush(fp); 
}
#else
void OutTrace(const char *format, ...){}
#endif
