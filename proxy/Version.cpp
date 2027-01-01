//------------------------------------------------------------------------------
// Tiny WinG32 Proxy DLL v1.0 [30.01.2017]
// Copyright 2010 Evgeny Vrublevsky <veg@tut.by>, 2017 GHO
//------------------------------------------------------------------------------
#define APP_NAME		"Tiny Version Proxy"
#define APP_VERSION		"1.0 [09.09.2020]"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <ctype.h>

void InitDxWnd(char *);
void DxWndEndHook(void);

struct Version_dll
{
	HMODULE dll;
	FARPROC	GetFileVersionInfoA;
	FARPROC	GetFileVersionInfoByHandle;
	FARPROC	GetFileVersionInfoExA;
	FARPROC	GetFileVersionInfoExW;
	FARPROC	GetFileVersionInfoSizeA;
	FARPROC	GetFileVersionInfoSizeExA;
	FARPROC	GetFileVersionInfoSizeExW;
	FARPROC	GetFileVersionInfoSizeW;
	FARPROC	GetFileVersionInfoW;
	FARPROC	VerFindFileA;
	FARPROC	VerFindFileW;
	FARPROC	VerInstallFileA;
	FARPROC	VerInstallFileW;
	FARPROC	VerLanguageNameA;
	FARPROC	VerLanguageNameW;
	FARPROC	VerQueryValueA;
	FARPROC	VerQueryValueW;
} Version;

__declspec(naked) void FakeGetFileVersionInfoA()				{ _asm { jmp [Version.GetFileVersionInfoA] } }
__declspec(naked) void FakeGetFileVersionInfoByHandle()			{ _asm { jmp [Version.GetFileVersionInfoByHandle] } }
__declspec(naked) void FakeGetFileVersionInfoExA()				{ _asm { jmp [Version.GetFileVersionInfoExA] } }
__declspec(naked) void FakeGetFileVersionInfoExW()				{ _asm { jmp [Version.GetFileVersionInfoExW] } }
__declspec(naked) void FakeGetFileVersionInfoSizeA()			{ _asm { jmp [Version.GetFileVersionInfoSizeA] } }
__declspec(naked) void FakeGetFileVersionInfoSizeExA()			{ _asm { jmp [Version.GetFileVersionInfoSizeExA] } }
__declspec(naked) void FakeGetFileVersionInfoSizeExW()			{ _asm { jmp [Version.GetFileVersionInfoSizeExW] } }
__declspec(naked) void FakeGetFileVersionInfoSizeW()			{ _asm { jmp [Version.GetFileVersionInfoSizeW] } }
__declspec(naked) void FakeGetFileVersionInfoW()				{ _asm { jmp [Version.GetFileVersionInfoW] } }
__declspec(naked) void FakeVerFindFileA()						{ _asm { jmp [Version.VerFindFileA] } }
__declspec(naked) void FakeVerFindFileW()						{ _asm { jmp [Version.VerFindFileW] } }
__declspec(naked) void FakeVerInstallFileA()					{ _asm { jmp [Version.VerInstallFileA] } }
__declspec(naked) void FakeVerInstallFileW()					{ _asm { jmp [Version.VerInstallFileW] } }
__declspec(naked) void FakeVerLanguageNameA()					{ _asm { jmp [Version.VerLanguageNameA] } }
__declspec(naked) void FakeVerLanguageNameW()					{ _asm { jmp [Version.VerLanguageNameW] } }
__declspec(naked) void FakeVerQueryValueA()						{ _asm { jmp [Version.VerQueryValueA] } }
__declspec(naked) void FakeVerQueryValueW()						{ _asm { jmp [Version.VerQueryValueW] } }

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
	char path[MAX_PATH];
	switch (ul_reason_for_call)
	{
		case DLL_PROCESS_ATTACH:
		{
			int fnamelen = strlen("\\version.dll");
			CopyMemory(path+GetSystemDirectory(path,MAX_PATH-10), "\\version.dll", fnamelen+1); // copy +1 byte for string terminator
			Version.dll = LoadLibrary(path);
			if (Version.dll == false)
			{
				char msg[512+1];
				sprintf_s(msg, 512, "Cannot load original Version.dll library\nerror=%d\npath=\"%s\"", GetLastError(), path);
				MessageBox(0, msg, "Version proxy", MB_ICONERROR);
				ExitProcess(0);
			}
			Version.GetFileVersionInfoByHandle	= GetProcAddress(Version.dll, "GetFileVersionInfoByHandle");
			Version.GetFileVersionInfoExA		= GetProcAddress(Version.dll, "GetFileVersionInfoExA");
			Version.GetFileVersionInfoExW		= GetProcAddress(Version.dll, "GetFileVersionInfoExW");
			Version.GetFileVersionInfoSizeA		= GetProcAddress(Version.dll, "GetFileVersionInfoSizeA");
			Version.GetFileVersionInfoSizeExA	= GetProcAddress(Version.dll, "GetFileVersionInfoSizeExA");
			Version.GetFileVersionInfoSizeExW	= GetProcAddress(Version.dll, "GetFileVersionInfoSizeExW");
			Version.GetFileVersionInfoSizeW		= GetProcAddress(Version.dll, "GetFileVersionInfoSizeW");
			Version.GetFileVersionInfoW			= GetProcAddress(Version.dll, "GetFileVersionInfoW");
			Version.VerFindFileA				= GetProcAddress(Version.dll, "VerFindFileA");
			Version.VerFindFileW				= GetProcAddress(Version.dll, "VerFindFileW");
			Version.VerLanguageNameA			= GetProcAddress(Version.dll, "VerLanguageNameA");
			Version.VerLanguageNameW			= GetProcAddress(Version.dll, "VerLanguageNameW");
			Version.VerQueryValueA				= GetProcAddress(Version.dll, "VerQueryValueA");
			Version.VerQueryValueW				= GetProcAddress(Version.dll, "VerQueryValueW");

			InitDxWnd("Version");
			break;
		}
		case DLL_PROCESS_DETACH:
		{
			DxWndEndHook();
			FreeLibrary(Version.dll);
		}
		break;
	}
	return TRUE;
}
