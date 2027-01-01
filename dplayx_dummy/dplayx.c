#define __USE_MINGW_ANSI_STDIO 0
#include <windows.h>

static HRESULT WINAPI queryinterface(LPVOID iface, REFIID riid, void **ppv)
{
	return E_NOINTERFACE;
}

static HRESULT WINAPI addref(LPVOID iface)
{
	return E_FAIL;
}

static HRESULT WINAPI release(LPVOID iface)
{
	HeapFree(GetProcessHeap(), 0, iface);
	return S_OK;
}

static const LPVOID fi[] =
{
	queryinterface,
	addref,
	release
};

__declspec(dllexport) HRESULT WINAPI DirectPlayCreate(LPVOID a, LPVOID b, LPVOID c)
{
	return E_FAIL;
}

__declspec(dllexport) HRESULT WINAPI DirectPlayEnumerateA(LPVOID a, LPVOID b)
{
	return E_FAIL;
}

__declspec(dllexport) HRESULT WINAPI DirectPlayEnumerateW(LPVOID a, LPVOID b)
{
	return E_FAIL;
}

__declspec(dllexport) HRESULT WINAPI DirectPlayLobbyCreateA(LPVOID a, LPVOID *iface, LPVOID c, LPVOID d, DWORD e)
{
	// might leak the pointer
	*iface = HeapAlloc(GetProcessHeap(), 0, 4);
	*(DWORD *)*iface = (DWORD)&fi;
	return E_FAIL;
}

__declspec(dllexport) HRESULT WINAPI DirectPlayLobbyCreateW(LPVOID a, LPVOID *iface, LPVOID c, LPVOID d, DWORD e)
{
	return DirectPlayLobbyCreateA(a, iface, c, d, e);
}

/*__declspec(dllexport) HRESULT WINAPI DirectPlayEnumerate(LPVOID a, LPVOID b)
{
	return E_FAIL;
}*/

BOOL WINAPI DllMainCRTStartup(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpReserved)
{
	if(fdwReason == DLL_PROCESS_ATTACH)
		DisableThreadLibraryCalls(hinstDLL);
	return TRUE;
}
