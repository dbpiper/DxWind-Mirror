#define _WIN32_WINNT 0x0600
#define _MODULE "dxwnd" 

#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <XInput.h>

#define XBOXDEBUG

#ifdef XBOXDEBUG
#define TRACETIME
#define log(f, ...) xboxlog(f, __VA_ARGS__)
void xboxlog(const char *format, ...)
{
	static FILE *ftrace = NULL; 
	static DWORD dwTick0;
	va_list al;
	if(!ftrace){
		// beware: don't call log soundlog befores RootPath initialization!
		ftrace = fopen(".\\xbox2kbd.log", "w");
		if(!ftrace) {
			MessageBox(0, "Can't write to log file!", "xbox2kbd", 0);
			return;
		}

		dwTick0 = GetTickCount();
	}

#ifdef TRACETIME
	DWORD tCount = GetTickCount() - dwTick0;
	fprintf(ftrace, "[%05.5d:%03.3d] ", tCount/1000, tCount%1000);
#endif // TRACETIME
	va_start(al, format);
	__try{
		vfprintf(ftrace, format, al);
	} 
	__except(EXCEPTION_EXECUTE_HANDLER)
	{
		fprintf(ftrace, "***\n");
	}
	fflush(ftrace);
}
#else
#define log(f, ...)
#endif

#define MAXINPUTS 30

class CXBOXController{
private:
	XINPUT_STATE _controllerState;
	int _controllerNum;
public:
	CXBOXController(int playerNumber);
	XINPUT_STATE GetState();
	bool IsConnected();
	void Vibrate(int leftVal = 0, int rightVal = 0);
};

CXBOXController::CXBOXController(int playerNumber)
{
	// Set the Controller Number
	_controllerNum = playerNumber - 1;
}

XINPUT_STATE CXBOXController::GetState()
{
	// Zeroise the state
	ZeroMemory(&_controllerState, sizeof(XINPUT_STATE));
	// Get the state
	XInputGetState(_controllerNum, &_controllerState);
	return _controllerState;
}

bool CXBOXController::IsConnected()
{
	// Zeroise the state
	ZeroMemory(&_controllerState, sizeof(XINPUT_STATE));
	// Get the state
	DWORD Result = XInputGetState(_controllerNum, &_controllerState);
	return (Result == ERROR_SUCCESS);
}

void CXBOXController::Vibrate(int leftVal, int rightVal)
{
	// Create a Vibraton State
	XINPUT_VIBRATION Vibration;
	// Zeroise the Vibration
	ZeroMemory(&Vibration, sizeof(XINPUT_VIBRATION));
	// Set the Vibration Values
	Vibration.wLeftMotorSpeed = leftVal;
	Vibration.wRightMotorSpeed = rightVal;
	// Vibrate the controller
	XInputSetState(_controllerNum, &Vibration);
}

typedef struct {
	char *code;
	WORD val;
} KEYMAP;

