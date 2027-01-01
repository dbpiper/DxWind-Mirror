// argdump.cpp : Defines the entry point for the console application.
//

#define _CRT_SECURE_NO_WARNINGS

#include <windows.h>
#include <ctime>
#include "stdafx.h"
#include "stdio.h"

#define MAXREADLEN 1024*512

//extern int GetCurrentDirectory(int, char *);
int _tmain(int argc, _TCHAR* argv[])
{
	FILE *raw;
	HANDLE cdh;
	char path[20];
	char drive;
	int len;
	int seek;
	DWORD read;
	VOID *buf;

	printf("syntax: rawread <drive> <seek> <length>\n");

	drive = (char)argv[1][0];
	seek = atoi((char *)argv[2]);
	len = atoi((char *)argv[3]);
	sprintf(path, "\\\\.\\%c:", drive);
	printf("reading %d bytes from %c:\n", len, drive);
	if((len <= 0) || (len > MAXREADLEN)) {
		printf("invalid length=%d\n", len);
		exit(1);	
	}
	cdh = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_READ, NULL, OPEN_EXISTING, NULL, NULL);
	if(cdh == INVALID_HANDLE_VALUE){
		printf("open device %c: failed. error=%d\n", drive, GetLastError());
		exit(1);
	}
	buf = malloc(len);
	if(!buf){
		printf("alloc failed. error=%d\n", GetLastError());
		exit(1);
	}
	if(INVALID_SET_FILE_POINTER == SetFilePointer(cdh, seek, NULL, FILE_BEGIN)){
		printf("seek failed. error=%d\n", GetLastError());
		exit(1);
	}
	if(!ReadFile(cdh, buf, len, &read, NULL)){
		printf("read failed. error=%d\n", GetLastError());
		exit(1);
	}
	if(len != read){
		printf("read truncated. read=%d\n", read);
		exit(1);
	}
	raw = fopen("$RAWDISK", "w+");
	if(!raw){
		printf("$RAWDISK creation failed. error=%d\n", GetLastError());
		exit(1);
	}
	if(fseek(raw, seek, SEEK_SET)){
		printf("fseek failed. error=%d\n", GetLastError());
		exit(1);
	}
	len = fwrite(buf, 1, read, raw);
	if(len != read){
		printf("write truncated. len=%d\n", len);
		exit(1);
	}
	fclose(raw);
}

