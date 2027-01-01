// argdump.cpp : Defines the entry point for the console application.
//

#define _CRT_SECURE_NO_WARNINGS

#include <windows.h>
#include <ctime>
#include "stdafx.h"
#include "stdio.h"

#define MAXREADLEN 1024*1024*720
#define BUFSIZE 1024*32

//extern int GetCurrentDirectory(int, char *);
int _tmain(int argc, _TCHAR* argv[])
{
	FILE *raw;
	HANDLE cdh;
	char path[20];
	char drive;
	int len;
	LONG seek;
	DWORD read;
	VOID *buf;

	printf("syntax: cddump <drive> <seek> <length>\n");

	drive = (char)argv[1][0];
	seek = atol((char *)argv[2]);
	len = atol((char *)argv[3]);
	sprintf(path, "\\\\.\\%c:", drive);
	printf("dumping %d bytes @%d from %c:\n", len, seek, drive);
	if((len <= 0) || (len > MAXREADLEN)) {
		printf("invalid length=%d\n", len);
		exit(1);	
	}
	cdh = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, NULL, NULL);
	if(cdh == INVALID_HANDLE_VALUE){
		printf("open device %c: failed. error=%d\n", drive, GetLastError());
		exit(1);
	}
	buf = malloc(BUFSIZE);
	if(!buf){
		printf("alloc failed. error=%d\n", GetLastError());
		exit(1);
	}
	//if(INVALID_SET_FILE_POINTER == SetFilePointer(cdh, seek, NULL, FILE_BEGIN)){
	//	printf("seek failed. error=%d\n", GetLastError());
	//	exit(1);
	//}
	raw = fopen("$RAWDISK", "wb+");
	if(!raw){
		printf("$RAWDISK creation failed. error=%d\n", GetLastError());
		exit(1);
	}
	if(fseek(raw, seek, SEEK_SET)){
		printf("fseek failed. error=%d\n", GetLastError());
		exit(1);
	}
	while (seek < len) {
		if(INVALID_SET_FILE_POINTER == SetFilePointer(cdh, seek, NULL, FILE_BEGIN)){
			seek += 1;
			if((seek & 0xFFF) ==0) printf("*");
			continue;
		}
		if(!ReadFile(cdh, buf, BUFSIZE, &read, NULL)){
			seek += 1;
			if((seek & 0xFFF) ==0) printf(".");
			continue;
		}
		if(read == 0){
			seek += 1;
			if((seek & 0xFFF) ==0) printf("-");
			continue;
		}
		if(fseek(raw, seek, SEEK_SET)){
			printf("fseek failed. error=%d\n", GetLastError());
			exit(1);
		}
		//printf("dump %d bytes @%d\n", read, seek);
		if(fwrite(buf, 1, read, raw) != read){
			printf("write truncated. len=%d\n", len);
			exit(1);
		}
		seek += read;
		printf("[%x]", seek >> 10);
	}
	fclose(raw);
}

