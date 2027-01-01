#include <windows.h>
#include <stdio.h>
#include <ddraw.h>
#include <d3d9.h>

#define STEP 	{ printf("press ENTER to continue @%d ...", __LINE__); fflush(stdout); getchar(); }

#define _FACD3D  0x876
#define MAKE_D3DHRESULT( code )  MAKE_HRESULT( 1, _FACD3D, code )
#define MAKE_D3DSTATUS( code )  MAKE_HRESULT( 0, _FACD3D, code )

#define D3DERR_DRIVERINTERNALERROR              MAKE_D3DHRESULT(2087)
#define D3DERR_NOTFOUND                         MAKE_D3DHRESULT(2150)
#define D3DERR_MOREDATA                         MAKE_D3DHRESULT(2151)
#define D3DERR_DEVICELOST                       MAKE_D3DHRESULT(2152)
#define D3DERR_DEVICENOTRESET                   MAKE_D3DHRESULT(2153)
#define D3DERR_NOTAVAILABLE                     MAKE_D3DHRESULT(2154)
#define D3DERR_OUTOFVIDEOMEMORY                 MAKE_D3DHRESULT(380)
#define D3DERR_INVALIDDEVICE                    MAKE_D3DHRESULT(2155)
#define D3DERR_INVALIDCALL                      MAKE_D3DHRESULT(2156)
#define D3DERR_DRIVERINVALIDCALL                MAKE_D3DHRESULT(2157)
#define D3DERR_WASSTILLDRAWING                  MAKE_D3DHRESULT(540)
#define D3DOK_NOAUTOGEN                         MAKE_D3DSTATUS(2159)

