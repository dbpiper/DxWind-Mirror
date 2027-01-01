
extern char *ExplainMCICommands(DWORD);
extern char *ExplainMCIFlags(DWORD, DWORD);

extern void OutTrace(const char *, ...);

typedef MCIERROR(WINAPI *mciSendCommand_Type)(MCIDEVICEID, UINT, DWORD_PTR, DWORD_PTR);
typedef MCIERROR(WINAPI *mciSendStringA_Type)(LPCTSTR, LPTSTR, UINT, HANDLE);
typedef MCIERROR(WINAPI *mciSendStringW_Type)(LPCWSTR, LPWSTR, UINT, HANDLE);
typedef MMRESULT (WINAPI *mixerGetControlDetailsA_Type)(HMIXEROBJ, LPMIXERCONTROLDETAILS, DWORD);
typedef MMRESULT (WINAPI *mixerSetControlDetails_Type)(HMIXEROBJ, LPMIXERCONTROLDETAILS, DWORD);
typedef MMRESULT (WINAPI *auxGetDevCapsA_Type)(UINT_PTR, LPAUXCAPS, UINT);
typedef MMRESULT (WINAPI *auxGetVolume_Type)(UINT, LPDWORD);
typedef MMRESULT (WINAPI *auxSetVolume_Type)(UINT, DWORD);
typedef UINT (WINAPI *auxGetNumDevs_Type)(void);

extern mciSendCommand_Type pmciSendCommandA;
extern mciSendCommand_Type pmciSendCommandW;
extern mciSendStringA_Type pmciSendStringA;
extern mciSendStringW_Type pmciSendStringW;
extern mixerGetControlDetailsA_Type pmixerGetControlDetailsA;
extern mixerSetControlDetails_Type pmixerSetControlDetails;
extern auxGetDevCapsA_Type pauxGetDevCapsA;
extern auxGetVolume_Type pauxGetVolume;
extern auxSetVolume_Type pauxSetVolume;
extern auxGetNumDevs_Type pauxGetNumDevs;

extern BOOL emulateCDMixer;
extern BOOL emulateCDAux;

char *mmErrorString(MMRESULT);
void InitializeMixer(void);
void InitializeAux(void);

#define OutTraceE OutTrace
#define OutTraceSND OutTrace
#define OutDebugSND OutTrace
#define OutTraceDW OutTrace
#define IsTraceSND TRUE
#define IsDebugSND FALSE

