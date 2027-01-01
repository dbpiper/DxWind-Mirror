#define  _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>
#include "dxwplay.h"

void InitRootPath()
{
	HMODULE hModule = GetModuleHandle(NULL);
	if (hModule != NULL){
		char *p;
		char *pLastSlash;
		// Use GetModuleFileName() with module handle to get the path
		GetModuleFileName(hModule, sRootPath, MAX_PATH); 
		p = sRootPath;
		while (p=strchr(p, '\\')) {
			pLastSlash = p;
			p = p + 1;
		}
		*pLastSlash = (char)0;
	}
	bSetPath = TRUE;
}

#ifdef PLAYDEBUG

DWORD dwTick0 = 0;

void soundlog(const char *format, ...)
{
	static FILE *ftrace = NULL; 
	va_list al;
	if(!ftrace){
		// beware: don't call log soundlog befores RootPath initialization!
		char sTracePath[MAX_PATH];
		sprintf_s(sTracePath, MAX_PATH, "%s\\dxwplay.log", sRootPath);
		ftrace = fopen(sTracePath, "w");
		if(!ftrace) {
			ftrace = fopen(".\\dxwplay.log", "w");
			if(!ftrace){
				MessageBox(0, "Can't write to log file!", "dxwplay", 0);
				return;
			}
		}

		dwTick0 = GetTickCount();
	}

#ifdef TRACETIME
	DWORD tCount = GetTickCount() - dwTick0;
	fprintf(ftrace, "[%05.5d:%03.3d] ", tCount/1000, tCount%1000);
#endif // TRACETIME
	va_start(al, format);
	__try{
		vfprintf(ftrace, format, al);
	} 
	__except(EXCEPTION_EXECUTE_HANDLER)
	{
		fprintf(ftrace, "***\n");
	}
	fflush(ftrace);
}
#endif
