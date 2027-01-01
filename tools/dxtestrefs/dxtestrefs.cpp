#define INITGUID
#include <windows.h>
#include <ddraw.h>
#include <stdio.h>

typedef HRESULT (WINAPI *DirectDrawCreate_Type)(GUID *, LPDIRECTDRAW *, IUnknown *);

char *ExplainDDError(DWORD c)
{
	static char *eb;
	switch(c)
	{
		case DD_OK: 							eb=(char *)"DD_OK"; break;
		case DDERR_ALREADYINITIALIZED:			eb=(char *)"DDERR_ALREADYINITIALIZED"; break;
		case DDERR_BLTFASTCANTCLIP:				eb=(char *)"DDERR_BLTFASTCANTCLIP"; break;
		case DDERR_CANNOTATTACHSURFACE: 		eb=(char *)"DDERR_CANNOTATTACHSURFACE"; break;
		case DDERR_CANNOTDETACHSURFACE: 		eb=(char *)"DDERR_CANNOTDETACHSURFACE"; break;
		case DDERR_CANTCREATEDC: 				eb=(char *)"DDERR_CANTCREATEDC"; break;
		case DDERR_CANTDUPLICATE: 				eb=(char *)"DDERR_CANTDUPLICATE"; break;
		case DDERR_CANTLOCKSURFACE: 			eb=(char *)"DDERR_CANTLOCKSURFACE"; break;
		case DDERR_CANTPAGELOCK: 				eb=(char *)"DDERR_CANTPAGELOCK"; break;
		case DDERR_CANTPAGEUNLOCK: 				eb=(char *)"DDERR_CANTPAGEUNLOCK"; break;
		case DDERR_CLIPPERISUSINGHWND: 			eb=(char *)"DDERR_CLIPPERISUSINGHWND"; break;
		case DDERR_COLORKEYNOTSET: 				eb=(char *)"DDERR_COLORKEYNOTSET"; break;
		case DDERR_CURRENTLYNOTAVAIL: 			eb=(char *)"DDERR_CURRENTLYNOTAVAIL"; break;
		case DDERR_DCALREADYCREATED: 			eb=(char *)"DDERR_DCALREADYCREATED"; break;
		case DDERR_DEVICEDOESNTOWNSURFACE: 		eb=(char *)"DDERR_DEVICEDOESNTOWNSURFACE"; break;
		case DDERR_DIRECTDRAWALREADYCREATED: 	eb=(char *)"DDERR_DIRECTDRAWALREADYCREATED"; break;
		case DDERR_EXCEPTION: 					eb=(char *)"DDERR_EXCEPTION"; break;
		case DDERR_EXCLUSIVEMODEALREADYSET: 	eb=(char *)"DDERR_EXCLUSIVEMODEALREADYSET"; break;
		case DDERR_EXPIRED: 					eb=(char *)"DDERR_EXPIRED"; break;
		case DDERR_GENERIC: 					eb=(char *)"DDERR_GENERIC"; break;
		case DDERR_HEIGHTALIGN: 				eb=(char *)"DDERR_HEIGHTALIGN"; break; 	
		case DDERR_HWNDALREADYSET: 	 			eb=(char *)"DDERR_HWNDALREADYSET"; break;
		case DDERR_HWNDSUBCLASSED: 	 			eb=(char *)"DDERR_HWNDSUBCLASSED"; break;
		case DDERR_IMPLICITLYCREATED: 			eb=(char *)"DDERR_IMPLICITLYCREATED"; break;
		case DDERR_INCOMPATIBLEPRIMARY: 	 	eb=(char *)"DDERR_INCOMPATIBLEPRIMARY"; break;
		case DDERR_INVALIDCAPS: 		 		eb=(char *)"DDERR_INVALIDCAPS"; break;
		case DDERR_INVALIDCLIPLIST:	 			eb=(char *)"DDERR_INVALIDCLIPLIST"; break;
		case DDERR_INVALIDDIRECTDRAWGUID:	 	eb=(char *)"DDERR_INVALIDDIRECTDRAWGUID"; break;
		case DDERR_INVALIDMODE: 	 			eb=(char *)"DDERR_INVALIDMODE"; break;
		case DDERR_INVALIDOBJECT: 	 			eb=(char *)"DDERR_INVALIDOBJECT"; break;
		case DDERR_INVALIDPARAMS: 	 			eb=(char *)"DDERR_INVALIDPARAMS"; break;
		case DDERR_INVALIDPIXELFORMAT:	 		eb=(char *)"DDERR_INVALIDPIXELFORMAT"; break;
		case DDERR_INVALIDPOSITION: 		 	eb=(char *)"DDERR_INVALIDPOSITION"; break;
		case DDERR_INVALIDRECT: 		 		eb=(char *)"DDERR_INVALIDRECT"; break;
		case DDERR_INVALIDSTREAM:	 			eb=(char *)"DDERR_INVALIDSTREAM"; break;
		case DDERR_INVALIDSURFACETYPE:	 		eb=(char *)"DDERR_INVALIDSURFACETYPE"; break;
		case DDERR_LOCKEDSURFACES: 		 		eb=(char *)"DDERR_LOCKEDSURFACES"; break;
		case DDERR_MOREDATA: 		 			eb=(char *)"DDERR_MOREDATA"; break;
		case DDERR_NO3D: 		 				eb=(char *)"DDERR_NO3D"; break;
		case DDERR_NOALPHAHW:	 				eb=(char *)"DDERR_NOALPHAHW"; break;
		case DDERR_NOBLTHW: 	 				eb=(char *)"DDERR_NOBLTHW"; break;
		case DDERR_NOCLIPLIST: 	 				eb=(char *)"DDERR_NOCLIPLIST"; break;
		case DDERR_NOCLIPPERATTACHED: 	 		eb=(char *)"DDERR_NOCLIPPERATTACHED"; break;
		case DDERR_NOCOLORCONVHW: 		 		eb=(char *)"DDERR_NOCOLORCONVHW"; break;
		case DDERR_NOCOLORKEY: 		 			eb=(char *)"DDERR_NOCOLORKEY"; break;
		case DDERR_NOCOLORKEYHW: 	 			eb=(char *)"DDERR_NOCOLORKEYHW"; break;
		case DDERR_NOCOOPERATIVELEVELSET: 	 	eb=(char *)"DDERR_NOCOOPERATIVELEVELSET"; break;
		case DDERR_NODC: 		 				eb=(char *)"DDERR_NODC"; break;
		case DDERR_NODDROPSHW:	 				eb=(char *)"DDERR_NODDROPSHW"; break;
		case DDERR_NODIRECTDRAWHW:	 			eb=(char *)"DDERR_NODIRECTDRAWHW"; break;
		case DDERR_NODIRECTDRAWSUPPORT: 	 	eb=(char *)"DDERR_NODIRECTDRAWSUPPORT"; break;
		case DDERR_NOEMULATION: 		 		eb=(char *)"DDERR_NOEMULATION"; break;
		case DDERR_NOEXCLUSIVEMODE: 	 		eb=(char *)"DDERR_NOEXCLUSIVEMODE"; break;
		case DDERR_NOFLIPHW: 		 			eb=(char *)"DDERR_NOFLIPHW"; break;
		case DDERR_NOFOCUSWINDOW: 		 		eb=(char *)"DDERR_NOFOCUSWINDOW"; break;
		case DDERR_NOGDI: 		 				eb=(char *)"DDERR_NOGDI"; break;
		case DDERR_NOHWND: 		 				eb=(char *)"DDERR_NOHWND"; break;
		case DDERR_NOMIPMAPHW: 	 				eb=(char *)"DDERR_NOMIPMAPHW"; break;
		case DDERR_NOMIRRORHW: 	 				eb=(char *)"DDERR_NOMIRRORHW"; break;
		case DDERR_NONONLOCALVIDMEM: 	 		eb=(char *)"DDERR_NONONLOCALVIDMEM"; break;
		case DDERR_NOOPTIMIZEHW: 		 		eb=(char *)"DDERR_NOOPTIMIZEHW"; break;
		case DDERR_NOOVERLAYDEST: 		 		eb=(char *)"DDERR_NOOVERLAYDEST"; break;
		case DDERR_NOOVERLAYHW: 		 		eb=(char *)"DDERR_NOOVERLAYHW"; break;
		case DDERR_NOPALETTEATTACHED:	 		eb=(char *)"DDERR_NOPALETTEATTACHED"; break;
		case DDERR_NOPALETTEHW: 		 		eb=(char *)"DDERR_NOPALETTEHW"; break;
		case DDERR_NORASTEROPHW: 	 			eb=(char *)"DDERR_NORASTEROPHW"; break;
		case DDERR_NOROTATIONHW: 	 			eb=(char *)"DDERR_NOROTATIONHW"; break;
		case DDERR_NOSTRETCHHW: 		 		eb=(char *)"DDERR_NOSTRETCHHW"; break;
		case DDERR_NOT4BITCOLOR: 	 			eb=(char *)"DDERR_NOT4BITCOLOR"; break;
		case DDERR_NOT4BITCOLORINDEX: 	 		eb=(char *)"DDERR_NOT4BITCOLORINDEX"; break;
		case DDERR_NOT8BITCOLOR: 		 		eb=(char *)"DDERR_NOT8BITCOLOR"; break;
		case DDERR_NOTAOVERLAYSURFACE: 	 		eb=(char *)"DDERR_NOTAOVERLAYSURFACE"; break;
		case DDERR_NOTEXTUREHW: 	 			eb=(char *)"DDERR_NOTEXTUREHW"; break;
		case DDERR_NOTFLIPPABLE: 	 			eb=(char *)"DDERR_NOTFLIPPABLE"; break;
		case DDERR_NOTFOUND: 	 				eb=(char *)"DDERR_NOTFOUND"; break;
		case DDERR_NOTINITIALIZED:	 			eb=(char *)"DDERR_NOTINITIALIZED"; break;
		case DDERR_NOTLOADED: 		 			eb=(char *)"DDERR_NOTLOADED"; break;
		case DDERR_NOTLOCKED: 		 			eb=(char *)"DDERR_NOTLOCKED"; break;
		case DDERR_NOTPAGELOCKED: 		 		eb=(char *)"DDERR_NOTPAGELOCKED"; break;
		case DDERR_NOTPALETTIZED: 		 		eb=(char *)"DDERR_NOTPALETTIZED"; break;
		case DDERR_NOVSYNCHW: 		 			eb=(char *)"DDERR_NOVSYNCHW"; break;
		case DDERR_NOZBUFFERHW: 		 		eb=(char *)"DDERR_NOZBUFFERHW"; break;
		case DDERR_NOZOVERLAYHW: 	 			eb=(char *)"DDERR_NOZOVERLAYHW"; break;
		case DDERR_OUTOFCAPS: 		 			eb=(char *)"DDERR_OUTOFCAPS"; break;
		case DDERR_OUTOFMEMORY: 		 		eb=(char *)"DDERR_OUTOFMEMORY"; break;
		case DDERR_OUTOFVIDEOMEMORY: 	 		eb=(char *)"DDERR_OUTOFVIDEOMEMORY"; break;
		case DDERR_OVERLAPPINGRECTS: 	 		eb=(char *)"DDERR_OVERLAPPINGRECTS"; break;
		case DDERR_OVERLAYCANTCLIP: 		 	eb=(char *)"DDERR_OVERLAYCANTCLIP"; break;
		case DDERR_OVERLAYCOLORKEYONLYONEACTIVE:eb=(char *)"DDERR_OVERLAYCOLORKEYONLYONEACTIVE"; break;
		case DDERR_OVERLAYNOTVISIBLE: 		 	eb=(char *)"DDERR_OVERLAYNOTVISIBLE"; break;
		case DDERR_PALETTEBUSY: 		 		eb=(char *)"DDERR_PALETTEBUSY"; break;
		case DDERR_PRIMARYSURFACEALREADYEXISTS: eb=(char *)"DDERR_PRIMARYSURFACEALREADYEXISTS"; break;
		case DDERR_REGIONTOOSMALL: 	 			eb=(char *)"DDERR_REGIONTOOSMALL"; break;
		case DDERR_SURFACEALREADYATTACHED: 	 	eb=(char *)"DDERR_SURFACEALREADYATTACHED"; break;
		case DDERR_SURFACEALREADYDEPENDENT: 	eb=(char *)"DDERR_SURFACEALREADYDEPENDENT"; break;
		case DDERR_SURFACEBUSY: 		 		eb=(char *)"DDERR_SURFACEBUSY"; break;
		case DDERR_SURFACEISOBSCURED: 	 		eb=(char *)"DDERR_SURFACEISOBSCURED"; break;
		case DDERR_SURFACELOST: 		 		eb=(char *)"DDERR_SURFACELOST"; break;
		case DDERR_SURFACENOTATTACHED: 		 	eb=(char *)"DDERR_SURFACENOTATTACHED"; break;
		case DDERR_TOOBIGHEIGHT: 		 		eb=(char *)"DDERR_TOOBIGHEIGHT"; break;
		case DDERR_TOOBIGSIZE: 		 			eb=(char *)"DDERR_TOOBIGSIZE"; break;
		case DDERR_TOOBIGWIDTH: 		 		eb=(char *)"DDERR_TOOBIGWIDTH"; break;
		case DDERR_UNSUPPORTED: 		 		eb=(char *)"DDERR_UNSUPPORTED"; break;
		case DDERR_UNSUPPORTEDFORMAT: 	 		eb=(char *)"DDERR_UNSUPPORTEDFORMAT"; break;
		case DDERR_UNSUPPORTEDMASK: 		 	eb=(char *)"DDERR_UNSUPPORTEDMASK"; break;
		case DDERR_UNSUPPORTEDMODE: 		 	eb=(char *)"DDERR_UNSUPPORTEDMODE"; break;
		case DDERR_VERTICALBLANKINPROGRESS: 	eb=(char *)"DDERR_VERTICALBLANKINPROGRESS"; break;
		case DDERR_VIDEONOTACTIVE: 		 		eb=(char *)"DDERR_VIDEONOTACTIVE"; break;
		case DDERR_WASSTILLDRAWING: 		 	eb=(char *)"DDERR_WASSTILLDRAWING"; break;
		case DDERR_WRONGMODE: 		 			eb=(char *)"DDERR_WRONGMODE"; break;
		case DDERR_XALIGN: 		 				eb=(char *)"DDERR_XALIGN"; break;
		case DDERR_NOTONMIPMAPSUBLEVEL:			eb=(char *)"DDERR_NOTONMIPMAPSUBLEVEL"; break;
		default:								eb=(char *)"unknown"; break;
	}
	return eb;
}