KEYMAP kmap[]={
	{"VK_LBUTTON", 0x01},
	{"VK_RBUTTON", 0x02},
	{"VK_CANCEL", 0x03},
	{"VK_MBUTTON", 0x04},
	{"VK_XBUTTON1", 0x05},
	{"VK_XBUTTON2", 0x06},
	{"VK_BACK", 0x08},
	{"VK_TAB", 0x09},
	{"VK_CLEAR", 0x0C},
	{"VK_RETURN", 0x0D},
	{"VK_ENTER", 0x0D}, // added as VK_RETURN alias
	{"VK_SHIFT", 0x10},
	{"VK_CONTROL", 0x11},
	{"VK_MENU", 0x12},
	{"VK_PAUSE", 0x13},
	{"VK_CAPITAL", 0x14},
	{"VK_ESCAPE", 0x1B},
	{"VK_SPACE", 0x20},
	{"VK_PRIOR", 0x21},
	{"VK_NEXT", 0x22},
	{"VK_END", 0x23},
	{"VK_HOME", 0x24},
	{"VK_LEFT", 0x25},
	{"VK_UP", 0x26},
	{"VK_RIGHT", 0x27},
	{"VK_DOWN", 0x28},
	{"VK_SELECT", 0x29},
	{"VK_PRINT", 0x2A},
	{"VK_EXECUTE", 0x2B},
	{"VK_SNAPSHOT", 0x2C},
	{"VK_INSERT", 0x2D},
	{"VK_DELETE", 0x2E},
	{"VK_HELP", 0x2F},
	{"0", 0x30},
	{"1", 0x31},
	{"2", 0x32},
	{"3", 0x33},
	{"4", 0x34},
	{"5", 0x35},
	{"6", 0x36},
	{"7", 0x37},
	{"8", 0x38},
	{"9", 0x39},
	{"A", 0x41},
	{"B", 0x42},
	{"C", 0x43},
	{"D", 0x44},
	{"E", 0x45},
	{"F", 0x46},
	{"G", 0x47},
	{"H", 0x48},
	{"I", 0x49},
	{"J", 0x4A},
	{"K", 0x4B},
	{"L", 0x4C},
	{"M", 0x4D},
	{"N", 0x4E},
	{"O", 0x4F},
	{"P", 0x50},
	{"Q", 0x51},
	{"R", 0x52},
	{"S", 0x53},
	{"T", 0x54},
	{"U", 0x55},
	{"V", 0x56},
	{"W", 0x57},
	{"X", 0x58},
	{"Y", 0x59},
	{"Z", 0x5A},
	{"VK_LWIN", 0x5B},
	{"VK_RWIN", 0x5C},
	{"VK_APPS", 0x5D},
	{"VK_NUMPAD0", 0x60},
	{"VK_NUMPAD1", 0x61},
	{"VK_NUMPAD2", 0x62},
	{"VK_NUMPAD3", 0x63},
	{"VK_NUMPAD4", 0x64},
	{"VK_NUMPAD5", 0x65},
	{"VK_NUMPAD6", 0x66},
	{"VK_NUMPAD7", 0x67},
	{"VK_NUMPAD8", 0x68},
	{"VK_NUMPAD9", 0x69},
	{"VK_MULTIPLY", 0x6A},
	{"VK_ADD", 0x6B},
	{"VK_SEPARATOR", 0x6C},
	{"VK_SUBTRACT", 0x6D},
	{"VK_DECIMAL", 0x6E},
	{"VK_DIVIDE", 0x6F},
	{"VK_F1", 0x70},
	{"VK_F2", 0x71},
	{"VK_F3", 0x72},
	{"VK_F4", 0x73},
	{"VK_F5", 0x74},
	{"VK_F6", 0x75},
	{"VK_F7", 0x76},
	{"VK_F8", 0x77},
	{"VK_F9", 0x78},
	{"VK_F10", 0x79},
	{"VK_F11", 0x7A},
	{"VK_F12", 0x70B},
	{"VK_NUMLOCK", 0x90},
	{"VK_SCROLL", 0x91},
	{"VK_LSHIFT", 0xA0},
	{"VK_RSHIFT", 0xA1},
	{"VK_LCONTROL", 0xA2},
	{"VK_RCONTROL", 0xA3},
	{"VK_LMENU", 0xA4},
	{"VK_RMENU", 0xA5},
	{0, 0}
};

typedef struct {
	WORD xboxKey;
	BOOL bPressed;
	WORD kbdKey;
} XBoxKeyStatus;

typedef struct {
	WORD xboxKey;
	char *label;
} XBoxKeyDefinition;

#define KEYDEFINITIONS 15 
#define MAXCONTROLLERS 4

