#include <windows.h>

int main(int argc, char *argv[])
{
	RECT rectWorkArea;
	RECT rectTaskBar;
	HWND pWnd;
	HWND pStart;
	BOOL bHide = FALSE;

	if(argc > 1) if(!strcmp(argv[1], "-h")) bHide = TRUE;

	pWnd = FindWindow("Shell_TrayWnd", "");
	// WinXP find
	pStart = FindWindowEx(pWnd, NULL, "Button", NULL);
	// if unsuccessful, do a Win7/8 find
	if(!pStart) pStart = FindWindowEx(GetDesktopWindow(), NULL, "Button", "Start");

	SystemParametersInfoA(SPI_GETWORKAREA,0, (LPVOID)&rectWorkArea, 0);
	GetWindowRect(pWnd, &rectTaskBar);
	if( bHide ){
		// Code to Hide the System Task Bar
		rectWorkArea.bottom += (rectTaskBar.bottom - rectTaskBar.top);
		SystemParametersInfoA(SPI_SETWORKAREA, 0, (LPVOID)&rectWorkArea, 0);
		ShowWindow(pWnd, SW_HIDE);
		ShowWindow(pStart, SW_HIDE);
	}
	else{
		// Code to Show the System Task Bar
		rectWorkArea.bottom -= (rectTaskBar.bottom - rectTaskBar.top);
		SystemParametersInfoA(SPI_SETWORKAREA, 0, (LPVOID)&rectWorkArea, 0);
		ShowWindow(pWnd, SW_SHOW);
		ShowWindow(pStart, SW_SHOW);
	}
}