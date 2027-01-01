#define  _CRT_SECURE_NO_WARNINGS

#include "windows.h"
#include "stdio.h"
#include "varargs.h"

#define DXWMAXLOGSIZE 4096

#define WINMMLOGGING
#ifdef WINMMLOGGING
void OutTrace(const char *format, ...)
{
	va_list al;
	static FILE *fp=NULL; // GHO: thread safe???
	char sBuf[DXWMAXLOGSIZE+1];

	if (fp == NULL) {
		fp = fopen(".\\audiere_proxy.log", "w+");
		if(fp == NULL) return;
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
