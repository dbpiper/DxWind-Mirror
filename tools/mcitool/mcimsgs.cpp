#include "stdafx.h"
#include "windows.h"
#include "mcitool.h"

char *sMCIReason(WPARAM w, char *r, int s)
{
	unsigned int l;
	strcpy_s(r, s, "MCI_NOTIFY_");
	if(w & MCI_NOTIFY_ABORTED) strcat_s(r, s, "ABORTED+");
	if(w & MCI_NOTIFY_FAILURE) strcat_s(r, s, "FAILURE+");
	if(w & MCI_NOTIFY_SUCCESSFUL) strcat_s(r, s, "SUCCESSFUL+");
	if(w & MCI_NOTIFY_SUPERSEDED) strcat_s(r, s, "SUPERSEDED+");
	l=strlen(r);
	if (l>strlen("DDSD_")) r[l-1]=0; // delete last '+' if any
	else r[0]=0;
	return(r);
}

LRESULT CALLBACK dw_Mcitool_Message_Handler(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam)
{
	char sFlags[128+1];
	//xprintf("hwnd=%#x msg=%#x wp=%#x lp=%#x\n", hwnd, msg, wparam, lparam);
	if(msg == MM_MCINOTIFY){
		xprintf("\nMM_MCINOTIFY mciid=%#x event=%s\n\n", lparam, sMCIReason(wparam, sFlags, 128));
	}
	return 1;
}

DWORD WINAPI DumpMCIMessages(LPVOID arg)
{
	HWND hParent = (HWND)arg;
	MSG msg;
	WNDCLASSEX WndClsEx;
	HINSTANCE hinst = NULL;
	static ATOM aClass;

	hinst=GetModuleHandle(NULL);
	WndClsEx.cbSize        = sizeof(WNDCLASSEX);
	WndClsEx.style         = 0;
	WndClsEx.lpfnWndProc   = dw_Mcitool_Message_Handler; //DefWindowProc;
	WndClsEx.cbClsExtra    = 0;
	WndClsEx.cbWndExtra    = 0;
	WndClsEx.hIcon         = LoadIcon(NULL, IDI_APPLICATION);
	WndClsEx.hCursor       = NULL;
	WndClsEx.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
	WndClsEx.lpszMenuName  = NULL;
	WndClsEx.lpszClassName = "dxwnd:mcitool";
	WndClsEx.hInstance     = hinst;
	WndClsEx.hIconSm       = LoadIcon(NULL, IDI_APPLICATION);

	// Register the application
	aClass = RegisterClassExA(&WndClsEx);
	//xprintf("aclass=%#x\n", aClass);
	
	hNotifyWindow = CreateWindowExA(0, "dxwnd:mcitool", "mcitool", 0, 0, 0, 0, 0, HWND_MESSAGE, NULL, NULL, NULL);
	if(!hNotifyWindow) xprintf("CreateWindow err=%d\n", GetLastError());
	xprintf("directing MM_MCINOTIFY to hwnd=%#x\n\n", hNotifyWindow);
	while(TRUE){
		GetMessage(&msg, 0, MM_MCINOTIFY, MM_MCINOTIFY);
		//xprintf("\nMM_MCINOTIFY mciid=%#x event=%s\n", msg.lParam, sMCIReason(msg.wParam, sFlags));
	}
	return 0;
}

HWND GetConsoleHwnd(void)
{
#define MY_BUFSIZE 1024 // Buffer size for console window titles.
	HWND hwndFound;         // This is what is returned to the caller.
	char pszNewWindowTitle[MY_BUFSIZE]; // Contains fabricated
									   // WindowTitle.
	char pszOldWindowTitle[MY_BUFSIZE]; // Contains original
									   // WindowTitle.
	// Fetch current window title.
	GetConsoleTitle(pszOldWindowTitle, MY_BUFSIZE);

	// Format a "unique" NewWindowTitle.
	wsprintf(pszNewWindowTitle,"%d/%d",
			   GetTickCount(),
			   GetCurrentProcessId());

	// Change current window title.
	SetConsoleTitle(pszNewWindowTitle);

	// Ensure window title has been updated.
	Sleep(40);

	// Look for NewWindowTitle.
	hwndFound=FindWindow(NULL, pszNewWindowTitle);

	// Restore original window title.
	SetConsoleTitle(pszOldWindowTitle);

	return(hwndFound);
}
