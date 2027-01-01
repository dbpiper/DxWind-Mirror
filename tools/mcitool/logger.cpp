#include "stdafx.h"
#include "windows.h"
#include "mcitool.h"

#define DXWMAXLOGSIZE 4096

void xprintf(const char *format, ...)
{
	va_list al;
	static FILE *fp=NULL; // GHO: thread safe???
	char sBuf[DXWMAXLOGSIZE+1];
	if(gLogging) {
		if (fp == NULL) {
			fp = fopen("mcitool.log", "w+");
			if(fp == NULL) return;
		}
	}

	va_start(al, format);
	vsprintf_s(sBuf, DXWMAXLOGSIZE, format, al);
	sBuf[DXWMAXLOGSIZE]=0; // just in case of log truncation
	va_end(al);
	fputs(sBuf, stdout);
	if(gLogging){
		fputs(sBuf, fp);
		fflush(fp); 
	}
}
