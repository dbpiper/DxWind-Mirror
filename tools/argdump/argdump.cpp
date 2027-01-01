// argdump.cpp : Defines the entry point for the console application.
//

#define _CRT_SECURE_NO_WARNINGS

#include <windows.h>
#include <ctime>
#include "stdafx.h"
#include "stdio.h"

//extern int GetCurrentDirectory(int, char *);
int _tmain(int argc, _TCHAR* argv[])
{
	FILE *log;
	TCHAR bPath[MAX_PATH+1];
	DWORD res;
	time_t rawtime;
	struct tm * timeinfo;
	char buffer[80];

	time (&rawtime);
	timeinfo = localtime(&rawtime);
	strftime(buffer, sizeof(buffer), "%d-%m-%Y %H:%M:%S", timeinfo);

	log=fopen("argdump.txt", "a");

	fprintf(log, "argdump @%s\n", buffer);
	res = GetCurrentDirectory(MAX_PATH, bPath);
	if(res)  fprintf(log, "working folder=\"%ls\"\n", bPath);
	fprintf(log, "commandline=\"%s\"\n", GetCommandLineA());
	for(int i=0; i<argc; i++) fprintf(log, "ARG[%d]=\"%ls\"\n", i, argv[i]);
	fclose(log);
	return 0;
}

