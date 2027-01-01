
#include <windows.h>
#include <winuser.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

#define VERSION "1.1"

static int enumerator = 0;
BOOL WINAPI fnEnum(HMONITOR hmon, HDC hdc, LPRECT lprcClip, LPARAM dwData)
{
	char sRect[81];
	enumerator++;
	if(lprcClip) sprintf(sRect, "(%d,%d)-(%d,%d)", lprcClip->left, lprcClip->top, lprcClip->right, lprcClip->bottom);
	else strcpy(sRect, "NULL");
	printf("EnumDisplayMonitors(%d): hmon=%#x hdc=%#x clip=%s\n", enumerator, hmon, hdc, sRect);
	return TRUE;
}

int main(int argc, char *argv[])
{
	printf("sysinfo v1.0.0 (c)gho 2020\n");
	printf("GetVersion: version = %#x\n", GetVersion());
	printf("GetUserDefaultLCID: lcid=%d\n", GetUserDefaultLCID());
	printf("GetStockObject: BLACK_PEN=%#x\n", GetStockObject(BLACK_PEN));
	printf("GetStockObject: WHITE_PEN=%#x\n", GetStockObject(WHITE_PEN));
	printf("GetStockObject: NULL_PEN=%#x\n", GetStockObject(NULL_PEN));
	printf("GetStockObject: BLACK_BRUSH=%#x\n", GetStockObject(BLACK_BRUSH));
	printf("GetStockObject: GRAY_BRUSH=%#x\n", GetStockObject(GRAY_BRUSH));
	printf("GetStockObject: NULL_BRUSH=%#x\n", GetStockObject(NULL_BRUSH));
	printf("GetStockObject: SYSTEM_FONT=%#x\n", GetStockObject(SYSTEM_FONT));
	printf("GetStockObject: BLACK_PEN=%#x\n", GetStockObject(BLACK_PEN));
	printf("GetStockObject: DEFAULT_PALETTE=%#x\n", GetStockObject(DEFAULT_PALETTE));

	int w, h;
	long ret;
	ret = GetDialogBaseUnits();
	h = ret >> 16;
	w = ret & 0xFFFF;
	printf("DialogBaseUnits: %d x %d\n", w, h);

	HDC screen = GetDC(NULL);
	SIZE size;
	long bpp;
	long planes;
	long caps;
	int hSize = GetDeviceCaps(screen, HORZSIZE);
	int vSize = GetDeviceCaps(screen, VERTSIZE);
	int hRes = GetDeviceCaps(screen, HORZRES);
	int vRes = GetDeviceCaps(screen, VERTRES);
	int hPixelsPerInch = GetDeviceCaps(screen, LOGPIXELSX);
	int vPixelsPerInch = GetDeviceCaps(screen, LOGPIXELSY);
	bpp = GetDeviceCaps(screen, BITSPIXEL);
	planes = GetDeviceCaps(screen, PLANES);
	caps = GetDeviceCaps(screen, RASTERCAPS);
	GetTextExtentPoint(screen, "0", 1, &size);
	ReleaseDC(NULL, screen);
	printf("GetDeviceCaps: size = %d x %d\n", hSize, vSize);
	printf("GetDeviceCaps: res. = %d x %d\n", hRes, vRes);
	printf("GetDeviceCaps: log. pixels = %d x %d\n", hPixelsPerInch, vPixelsPerInch);
	printf("GetDeviceCaps: bits pixel = %d\n", bpp);
	printf("GetDeviceCaps: planes = %d\n", planes);
	printf("GetDeviceCaps: rastercaps = %#x\n", planes);
	printf("GetTextExtentPoint: size = %d x %d\n", size.cx, size.cy);

	printf("GetSystemMetrics: BORDER = %d x %d\n", GetSystemMetrics(SM_CXBORDER), GetSystemMetrics(SM_CYBORDER));
	printf("GetSystemMetrics: ICON = %d x %d\n", GetSystemMetrics(SM_CXICON), GetSystemMetrics(SM_CYICON));
	printf("GetSystemMetrics: MINTRACK = %d x %d\n", GetSystemMetrics(SM_CXMINTRACK), GetSystemMetrics(SM_CYMINTRACK));
	printf("GetSystemMetrics: SCREEN = %d x %d\n", GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN));
	printf("GetSystemMetrics: VSCROLL = %d x %d\n", GetSystemMetrics(SM_CXVSCROLL), GetSystemMetrics(SM_CYVSCROLL));
	printf("GetSystemMetrics: HSCROLL = %d x %d\n", GetSystemMetrics(SM_CXHSCROLL), GetSystemMetrics(SM_CYHSCROLL));

	EnumDisplayMonitors(NULL, NULL, fnEnum, 0);
	return 0;
}