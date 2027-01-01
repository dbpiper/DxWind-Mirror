#include "stdafx.h"
#include "stdio.h"
#include "ddraw.h"

//---------------------------------------------------
// A very simple EnumDisplayModes DDraw test program:
//
// Compiles with VC2008, (Use multi-byte char set).
//
//---------------------------------------------------

typedef HRESULT (WINAPI *DirectDrawCreate_Type)(GUID *, LPDIRECTDRAW *, IUnknown *);

HRESULT EnumDisplayModes(DWORD dwFlags, LPDDSURFACEDESC lpDDSurfaceDesc, LPVOID lpContext, LPDDENUMMODESCALLBACK lpCallBack);
HRESULT WINAPI EnumModesCallback(LPDDSURFACEDESC lpDDSurfaceDesc, LPVOID lpContext);
HRESULT ddrval;
HRESULT ddrenum;
DDCAPS DrawCaps;
LPDIRECTDRAW lpDD;
int DispModes = 0;

LRESULT WINAPI ddModes(LPDDSURFACEDESC SurfaceDesc, LPVOID)
{
	int i = 0;
	DispModes++; // Increment counter
	printf("mode %d: res=(%dx%d) bpp=%d\n",
		DispModes,
		SurfaceDesc->dwWidth,
		SurfaceDesc->dwHeight,
		SurfaceDesc->ddpfPixelFormat.dwRGBBitCount);
	return TRUE;
}

void main(int argc, char* argv[])
{
	DirectDrawCreate_Type pDirectDrawCreate = NULL;	
	printf("test DIrectDraw display modes\n");
	HMODULE hinst;
	hinst = LoadLibrary(L"ddraw.dll");
	if(!hinst) {
		printf("LoadLibrary error err=%d\n", GetLastError());
		return;
	}
	pDirectDrawCreate = (DirectDrawCreate_Type)GetProcAddress(hinst, "DirectDrawCreate");
	if(!pDirectDrawCreate) {
		printf("GetProcAddress error err=%d\n", GetLastError());
		return;
	}

	// Create DirectDraw object:
	ddrval = (*pDirectDrawCreate)( NULL, &lpDD, NULL );
	if( ddrval != DD_OK ){
		printf("DirectDraw initialization ERROR err=%#x\n", ddrval);
		exit(1);
	}

	// List display modes:
	printf("DDraw EnumDisplayModes listing:\n" );

	// Call EnumDisplayModes: 
	ddrenum = lpDD->EnumDisplayModes(0, NULL, NULL, ddModes);
	if (ddrenum == DD_OK) {
		printf("Total no. of display modes = %i\n", DispModes);
	}
	else{
		printf("Error in enumerating display modes err=#.");
	}
	system("pause");
}