#define D3DERR_DEVICEREMOVED                    MAKE_D3DHRESULT(2160)
#define S_NOT_RESIDENT                          MAKE_D3DSTATUS(2165)
#define S_RESIDENT_IN_SHARED_MEMORY             MAKE_D3DSTATUS(2166)
#define S_PRESENT_MODE_CHANGED                  MAKE_D3DSTATUS(2167)
#define S_PRESENT_OCCLUDED                      MAKE_D3DSTATUS(2168)
#define D3DERR_DEVICEHUNG                       MAKE_D3DHRESULT(2164)
#define D3DERR_UNSUPPORTEDOVERLAY               MAKE_D3DHRESULT(2171)
#define D3DERR_UNSUPPORTEDOVERLAYFORMAT         MAKE_D3DHRESULT(2172)
#define D3DERR_CANNOTPROTECTCONTENT             MAKE_D3DHRESULT(2173)
#define D3DERR_UNSUPPORTEDCRYPTO                MAKE_D3DHRESULT(2174)
#define D3DERR_PRESENT_STATISTICS_DISJOINT      MAKE_D3DHRESULT(2180)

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
		// D3D errors
		case D3DERR_WRONGTEXTUREFORMAT: 		eb=(char *)"D3DERR_WRONGTEXTUREFORMAT"; break;
		case D3DERR_UNSUPPORTEDCOLOROPERATION: 	eb=(char *)"D3DERR_UNSUPPORTEDCOLOROPERATION"; break;
		case D3DERR_UNSUPPORTEDCOLORARG: 		eb=(char *)"D3DERR_UNSUPPORTEDCOLORARG"; break;
		case D3DERR_UNSUPPORTEDALPHAOPERATION: 	eb=(char *)"D3DERR_UNSUPPORTEDALPHAOPERATION"; break;
		case D3DERR_UNSUPPORTEDALPHAARG: 		eb=(char *)"D3DERR_UNSUPPORTEDALPHAARG"; break;
		case D3DERR_TOOMANYOPERATIONS: 		 	eb=(char *)"D3DERR_TOOMANYOPERATIONS"; break;
		case D3DERR_CONFLICTINGTEXTUREFILTER: 	eb=(char *)"D3DERR_CONFLICTINGTEXTUREFILTER"; break;
		case D3DERR_UNSUPPORTEDFACTORVALUE: 	eb=(char *)"D3DERR_UNSUPPORTEDFACTORVALUE"; break;
		case D3DERR_CONFLICTINGRENDERSTATE: 	eb=(char *)"D3DERR_CONFLICTINGRENDERSTATE"; break;
		case D3DERR_UNSUPPORTEDTEXTUREFILTER: 	eb=(char *)"D3DERR_UNSUPPORTEDTEXTUREFILTER"; break;
		case D3DERR_CONFLICTINGTEXTUREPALETTE: 	eb=(char *)"D3DERR_CONFLICTINGTEXTUREPALETTE"; break;
		case D3DERR_DRIVERINTERNALERROR: 		eb=(char *)"D3DERR_DRIVERINTERNALERROR"; break;
		case D3DERR_NOTFOUND: 		 			eb=(char *)"D3DERR_NOTFOUND"; break;
		case D3DERR_MOREDATA: 		 			eb=(char *)"D3DERR_MOREDATA"; break;
		case D3DERR_DEVICELOST: 		 		eb=(char *)"D3DERR_DEVICELOST"; break;
		case D3DERR_DEVICENOTRESET: 		 	eb=(char *)"D3DERR_DEVICENOTRESET"; break;
		case D3DERR_NOTAVAILABLE: 		 		eb=(char *)"D3DERR_NOTAVAILABLE"; break;
		//case D3DERR_OUTOFVIDEOMEMORY: 		 	eb=(char *)"D3DERR_OUTOFVIDEOMEMORY"; break;
		case D3DERR_INVALIDDEVICE: 		 		eb=(char *)"D3DERR_INVALIDDEVICE"; break;
		case D3DERR_INVALIDCALL: 		 		eb=(char *)"D3DERR_INVALIDCALL"; break;
		case D3DERR_DRIVERINVALIDCALL: 		 	eb=(char *)"D3DERR_DRIVERINVALIDCALL"; break;
		//case D3DERR_WASSTILLDRAWING: 		 	eb=(char *)"D3DERR_WASSTILLDRAWING"; break;
		case D3DOK_NOAUTOGEN: 		 			eb=(char *)"D3DOK_NOAUTOGEN"; break;
		case D3DERR_DEVICEREMOVED: 		 		eb=(char *)"D3DERR_DEVICEREMOVED"; break;
		case D3DERR_DEVICEHUNG: 		 		eb=(char *)"D3DERR_DEVICEHUNG"; break;
		case D3DERR_UNSUPPORTEDOVERLAY: 		eb=(char *)"D3DERR_UNSUPPORTEDOVERLAY"; break;
		case D3DERR_UNSUPPORTEDOVERLAYFORMAT: 	eb=(char *)"D3DERR_UNSUPPORTEDOVERLAYFORMAT"; break;
		case D3DERR_CANNOTPROTECTCONTENT: 		eb=(char *)"D3DERR_CANNOTPROTECTCONTENT"; break;
		case D3DERR_UNSUPPORTEDCRYPTO: 		 	eb=(char *)"D3DERR_UNSUPPORTEDCRYPTO"; break;
		case D3DERR_PRESENT_STATISTICS_DISJOINT:eb=(char *)"D3DERR_PRESENT_STATISTICS_DISJOINT"; break;
	}
	return eb;
}

//Operating system    Version number dwMajorVersion dwMinorVersion Other
//Windows 8                 6.2            6              2        OSVERSIONINFOEX.wProductType == VER_NT_WORKSTATION
//Windows Server 2012       6.2            6              2        OSVERSIONINFOEX.wProductType != VER_NT_WORKSTATION
//Windows 7                 6.1            6              1        OSVERSIONINFOEX.wProductType == VER_NT_WORKSTATION
//Windows Server 2008 R2    6.1            6              1        OSVERSIONINFOEX.wProductType != VER_NT_WORKSTATION
//Windows Server 2008       6              6              0        OSVERSIONINFOEX.wProductType != VER_NT_WORKSTATION
//Windows Vista             6              6              0        OSVERSIONINFOEX.wProductType == VER_NT_WORKSTATION
//Windows Server 2003 R2    5.2            5              2        GetSystemMetrics(SM_SERVERR2) != 0
//Windows Home Server       5.2            5              2        OSVERSIONINFOEX.wSuiteMask & VER_SUITE_WH_SERVER
//Windows Server 2003       5.2            5              2        GetSystemMetrics(SM_SERVERR2) == 0
//Windows XP Prof x64 Ed    5.2            5              2        (OSVERSIONINFOEX.wProductType == VER_NT_WORKSTATION) && (SYSTEM_INFO.wProcessorArchitecture==PROCESSOR_ARCHITECTURE_AMD64)
//Windows XP                5.1            5              1        Not applicable
//Windows 2000              5              5              0        Not applicable

