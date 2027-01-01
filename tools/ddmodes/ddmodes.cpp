// ddmodes.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include "stdio.h"
#include "ddraw.h"

//---------------------------------------------------
// A very simple EnumDisplayModes DDraw test program:
//
// Compiles with VC2008, (Use multi-byte char set).
//
//---------------------------------------------------


typedef HRESULT (WINAPI *DirectDrawCreateType)(GUID *, LPDIRECTDRAW *, IUnknown *);
//typedef HRESULT (WINAPI *EnumDisplayModesType)(DWORD, LPDDSURFACEDESC, LPVOID, LPDDENUMMODESCALLBACK);
//typedef HRESULT (WINAPI *EnumModesCallbackType)(LPDDSURFACEDESC, LPVOID);

DirectDrawCreateType pDirectDrawCreate;
//EnumDisplayModesType pEnumDisplayModes;
//EnumModesCallbackType pEnumModesCallbackType;

//HRESULT EnumDisplayModes(DWORD dwFlags, LPDDSURFACEDESC lpDDSurfaceDesc, LPVOID lpContext, LPDDENUMMODESCALLBACK lpCallBack);
HRESULT WINAPI EnumModesCallback(LPDDSURFACEDESC lpDDSurfaceDesc, LPVOID lpContext);
HRESULT ddres;
DDCAPS DrawCaps;
LPDIRECTDRAW lpDD;

int DDready = 1;
int DispModes = 0;
static int MODE_LIMIT = 100; // How many modes to list

LRESULT WINAPI ddModes(LPDDSURFACEDESC SurfaceDesc, LPVOID)
{
	DispModes++; // Increment counter
	printf("%i: res=(%d x %d) bpp=%d\n", 
		DispModes,
		SurfaceDesc->dwWidth, SurfaceDesc->dwHeight,
		SurfaceDesc->ddpfPixelFormat.dwRGBBitCount);

	return DDENUMRET_OK; // Continue 
}


int _tmain(int argc, _TCHAR* argv[])
{
	HMODULE hddraw = LoadLibrary(L"ddraw.dll");
	if(hddraw == NULL) {
		printf("DirectDraw library not found! err=%d\n", GetLastError());
		return 0;
	}

	pDirectDrawCreate = (DirectDrawCreateType)GetProcAddress(hddraw, "DirectDrawCreate");

	// Create DirectDraw object:
	ddres = (*pDirectDrawCreate)( NULL, &lpDD, NULL );
	if( ddres != DD_OK ){
		printf("DirectDraw initialization ERROR! err=%#x\n", ddres);
		return 0;
	}

	// List display modes:
	printf("DDraw EnumDisplayModes listing:\n");

	// Call EnumDisplayModes: 
	ddres = lpDD->EnumDisplayModes(0, NULL, NULL, ddModes);
	if (ddres == DD_OK) printf("Total no. of display modes = %i\n", DispModes);
	else printf("Error in enumerating display modes - err=%#x\n", ddres);
}
