#include <windows.h>
#pragma pack(1)

HINSTANCE hLThis = 0;
HINSTANCE hL = 0;
FARPROC p[22] = {0};

void OutTrace(const char *format, ...);

BOOL WINAPI DllMain(HINSTANCE hInst,DWORD reason,LPVOID)
{
	if (reason == DLL_PROCESS_ATTACH){
		hL = LoadLibrary("audiere.bin");
		if (!hL) {
			MessageBox(0, "Cannot load original audiere.dll library", "audiere proxy", MB_ICONERROR);
			ExitProcess(0);
		}

		p[0] = GetProcAddress(hL,"_AdrCreateLoopPointSource@4");
		p[1] = GetProcAddress(hL,"_AdrCreateMemoryFile@8");
		p[2] = GetProcAddress(hL,"_AdrCreatePinkNoise@0");
		p[3] = GetProcAddress(hL,"_AdrCreateSampleBuffer@20");
		p[4] = GetProcAddress(hL,"_AdrCreateSampleBufferFromSource@4");
		p[5] = GetProcAddress(hL,"_AdrCreateSquareWave@8");
		p[6] = GetProcAddress(hL,"_AdrCreateTone@8");
		p[7] = GetProcAddress(hL,"_AdrCreateWhiteNoise@0");
		p[8] = GetProcAddress(hL,"_AdrEnumerateCDDevices@0");
		p[9] = GetProcAddress(hL,"_AdrGetSampleSize@4");
		p[10] = GetProcAddress(hL,"_AdrGetSupportedAudioDevices@0");
		p[11] = GetProcAddress(hL,"_AdrGetSupportedFileFormats@0");
		p[12] = GetProcAddress(hL,"_AdrGetVersion@0");
		p[13] = GetProcAddress(hL,"_AdrOpenCDDevice@4");
		p[14] = GetProcAddress(hL,"_AdrOpenDevice@8");
		p[15] = GetProcAddress(hL,"_AdrOpenFile@8");
		p[16] = GetProcAddress(hL,"_AdrOpenMIDIDevice@4");
		p[17] = GetProcAddress(hL,"_AdrOpenSampleSource@8");
		p[18] = GetProcAddress(hL,"_AdrOpenSampleSourceFromFile@8");
		p[19] = GetProcAddress(hL,"_AdrOpenSound@12");
		p[20] = GetProcAddress(hL,"_AdrOpenSoundEffect@12");
	}
	if (reason == DLL_PROCESS_DETACH){
		FreeLibrary(hL);
	}

	return 1;
}

extern "C"  __declspec(naked dllexport) void __stdcall AdrCreateLoopPointSource(DWORD) { __asm {jmp p[0*4] }}
extern "C"  __declspec(naked dllexport) void __stdcall AdrCreateMemoryFile(DWORD, DWORD) { __asm {jmp p[1*4] }}
extern "C"  __declspec(naked dllexport) void __stdcall AdrCreatePinkNoise(void) { __asm {jmp p[2*4] }}
extern "C"  __declspec(naked dllexport) void __stdcall AdrCreateSampleBuffer(DWORD, DWORD, DWORD, DWORD, DWORD) { __asm {jmp p[3*4] }}
extern "C"  __declspec(naked dllexport) void __stdcall AdrCreateSampleBufferFromSource(DWORD) { __asm {jmp p[4*4] }}
extern "C"  __declspec(naked dllexport) void __stdcall AdrCreateSquareWave(DWORD, DWORD) { __asm {jmp p[5*4] }}
extern "C"  __declspec(naked dllexport) void __stdcall AdrCreateTone(DWORD, DWORD) { __asm {jmp p[6*4] }}
extern "C"  __declspec(naked dllexport) void __stdcall AdrCreateWhiteNoise(void) { __asm {jmp p[7*4] }}
extern "C"  __declspec(naked dllexport) void __stdcall AdrEnumerateCDDevices(void) { __asm {jmp p[8*4] }}
extern "C"  __declspec(naked dllexport) void __stdcall AdrGetSampleSize(DWORD) { __asm {jmp p[9*4] }}
extern "C"  __declspec(naked dllexport) void __stdcall AdrGetSupportedAudioDevices(void) { __asm {jmp p[10*4] }}
extern "C"  __declspec(naked dllexport) void __stdcall AdrGetSupportedFileFormats(void) { __asm {jmp p[11*4] }}
extern "C"  __declspec(naked dllexport) void __stdcall AdrGetVersion(void) { __asm {jmp p[12*4] }}
extern "C"  __declspec(naked dllexport) void __stdcall AdrOpenCDDevice(DWORD) { __asm {jmp p[13*4] }}
extern "C"  __declspec(naked dllexport) void __stdcall AdrOpenDevice(DWORD, DWORD) { __asm {jmp p[14*4] }}
extern "C"  __declspec(naked dllexport) void __stdcall AdrOpenFile(DWORD, DWORD) { __asm {jmp p[15*4] }}
extern "C"  __declspec(naked dllexport) void __stdcall AdrOpenMIDIDevice(DWORD) { __asm {jmp p[16*4] }}
extern "C"  __declspec(naked dllexport) void __stdcall AdrOpenSampleSource2(DWORD, DWORD) { __asm {jmp p[17*4] }}
extern "C"  __declspec(naked dllexport) void __stdcall AdrOpenSampleSourceFromFile(DWORD, DWORD) { __asm {jmp p[18*4] }}
extern "C"  __declspec(naked dllexport) void __stdcall AdrOpenSound(DWORD, DWORD, DWORD) { __asm {jmp p[19*4] }}
extern "C"  __declspec(naked dllexport) void __stdcall AdrOpenSoundEffect(DWORD, DWORD, DWORD) { __asm {jmp p[20*4] }}

typedef void (__stdcall *AdrOpenSampleSource2_Type)(DWORD, DWORD);
AdrOpenSampleSource2_Type *pAdrOpenSampleSource;

extern "C" __declspec (dllexport) void __stdcall AdrOpenSampleSource(DWORD arg1)
{
	//pAdrOpenSampleSource = (AdrOpenSampleSource2_Type *)p[17];
	//return (*pAdrOpenSampleSource)(arg1, NULL);
	OutTrace("AdrOpenSampleSource(%#x)\n", arg1);
	return AdrOpenSampleSource2(arg1, NULL);
}