void printrefs(LPDIRECTDRAWSURFACE lpdds, char *caption)
{
	ULONG refs = -1;
	__try {
		lpdds->AddRef();
		refs = lpdds->Release();
	}
	__except(EXCEPTION_EXECUTE_HANDLER) {
		printf("%s: EXCEPTION\n", caption);
		return;
	}
	printf("%s: ref=%d\n", caption, refs);
}

static void dderr(char * api, HRESULT res)
{
	char Msg[200];
	sprintf_s(Msg, 200, "%s error %x(%s)", api, res, ExplainDDError(res));
	MessageBox(0, Msg, "dxtest", 0);
}

static void syserr(char * api)
{
	char Msg[200];
	sprintf_s(Msg, 200, "%s error %d", api, GetLastError());
	MessageBox(0, Msg, "dxtest", 0);
}

void DxTester(HWND hWnd, int dxversion)
{
	HRESULT res;
	HINSTANCE hinst;
	LPDIRECTDRAW lpDD;
	DDSURFACEDESC ddsd;
	DDSURFACEDESC2 ddsd2;
	LPDIRECTDRAWSURFACE lpDDPrim;
	LPDIRECTDRAWSURFACE lpDDOff;
	LPDIRECTDRAWCLIPPER lpDDC;
	DirectDrawCreate_Type pDirectDrawCreate = NULL;	
	printf("test IDIrectDraw%d\n", dxversion);
	hinst = LoadLibrary("ddraw.dll");
	if(!hinst) {
		syserr("LoadLibrary");
		return;
	}
	pDirectDrawCreate = (DirectDrawCreate_Type)GetProcAddress(hinst, "DirectDrawCreate");
	if(!pDirectDrawCreate) {
		syserr("GetProcAddress");
		return;
	}

	res=(*pDirectDrawCreate)(0, &lpDD, NULL);
	if(res) {
		dderr("DirectDrawCreate", res);
		return;
	}
	switch(dxversion){
		case 1:
			lpDD->QueryInterface(IID_IDirectDraw, (LPVOID *)&lpDD);
			break;
		case 2:
			lpDD->QueryInterface(IID_IDirectDraw2, (LPVOID *)&lpDD);
			break;
		//case 3:
		//	lpDD->QueryInterface(IID_IDirectDraw3, (LPVOID *)&lpDD);
		//	break;
		case 4:
			lpDD->QueryInterface(IID_IDirectDraw4, (LPVOID *)&lpDD);
			break;
		case 7:
			lpDD->QueryInterface(IID_IDirectDraw7, (LPVOID *)&lpDD);
			break;
	}
	res=lpDD->SetCooperativeLevel(hWnd, DDSCL_NORMAL);
	if(res) {
		dderr("SetCooperativeLevel", res);
		return;
	}
	if(dxversion < 4){
		memset(&ddsd, 0, sizeof(ddsd));
		ddsd.dwSize = sizeof(ddsd);
		ddsd.dwFlags = DDSD_CAPS;
		ddsd.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
		res=lpDD->CreateSurface(&ddsd, &lpDDPrim, 0);
	}
	else{
		memset(&ddsd2, 0, sizeof(ddsd2));
		ddsd2.dwSize = sizeof(ddsd2);
		ddsd2.dwFlags = DDSD_CAPS;
		ddsd2.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
		res=lpDD->CreateSurface((LPDDSURFACEDESC)&ddsd2, &lpDDPrim, 0);
	}
	if(res) {
		dderr("CreateSurface[PRIM]", res);
		return;
	}
	printrefs(lpDDPrim, "> Primary");

	res=lpDD->CreateClipper(0, &lpDDC, NULL);
	if(res) {
		dderr("CreateClipper", res);
		return;
	}
	res=lpDDC->SetHWnd(0, hWnd);
	if(res) {
		dderr("SetHWnd", res);
		return;
	}
	res=lpDDPrim->SetClipper(lpDDC);
	if(res) {
		dderr("SetClipper", res);
		return;
	}
	if(dxversion < 4){
		memset(&ddsd, 0, sizeof(ddsd));
		ddsd.dwSize = sizeof(ddsd);
		ddsd.dwFlags = DDSD_CAPS|DDSD_HEIGHT|DDSD_WIDTH;
		ddsd.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN|DDSCAPS_SYSTEMMEMORY;
		ddsd.dwHeight = 20;
		ddsd.dwWidth = 20;
		res=lpDD->CreateSurface(&ddsd, &lpDDOff, 0);
	}
	else{
		memset(&ddsd2, 0, sizeof(ddsd2));
		ddsd2.dwSize = sizeof(ddsd2);
		ddsd2.dwFlags = DDSD_CAPS|DDSD_HEIGHT|DDSD_WIDTH;
		ddsd2.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN|DDSCAPS_SYSTEMMEMORY;
		ddsd2.dwHeight = 20;
		ddsd2.dwWidth = 20;
		res=lpDD->CreateSurface((LPDDSURFACEDESC)&ddsd2, &lpDDOff, 0);
	}
	if(res) {
		dderr("CreateSurface[MEMORY]", res);
		return;
	}
	printrefs(lpDDOff, "> Offscreen");

	while(lpDD->Release());
	printrefs(lpDDPrim, "< Primary");
	printrefs(lpDDOff, "< Offscreen");
	__try{while(lpDDOff->Release());} __except(EXCEPTION_EXECUTE_HANDLER){};
	__try{while(lpDDPrim->Release());} __except(EXCEPTION_EXECUTE_HANDLER){};

}

