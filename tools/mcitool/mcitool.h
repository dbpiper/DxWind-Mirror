extern char *mcierr(DWORD);
extern void mciParseForCommand(char *, HWND);
extern DWORD WINAPI DumpMCIMessages(LPVOID);
extern void StatusReport(void);
extern HWND GetConsoleHwnd(void);
extern void xprintf(const char *, ...);

extern HWND hNotifyWindow;
extern DWORD mciId;
extern DWORD dwTick0;
extern BOOL gVerbose;
extern BOOL gLogging;

typedef struct 
{
	DWORD status;
	int track;
	DWORD position;
} mciStatus_Type;

extern mciStatus_Type lastStatus;
