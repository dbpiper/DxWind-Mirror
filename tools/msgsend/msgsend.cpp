#define  _CRT_SECURE_NO_WARNINGS
#include "windows.h"
#include "stdio.h"
#include "string.h"
#include "stdlib.h"
#include "ctype.h"

int main(int argc, char *argv[])
{
	HWND hwnd;
	UINT msg;
	LPARAM lparam;
	WPARAM wparam;

	if(argc < 3) {
		printf("syntax: msgsend <hwnd> <msg> [<wparam> <lparam>]\n");
		return 0;
	}

	printf("argc=%d\n", argc);

	hwnd = (HWND)atoi(argv[1]);

	lparam = wparam = 0;
	if(!stricmp(argv[2],"move")){
		msg = WM_MOVE;
		wparam = 0;
		if(argc == 5) lparam = atoi(argv[3]) | (atoi(argv[4]) << 16);
	}
	else 
	if(!stricmp(argv[2],"size")){
		msg = WM_SIZE;
		wparam = 0;
		if(argc == 5) lparam = atoi(argv[3]) | (atoi(argv[4]) << 16);
	}
	else {
		msg = atoi(argv[2]);
		if(argc == 5) {
			wparam = atoi(argv[3]);
			lparam = atoi(argv[4]);
		}
	}
	printf("sendmsg hwnd=%#x msg=%#x wparam=%#x lparam=%#x\n", hwnd, msg, wparam, lparam);
	if(!SendMessageA(hwnd, msg, wparam, lparam)){
		printf("error %d\n", GetLastError());
	};

}