BOOL isXP(){
    DWORD version = GetVersion();
    DWORD major = (DWORD)(LOBYTE(LOWORD(version)));
    DWORD minor = (DWORD)(HIBYTE(LOWORD(version)));
    //return ((major == 5) && (minor == 1)); // 5.1 is WIN Xp  5.2 is XP x64
    return (major == 5);
}

int main(int argc, char *argv[])
{
	// OS Version
	DWORD version = GetVersion();
	OSVERSIONINFOA VersionInformationA;
	OSVERSIONINFOW VersionInformationW;
	printf("reporter 1.2: (c)GHO 2022\n\tnote: 1KB = 1024B, 1MB = 1024KB\n\n");
	printf("OS info:\n");
	printf("GetVersion=%#x (major=%d minor=%d build=%d)\n", version, version & 0x00FF, (version & 0xFF00)>>8, (version & 0xFFFF0000)>>16);
	VersionInformationA.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);
	if(GetVersionExA(&VersionInformationA))
		printf("GetVersionExA: major=%d minor=%d build=%d platform=%d version=\"%s\"\n", 
			VersionInformationA.dwMajorVersion,
			VersionInformationA.dwMinorVersion,
			VersionInformationA.dwBuildNumber,
			VersionInformationA.dwPlatformId,
			VersionInformationA.szCSDVersion
		);
	VersionInformationW.dwOSVersionInfoSize = sizeof(OSVERSIONINFOW);
	if(GetVersionExW(&VersionInformationW))
		printf("GetVersionExW: major=%d minor=%d build=%d platform=%d version=\"%ls\"\n", 
			VersionInformationW.dwMajorVersion,
			VersionInformationW.dwMinorVersion,
			VersionInformationW.dwBuildNumber,
			VersionInformationW.dwPlatformId,
			VersionInformationW.szCSDVersion
		);

	// RAM info
	// Use to convert bytes to KB
#define DIV 1024
	// Specify the width of the field in which to print the numbers. 
	// The asterisk in the format specifier "%*I64d" takes an integer 
	// argument and uses it to pad and right justify the number.
