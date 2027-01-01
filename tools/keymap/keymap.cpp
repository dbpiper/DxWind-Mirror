#define  _CRT_SECURE_NO_WARNINGS
#define DIRECTINPUT_VERSION 0x700
#include "stdio.h"
#include "string.h"
#include "stdlib.h"
#include "ctype.h"
#include "dinput.h"

//extern HRESULT WINAPI DirectInputCreateA(HINSTANCE, DWORD, LPDIRECTINPUT *, LPUNKNOWN);
//extern HRESULT WINAPI DirectInput8Create(HINSTANCE hinst, DWORD dwVersion, REFIID riidltf, LPVOID *ppvOut, LPUNKNOWN punkOuter);

HRESULT WINAPI Callback(LPCDIDEVICEOBJECTINSTANCEA dev, LPVOID arg)
{
	HRESULT res;
	LPCDIDEVICEOBJECTINSTANCEA devA;
	LPCDIDEVICEOBJECTINSTANCEW devW;
	switch (dev->dwSize) {
		case sizeof(DIDEVICEOBJECTINSTANCEA): 
			devA = (LPCDIDEVICEOBJECTINSTANCEA)dev;
			printf("ASCII type=%x flags=%x ofs=%d dim=%d name=\"%s\"\n", 
				devA->dwType, devA->dwFlags, devA->dwOfs, devA->dwDimension, devA->tszName);
			break;
		case sizeof(DIDEVICEOBJECTINSTANCEW): 
			devW = (LPCDIDEVICEOBJECTINSTANCEW)dev;
			printf("WIDECHAR type=%x flags=%x ofs=%d dim=%d name=%ls\n", 
				devW->dwType, devW->dwFlags, devW->dwOfs, devW->dwDimension, devW->tszName);
			break;
		default: 
			printf("unknown struct size=%d\n", dev->dwSize);
			break;
	}

	//HRESULT res;
	//printf("Callback\n");
	//printf("CALLBACK size=%d(%s) flags=%x ofs=%d dimensions=%d name=\"%s\"\n", 
	//	devA->dwSize, devA->dwType, devA->dwFlags, devA->dwOfs, devA->dwDimension, devA->tszName);
	return 0;
}

int main(int argc, char *argv[])
{
	HRESULT res;
	LPDIRECTINPUT lpDI;
	LPDIRECTINPUTDEVICEA lpDId;

	int ret = GetKeyboardType(0);
	int sub = GetKeyboardType(1);
	int fk  = GetKeyboardType(2);
	const char *sType;
	switch(ret){
		case 0x1: sType = "IBM PC/XT or compatible (83-key) keyboard"; break;
		case 0x2: sType = "Olivetti \"ICO\" (102-key) keyboard"; break;
		case 0x3: sType = "IBM PC/AT (84-key) or similar keyboard"; break;
		case 0x4: sType = "Enhanced 101/102-key keyboard"; break;
		case 0x5: sType = "Nokia 1050 and similar keyboards"; break;
		case 0x6: sType = "Nokia 9140 and similar keyboards"; break;
		case 0x7: sType = "Japanese keyboard"; break;
		case 0x8: sType = "Korean keyboard"; break;
		case 0x51: sType = "Unknown type or HID keyboard"; break;
		default: sType = "???"; break;
	}
	printf("GetKeyboardType: ret=%#x(%s) subtype=%d fkeys=%d\n", ret, sType, sub, fk);
	for(int i=1; i<=102; i++){
		char caption[40+1];
		char extended[40+1];
		caption[40]=0;
		extended[40]=0;
		GetKeyNameTextA(i << 16, caption, 40);
		GetKeyNameTextA((i << 16) | (1 << 24), extended, 40);
		printf("scan %d: \"%s\" - \"%s\"\n", i, caption, extended);
	}

	printf("\n---\n\n");

	res = DirectInputCreateA(GetModuleHandle(NULL), 0x700, &lpDI, NULL);
	if(res) {
		printf("DirectInputCreateA ERROR: res=%x\n", res);
		return -1;
	}

	printf("lpDI=%x\n", lpDI);

	res = lpDI->CreateDevice(GUID_SysKeyboard, &lpDId, NULL);
	if(res) {
		printf("CreateDevice ERROR: res=%x\n", res);
		return -1;
	}

	printf("lpDId=%x\n", lpDId);

	res = lpDId->EnumObjects((LPDIENUMDEVICEOBJECTSCALLBACKA)Callback, NULL, NULL);
	if(res) {
		printf("EnumObjects ERROR: res=%x\n", res);
		return -1;
	}
}

//DirectInput8Create: dwVersion=800 REFIID=bf798030(IID_IDirectInput8A)