XBoxKeyDefinition kd[] = {
	{XINPUT_GAMEPAD_DPAD_UP,		"DPAD_UP"		},
	{XINPUT_GAMEPAD_DPAD_DOWN,		"DPAD_DOWN"		},
	{XINPUT_GAMEPAD_DPAD_LEFT,		"DPAD_LEFT"		},
	{XINPUT_GAMEPAD_DPAD_RIGHT,		"DPAD_RIGHT"	},
	{XINPUT_GAMEPAD_START,			"START"			},
	{XINPUT_GAMEPAD_BACK,			"BACK"			},
	{XINPUT_GAMEPAD_LEFT_THUMB,		"LEFT_THUMB"	},
	{XINPUT_GAMEPAD_RIGHT_THUMB,	"RIGHT_THUMB"	},
	{XINPUT_GAMEPAD_LEFT_SHOULDER,	"LEFT_SHOULDER"	},
	{XINPUT_GAMEPAD_RIGHT_SHOULDER, "RIGHT_SHOULDER"},
	{XINPUT_GAMEPAD_A,				"A"				},
	{XINPUT_GAMEPAD_B,				"B"				},
	{XINPUT_GAMEPAD_X,				"X"				},
	{XINPUT_GAMEPAD_Y,				"Y"				},
	{0, 0}
};

XBoxKeyStatus k[] = {
	{XINPUT_GAMEPAD_DPAD_UP,		FALSE, 0},
	{XINPUT_GAMEPAD_DPAD_DOWN,		FALSE, 0},
	{XINPUT_GAMEPAD_DPAD_LEFT,		FALSE, 0},
	{XINPUT_GAMEPAD_DPAD_RIGHT,		FALSE, 0},
	{XINPUT_GAMEPAD_START,			FALSE, 0},
	{XINPUT_GAMEPAD_BACK,			FALSE, 0},
	{XINPUT_GAMEPAD_LEFT_THUMB,		FALSE, 0},
	{XINPUT_GAMEPAD_RIGHT_THUMB,	FALSE, 0},
	{XINPUT_GAMEPAD_LEFT_SHOULDER,	FALSE, 0},
	{XINPUT_GAMEPAD_RIGHT_SHOULDER, FALSE, 0},
	{XINPUT_GAMEPAD_A,				FALSE, 0},
	{XINPUT_GAMEPAD_B,				FALSE, 0},
	{XINPUT_GAMEPAD_X,				FALSE, 0},
	{XINPUT_GAMEPAD_Y,				FALSE, 0},
	{0, 0, 0}
};


static WORD str2key(char *label, char *str){
	DWORD key;
	if(strlen(str) == 0) return 0;
	for(UINT i=0; i<strlen(str); i++) str[i] = toupper(str[i]);
	if(!strncmp(str, "0X", 2)) {
		sscanf_s(str, "%x", &key); 
		log("str2key: %s(hex)=\"%s\" ret=%#x\n", label, str, key);
		return (WORD)key;
	}
	if((str[0]>='0') && (str[0]<='9')){
		sscanf_s(str, "%d", &key); 
		log("str2key: %s(dec)=\"%s\" ret=%#x\n", label, str, key);
		return (WORD)key;
	}
	for(UINT i=0; kmap[i].code; i++){
		if(!strcmp(kmap[i].code, str)) {
			log("str2key: %s(key)=\"%s\" ret=%#x\n", label, str, kmap[i].val);
			return kmap[i].val;
		}
	}
	log("str2key %s(key)=\"%s\" UNKNOWN: disabled\n", label, str);
	return(0);
}