#define WIDTH 7
	printf("\nRAM info (actual):\n");
	MEMORYSTATUSEX statex;
	statex.dwLength = sizeof (statex);
	GlobalMemoryStatusEx (&statex);
	printf ("%*ld%% of memory in use.\n", WIDTH, statex.dwMemoryLoad);
	printf ("%*I64d total KB of physical memory.\n", WIDTH, statex.ullTotalPhys/DIV);
	printf ("%*I64d free  KB of physical memory.\n", WIDTH, statex.ullAvailPhys/DIV);
	printf ("%*I64d total KB of paging file.\n", WIDTH, statex.ullTotalPageFile/DIV);
	printf ("%*I64d free  KB of paging file.\n", WIDTH, statex.ullAvailPageFile/DIV);
	printf ("%*I64d total KB of virtual memory.\n", WIDTH, statex.ullTotalVirtual/DIV);
	printf ("%*I64d free  KB of virtual memory.\n", WIDTH, statex.ullAvailVirtual/DIV);
	// Show the amount of extended memory available.
	printf ("%*I64d free  KB of extended memory.\n", WIDTH, statex.ullAvailExtendedVirtual/DIV);

	printf("\nRAM info (legacy):\n");
	MEMORYSTATUS status;
	status.dwLength = sizeof (status);
	GlobalMemoryStatus (&status);
	printf ("%*ld%% of memory in use.\n", WIDTH, status.dwMemoryLoad);
	printf ("%*d total KB of physical memory.\n", WIDTH, status.dwTotalPhys/DIV);
	printf ("%*d free  KB of physical memory.\n", WIDTH, status.dwAvailPhys/DIV);
	printf ("%*d total KB of paging file.\n", WIDTH, status.dwTotalPageFile/DIV);
	printf ("%*d free  KB of paging file.\n", WIDTH, status.dwAvailPageFile/DIV);
	printf ("%*d total KB of virtual memory.\n", WIDTH, status.dwTotalVirtual/DIV);
	printf ("%*d free  KB of virtual memory.\n", WIDTH, status.dwAvailVirtual/DIV);

	// drive space info
	printf("\ndrive info:\n");
	char RootPathName[6];
	for(char drive='C'; drive <= 'Z'; drive++){
		UINT devType;
		DWORD SectorsPerCluster;
		DWORD BytesPerSector;
		DWORD NumberOfFreeClusters;
		DWORD TotalNumberOfClusters;
		ULONG free;
		LONGLONG size;
		char *sType;
		sprintf(RootPathName, "%c:\\", drive);
		devType = GetDriveTypeA(RootPathName);
		switch(devType){
			case DRIVE_REMOVABLE:
			case DRIVE_FIXED:
			case DRIVE_CDROM:
				//sType = (char *)((devType == DRIVE_FIXED) ? "HD" : "CD");
				if(devType == DRIVE_FIXED) sType="HD";
				if(devType == DRIVE_CDROM) sType="CD";
				if(devType == DRIVE_REMOVABLE) sType="RM";
				if(GetDiskFreeSpaceA(
					RootPathName, 
					&SectorsPerCluster, 
					&BytesPerSector, 
					&NumberOfFreeClusters,
					&TotalNumberOfClusters)){
					printf("drive %c:\\ type=%s SectorsPerCluster=%d BytesPerSector=%d NumberOfFreeClusters=%d TotalNumberOfClusters=%d\n",
						drive, sType, 
						SectorsPerCluster, 
						BytesPerSector, 
						NumberOfFreeClusters,
						TotalNumberOfClusters);
					size = ((LONGLONG)SectorsPerCluster * (LONGLONG)BytesPerSector * (LONGLONG)TotalNumberOfClusters) / (LONGLONG)1048576;
					free = (100 * NumberOfFreeClusters) / TotalNumberOfClusters;
					printf("drive %c:\\ size=%lld MB %d%% free\n", drive, size, free);
				}
				else {
					printf("drive %c:\\ type=%s ERROR err=%d\n",
						drive, sType, GetLastError());
				};
				break;
		}
	}

	printf("\nVideo memory (legacy):\n");
	HMODULE hDdraw = LoadLibraryA("ddraw.dll");
	if(!hDdraw){
		printf("error while loading ddraw.dll\n");
	}
	else {
		LPDIRECTDRAW lpDD;
		HRESULT res;
		DDCAPS c1, c2;
		c1.dwSize = sizeof(c1);
		c2.dwSize = sizeof(c2);
		typedef HRESULT (WINAPI *DirectDrawCreate_Type)(LPGUID, LPDIRECTDRAW *, IUnknown *);
		DirectDrawCreate_Type pDirectDrawCreate = (DirectDrawCreate_Type)GetProcAddress(hDdraw, "DirectDrawCreate");
		res=(*pDirectDrawCreate)(NULL, &lpDD, NULL);
		if(res){
			printf("error in DirectDrawCreate res=%#x(%s)\n", res, ExplainDDError(res));
		}
		else {
			res = lpDD->GetCaps(&c1, &c2);
			if(res){
				printf("error in IDirectDraw::GetCaps res=%#x\n", res);
			}
			else{
				printf("Video HW memory (KB total, free)=%d\n", c1.dwVidMemTotal/1024, c1.dwVidMemFree/1024); 
				printf("Video SW memory (KB total, free)=%d\n", c2.dwVidMemTotal/1024, c2.dwVidMemFree/1024); 
			}
			lpDD->Release();
		}
	}

	printf("\nTexture memory (legacy):\n");
	HMODULE hD3D9 = LoadLibraryA("d3d9.dll");
	if(!hD3D9){
		printf("error while loading d3d9.dll\n");
	}
	else {
		// Use DIRECT3D9EX & DIRECT3DDEVICE9EX for Win10 compatibility.
		LPDIRECT3D9EX lpD3D;
		LPDIRECT3DDEVICE9EX lpD3DDex;
		LPDIRECT3DDEVICE9 lpD3DD;
		HRESULT res;
		typedef LPDIRECT3D9EX (WINAPI *Direct3DCreate9_Type)(UINT);
		Direct3DCreate9_Type pDirect3DCreate9 = (Direct3DCreate9_Type)GetProcAddress(hD3D9, "Direct3DCreate9");
		lpD3D = (*pDirect3DCreate9)(D3D_SDK_VERSION);
		if(!lpD3D){
			printf("error in Direct3DCreate9 err=%d\n", GetLastError());
		}
		else {
			HWND hwnd = CreateWindowA("static", "reporter", WS_OVERLAPPED, 0, 0, 400, 300, 0, NULL, NULL, NULL);
			ShowWindow(hwnd, SW_HIDE);
			printf("window: %#x\n", (DWORD)hwnd);

			D3DDEVTYPE d3dDevType = D3DDEVTYPE_HAL; // Specify D3DDEVTYPE_HAL to get video memory.
			D3DFORMAT d3dFormat = D3DFMT_UNKNOWN;
			D3DFORMAT d3dFormats[] = {
				D3DFMT_A8R8G8B8,
				D3DFMT_X8R8G8B8,
				D3DFMT_A1R5G5B5,
				D3DFMT_X1R5G5B5,
				D3DFMT_R5G6B5, 
				(D3DFORMAT)0};

			BOOL matched = FALSE;
			for(int i=0; d3dFormat=d3dFormats[i]; i++){
				res = lpD3D->CheckDeviceFormat(D3DADAPTER_DEFAULT, d3dDevType, d3dFormat, D3DUSAGE_RENDERTARGET, D3DRTYPE_SURFACE, d3dFormat);
				if(res)	printf("unsupported DeviceFormat(%d) res=%#x(%s)\n", d3dFormat, res, ExplainDDError(res));
				else {
					printf("using DeviceFormat=%d\n", d3dFormat);
					matched = TRUE;
					break;
				}
			}
			if(!matched){
				printf("No supported DeviceFormat found.\n");
				printf("press ENTER to terminate ...");
				getchar();
				return 0;
			}

			DWORD qLevels;
			res = lpD3D->CheckDeviceMultiSampleType(D3DADAPTER_DEFAULT, d3dDevType, d3dFormat, TRUE, D3DMULTISAMPLE_NONE, &qLevels);
			if(res)	printf("error in IDirect3D9::CheckDeviceMultiSampleType(%d) res=%#x(%s)\n", d3dFormat, res, ExplainDDError(res));
			else printf("quality levels=%d\n", qLevels);

			D3DPRESENT_PARAMETERS pp;
			pp.BackBufferWidth = 0;
			pp.BackBufferHeight = 0;
			//pp.BackBufferWidth = 400;
			//pp.BackBufferHeight = 300;
			pp.BackBufferFormat = D3DFMT_UNKNOWN;
			pp.BackBufferCount = 0;
			pp.MultiSampleType = D3DMULTISAMPLE_NONE;
			pp.MultiSampleQuality = 0;
			pp.SwapEffect = D3DSWAPEFFECT_COPY;
			pp.hDeviceWindow = hwnd;
			pp.Windowed = TRUE;
			pp.EnableAutoDepthStencil = FALSE;
			pp.AutoDepthStencilFormat = D3DFMT_D24S8;
			pp.Flags = 0;
			pp.FullScreen_RefreshRateInHz = 0;
			pp.PresentationInterval = D3DPRESENT_INTERVAL_DEFAULT;

			//__try {
			//if(&IDirect3D9Ex::CreateDeviceEx){
			if(!isXP()){
				// Use GreateDeviceEX for Win10 compatibility.
				res = lpD3D->CreateDeviceEx(D3DADAPTER_DEFAULT, d3dDevType, NULL, D3DCREATE_HARDWARE_VERTEXPROCESSING, &pp, NULL, &lpD3DDex);
				if(res){
					printf("error in IDirect3D9::CreateDevice res=%#x(%s)\n", res, ExplainDDError(res));
				}
				else{
					UINT AvailableTextureMem = lpD3DDex->GetAvailableTextureMem();
					printf("texture memory: %d KB\n", AvailableTextureMem / 1024);
					lpD3DDex->Release();
					DestroyWindow(hwnd);
				}
			}
			//__except(EXCEPTION_EXECUTE_HANDLER){
			else {
				res = lpD3D->CreateDevice(D3DADAPTER_DEFAULT, d3dDevType, NULL, D3DCREATE_HARDWARE_VERTEXPROCESSING, &pp, &lpD3DD);
				if(res){
					printf("error in IDirect3D9::CreateDevice res=%#x(%s)\n", res, ExplainDDError(res));
				}
				else{
					UINT AvailableTextureMem = lpD3DD->GetAvailableTextureMem();
					printf("texture memory: %d KB\n", AvailableTextureMem / 1024);
					lpD3DD->Release();
					DestroyWindow(hwnd);
				}
			}
		}
	}

	printf("press ENTER to terminate ...");
	getchar();
}
