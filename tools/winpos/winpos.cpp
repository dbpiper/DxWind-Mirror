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
	int x, y, w, h;
	RECT rect;

	if(argc < 4) {
		printf("syntax: winpos <hwnd> <x> <y> [<w> <h>]\n");
		return 0;
	}

	printf("argc=%d\n", argc);

	hwnd = (HWND)atoi(argv[1]);

	x = y = w = h = 0;

	x =  atoi(argv[2]);
	y =  atoi(argv[3]);
	if(argc > 4) {
		w = atoi(argv[4]);
		h = atoi(argv[5]);
	}
	printf("winpos hwnd=%#x msg=%#x x=%d y=%d w=%d h=%d\n", hwnd, msg, x, y, w, h);
    if(!GetWindowRect(hwnd, &rect)){
		printf("GetWindowRect error=%d\n", GetLastError());
	}

    if(!SetWindowPos(hwnd, HWND_TOPMOST, x, y, rect.right - x, rect.bottom - y, SWP_SHOWWINDOW)){
		printf("SetWindowPos error=%d\n", GetLastError());
	}
}