DWORD WINAPI XBox2Keyboard(LPVOID lpData)
{
	CXBOXController *Players[MAXCONTROLLERS];
	int keyDelay = GetPrivateProfileIntA("settings", "keydelay", 5, ".\\keymap.ini");
	int numDevices = GetPrivateProfileIntA("settings", "devices", 4, ".\\keymap.ini");
	if(numDevices<1) numDevices+1;
	if(numDevices>MAXCONTROLLERS) numDevices=MAXCONTROLLERS;
	for(int i=0; i<numDevices; i++) Players[i] = new CXBOXController(i + 1);
	INPUT Inputs[MAXINPUTS];
	char *iniPath= ".\\keymap.ini";
	char strBuf[80];
	XBoxKeyDefinition *pKd;
	XBoxKeyStatus *pKs;
	INPUT *pI;
	UINT nInputs;
	BOOL someConnected;
	XBoxKeyStatus keys[MAXCONTROLLERS][KEYDEFINITIONS];
	for(int i=0; i<numDevices; i++){
		char appName[41];
		sprintf(appName, "keymap%d", i+1);
		for(int j=0; j<KEYDEFINITIONS; j++) {
			pKs = &(keys[i][j]);
			pKd = &kd[j];
			GetPrivateProfileStringA(appName, pKd->label, "", strBuf, 80, iniPath);
			pKs->kbdKey=str2key(pKd->label, strBuf);
			pKs->xboxKey = kd[j].xboxKey;
			pKs->bPressed = FALSE;
			if(pKs->kbdKey) log("controller=%d xkey=%s kkey=%s\n", i, pKd->label, strBuf);
		}
	}
	//for(int i=0; i<numDevices; i++){
	//	for(int j=0; j<KEYDEFINITIONS; j++){
	//		pKs = &(keys[i][j]);
	//		pKd = &kd[j];
	//		if(pKs->kbdKey) log("check=(%d,%d) %s->kkey=%d\n", i, j, pKd->label, pKs->kbdKey);
	//	}
	//}

	while(true){
		someConnected = FALSE;
		for(int i=0; i<numDevices; i++){
			CXBOXController *Player = Players[i];
			if(Player->IsConnected()){
				someConnected = TRUE;
				nInputs = 0;
				pI = Inputs;
				WORD kInput = Player->GetState().Gamepad.wButtons;
				for(int j = 0; j < KEYDEFINITIONS; j++) {
					pKs = &(keys[i][j]);
					if((kInput & pKs->xboxKey)){
						if(pKs->kbdKey == 0){
							continue;
						}
						if(!pKs->bPressed){
							//log("key[%s] pressed\n", pK->label);
							log("ctrl[%d] key[%#x->%#x] pressed\n", i, pKs->xboxKey, pKs->kbdKey);
							pI->ki.wVk = pKs->kbdKey;
							pI->ki.dwExtraInfo = 0;
							pI->ki.dwFlags = 0;
							pI->ki.wScan = 0;
							pI->ki.time = 0;
							pI->type = INPUT_KEYBOARD;
							nInputs ++;
							pI++;
							pKs->bPressed = TRUE;
						}
					}
					else {
						if(pKs->bPressed){
							//log("key[%s] released\n", pK->label);
							log("ctrl[%d] key[%#x] released\n", i, pKs->xboxKey);
							pI->ki.wVk = pKs->kbdKey;
							pI->ki.dwExtraInfo = 0;
							pI->ki.dwFlags = KEYEVENTF_KEYUP;
							pI->ki.wScan = 0;
							pI->ki.time = 0;
							pI->type = INPUT_KEYBOARD;
							nInputs ++;
							pI++;
							pKs->bPressed = FALSE;
						}
					}
				}
				if(nInputs) SendInput(nInputs, Inputs, sizeof(INPUT));
			}
		}
		if(someConnected) Sleep(keyDelay);
		else Sleep(1000);
	}

	for(int i=0; i<numDevices; i++) delete(Players[i]);
	return( 0 );
}

HANDLE thId = NULL;

BOOL APIENTRY DllMain( HANDLE hmodule, 
                       DWORD  dwreason, 
                       LPVOID preserved
					 )
{
	if(dwreason == DLL_PROCESS_DETACH){

	}

    if(dwreason != DLL_PROCESS_ATTACH) return TRUE;

	thId = CreateThread(NULL, 0, XBox2Keyboard, NULL, 0, NULL);

	return true;
}

char *xbox2kbdVersion(void)
{
	return "v1.01.01";
}

#ifdef XBOXMAIN
int main(int argc, char *argv[])
{
	CreateThread(NULL, 0, XBox2Keyboard, NULL, 0, NULL);
	getchar();
	exit(0);
}
#endif