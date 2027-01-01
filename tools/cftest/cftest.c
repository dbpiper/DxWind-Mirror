#define  _CRT_SECURE_NO_WARNINGS
#include "windows.h"
#include "stdio.h"
#include "string.h"
#include "stdlib.h"
#include "ctype.h"

char *sret(HANDLE f)
{
	char *ret;
	if(f) {
		ret = (f && (f != INVALID_HANDLE_VALUE)) ? "ok" : "fail";
	}
	else
		ret = "null";
	return ret;
}

void cftest(char *path)
{
	HANDLE f;
	SetLastError(0);
	f = CreateFileA(path, 0, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	printf("CreateFile(0): ret=%s err=%d\n", sret(f), GetLastError());
	if(f && (f != INVALID_HANDLE_VALUE)) CloseHandle(f);
	SetLastError(0);
	f = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	printf("CreateFile(GENERIC_READ): ret=%s err=%d\n", sret(f), GetLastError());
	if(f && (f != INVALID_HANDLE_VALUE)) CloseHandle(f);
	SetLastError(0);
	f = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	printf("CreateFile(GENERIC_WRITE): ret=%s err=%d\n", sret(f), GetLastError());
	if(f && (f != INVALID_HANDLE_VALUE)) CloseHandle(f);
	SetLastError(0);
	f = CreateFileA(path, GENERIC_READ|GENERIC_WRITE, FILE_SHARE_READ|FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	printf("CreateFile(GENERIC_READ+WRITE): ret=%s err=%d\n", sret(f), GetLastError());
	if(f && (f != INVALID_HANDLE_VALUE)) CloseHandle(f);
	SetLastError(0);
	f = CreateFileA(path, GENERIC_ALL, FILE_SHARE_READ|FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	printf("CreateFile(GENERIC_ALL): ret=%s err=%d\n", sret(f), GetLastError());
	if(f && (f != INVALID_HANDLE_VALUE)) CloseHandle(f);
}

int main(int argc, char *argv[])
{
	char *file;
	if(argc == 1){
		printf("cftest: (c)gho 2021\n"
			"syntax: cftest <paths> ...\n");
		exit(0);
	}
	for (int i=1; i<argc; i++) {
		file = argv[i];
		cftest(file);
	}
}