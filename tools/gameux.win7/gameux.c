#include <Windows.h>

#include <tchar.h>

#define ORIGINAL_DLL TEXT("gameux_orig.dll")

#define REDIRECT(name)                                     \
    do                                                     \
    {                                                      \
        g_orig_##name = GetProcAddress(g_orig_dll, #name); \
        if (g_orig_##name == NULL)                         \
            return FALSE;                                  \
    }                                                      \
    while (FALSE)

#define REDIRECTION(name, ...)                         \
    FARPROC g_orig_##name = NULL;                      \
    __declspec(naked) HRESULT WINAPI name(__VA_ARGS__) \
    {                                                  \
        __asm jmp g_orig_##name                        \
    }

HMODULE g_orig_dll = NULL;

#ifdef __cplusplus
extern "C"
{
#endif
    void CALLBACK GameUXShimW(HWND hwnd, HINSTANCE hinst, LPWSTR pszCmdLine, int nCmdShow)
    {
        UNREFERENCED_PARAMETER(hwnd);
        UNREFERENCED_PARAMETER(hinst);
        UNREFERENCED_PARAMETER(pszCmdLine);
        UNREFERENCED_PARAMETER(nCmdShow);

        ExitProcess(0);
    }

    #pragma warning(push)
    #pragma warning(disable: 4100 28251)
    REDIRECTION(DllCanUnloadNow,     void)
    REDIRECTION(DllGetClassObject,   REFCLSID rclsid, REFIID riid, LPVOID *ppv)
    REDIRECTION(DllRegisterServer,   void)
    REDIRECTION(DllUnregisterServer, void)
    #pragma warning(pop)
#ifdef __cplusplus
}
#endif

static BOOL Redirect(HINSTANCE hinstDLL)
{
    TCHAR  path[MAX_PATH];
    PTCHAR slash, dll;

    if (!GetModuleFileName(hinstDLL, path, MAX_PATH))
        return FALSE;

    slash = _tcsrchr(path, _T('\\'));
    dll   = (slash != NULL) ? slash + 1 : path;

    *dll = _T('\0');

    if (_tcscat_s(path, MAX_PATH, ORIGINAL_DLL) != 0)
        return FALSE;

    g_orig_dll = LoadLibraryEx(path, NULL, LOAD_WITH_ALTERED_SEARCH_PATH);

    if (g_orig_dll == NULL)
        return FALSE;

    REDIRECT(DllCanUnloadNow);
    REDIRECT(DllGetClassObject);
    REDIRECT(DllRegisterServer);
    REDIRECT(DllUnregisterServer);

    return TRUE;
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved)
{
    UNREFERENCED_PARAMETER(lpvReserved);

    switch (fdwReason)
    {
        case DLL_PROCESS_ATTACH:
            if (!DisableThreadLibraryCalls(hinstDLL))
                return FALSE;

            return Redirect(hinstDLL);
        case DLL_PROCESS_DETACH:
            if (g_orig_dll != NULL)
            {
                FreeLibrary(g_orig_dll);
                g_orig_dll = NULL;
            }
            break;
        default:
            break;
    }

    return TRUE;
}