void DsTester(HWND hWnd, int dxversion)
{
	HRESULT res;
	HINSTANCE hinst;
	LPDIRECTDRAW lpDD;
	LPDIRECTDRAWSURFACE lpDDPrim;
	LPDIRECTDRAWSURFACE lpDDBack;
	LPDIRECTDRAWCLIPPER lpDDC;
	DirectDrawCreate_Type pDirectDrawCreate = NULL;	
	printf("test IDIrectDrawSurface%d\n", dxversion);
	hinst = LoadLibrary("ddraw.dll");
	if(!hinst) {
		syserr("LoadLibrary");
		return;
	}
	pDirectDrawCreate = (DirectDrawCreate_Type)GetProcAddress(hinst, "DirectDrawCreate");
	if(!pDirectDrawCreate) {
		syserr("GetProcAddress");
		return;
	}

	res=(*pDirectDrawCreate)(0, &lpDD, NULL);
	if(res) {
		dderr("DirectDrawCreate", res);
		return;
	}
	switch(dxversion){
		case 1:
			lpDD->QueryInterface(IID_IDirectDraw, (LPVOID *)&lpDD);
			break;
		case 2:
			lpDD->QueryInterface(IID_IDirectDraw2, (LPVOID *)&lpDD);
			break;
		//case 3:
		//	lpDD->QueryInterface(IID_IDirectDraw3, (LPVOID *)&lpDD);
		//	break;
		case 4:
			lpDD->QueryInterface(IID_IDirectDraw4, (LPVOID *)&lpDD);
			break;
		case 7:
			lpDD->QueryInterface(IID_IDirectDraw7, (LPVOID *)&lpDD);
			break;
	}
	res=lpDD->SetCooperativeLevel(hWnd, DDSCL_FULLSCREEN | DDSCL_EXCLUSIVE);
	if(res && (res != DDERR_EXCLUSIVEMODEALREADYSET)) {
		dderr("SetCooperativeLevel", res);
		return;
	}
	if(dxversion < 4){
		DDSURFACEDESC ddsd;
		memset(&ddsd, 0, sizeof(ddsd));
		ddsd.dwSize = sizeof(ddsd);
		ddsd.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;
		ddsd.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE | DDSCAPS_FLIP | DDSCAPS_COMPLEX;
		ddsd.dwBackBufferCount = 1;
		res=lpDD->CreateSurface(&ddsd, &lpDDPrim, 0);
	}
	else{
		DDSURFACEDESC2 ddsd2;
		memset(&ddsd2, 0, sizeof(ddsd2));
		ddsd2.dwSize = sizeof(ddsd2);
		ddsd2.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;
		ddsd2.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE | DDSCAPS_FLIP | DDSCAPS_COMPLEX;
		ddsd2.dwBackBufferCount = 1;
		res=lpDD->CreateSurface((LPDDSURFACEDESC)&ddsd2, &lpDDPrim, 0);
	}
	if(res) {
		dderr("CreateSurface[PRIM]", res);
		return;
	}
	printrefs(lpDDPrim, "> Primary");

	res=lpDD->CreateClipper(0, &lpDDC, NULL);
	if(res) {
		dderr("CreateClipper", res);
		return;
	}
	res=lpDDC->SetHWnd(0, hWnd);
	if(res) {
		dderr("SetHWnd", res);
		return;
	}
	res=lpDDPrim->SetClipper(lpDDC);
	if(res) {
		dderr("SetClipper", res);
		return;
	}
	if(dxversion < 4){
		DDSCAPS ddsc;
		memset(&ddsc, 0, sizeof(DDSCAPS));
		ddsc.dwCaps = DDSCAPS_BACKBUFFER;
		res=lpDDPrim->GetAttachedSurface(&ddsc, &lpDDBack);
	}
	else {
		DDSCAPS2 ddsc;
		memset(&ddsc, 0, sizeof(DDSCAPS2));
		ddsc.dwCaps = DDSCAPS_BACKBUFFER;
		res=lpDDPrim->GetAttachedSurface((DDSCAPS *)&ddsc, &lpDDBack);
	}
	if(res) {
		dderr("GetAttachedSurface", res);
		return;
	}
	printrefs(lpDDBack, "> lpDDBack");

	while(lpDDPrim->Release());
	printrefs(lpDDBack, "< lpDDBack");

	Sleep(500);
	res=lpDD->SetCooperativeLevel(hWnd, DDSCL_NORMAL);
	if(res) {
		dderr("SetCooperativeLevel", res);
		return;
	}

	__try{while(lpDDBack->Release());} __except(EXCEPTION_EXECUTE_HANDLER){};
	__try{while(lpDDPrim->Release());} __except(EXCEPTION_EXECUTE_HANDLER){};
	__try{while(lpDDBack->Release());} __except(EXCEPTION_EXECUTE_HANDLER){};
	__try{while(lpDD->Release());} __except(EXCEPTION_EXECUTE_HANDLER){};

}

int main(int argc, char *argv[])
{
	DxTester(GetDesktopWindow(), 1);
	DxTester(GetDesktopWindow(), 2);
	//DxTester(GetDesktopWindow(), 3);
	DxTester(GetDesktopWindow(), 4);
	DxTester(GetDesktopWindow(), 7);
	DsTester(GetDesktopWindow(), 1);
	DsTester(GetDesktopWindow(), 2);
	//DxTester(GetDesktopWindow(), 3);
	DsTester(GetDesktopWindow(), 4);
	DsTester(GetDesktopWindow(), 7);
	getchar();
}
