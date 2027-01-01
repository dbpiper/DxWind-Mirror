
#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <winbase.h>
#include <tchar.h> 
#include <stdio.h>
#pragma comment(lib, "User32.lib")

extern LPCSTR GetFlagCaption(int, int);

#define MAXICONLEN 40000

BOOL bSearchFlag = FALSE;
BOOL bPause = FALSE;
BOOL bPathMatch = FALSE;
BOOL bCheckMode = FALSE;
BOOL bRecurseMode = FALSE;
BOOL NotMode = FALSE;
int mask;
int dxversion = -1;
char IconBuf[MAXICONLEN];
char *key = NULL;

void syntax()
{
	printf("usage:\n");
	printf("\tExportFinder [+|-]<flagname> | /dx=<n> [ /p ] [ /r ] [ /f<folderpath> ]\n");
	printf("\t/dx: list by directx hook version (0 = all)\n");
	printf("\t/p : path match, list only entries that have an existing target\n");
	printf("\t/r : recursive search in all subfolders\n");
	printf("\t/f : scan export files held in the specified folder\n");
}

void FindFileRecursive(char *path)
{
	WIN32_FIND_DATA ffd;
	HANDLE hFind = INVALID_HANDLE_VALUE;
	char szDir[MAX_PATH];
	DWORD dwError;

	//sprintf(szDir, "%s\\*.DXW", path);
	sprintf(szDir, "%s\\*", path);
	printf("searching in \"%s\" ...\n", szDir);
	hFind = FindFirstFile(szDir, &ffd);
	SetLastError(0);

	if (INVALID_HANDLE_VALUE == hFind) {
		printf("error %d\n", GetLastError());
		if(bPause) getchar();
		return;
   } 

	do {
		char fullpath[MAX_PATH];
		sprintf(fullpath, "%s\\%s", path, ffd.cFileName);
		//printf("debug: path2=%s\n", ffd.cFileName);
		DWORD iflag;
		if (ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
			//_tprintf(TEXT("  %s   <DIR>\n"), ffd.cFileName);
			if (strcmp(ffd.cFileName, ".") == 0 || strcmp(ffd.cFileName, "..") == 0)
				continue;
			FindFileRecursive(fullpath);
		}
		else {
			int dx;
			// check for .dxw extension ....
			if(bPathMatch){
				char path[MAX_PATH+1];
				GetPrivateProfileString("target", "path0", "", path, MAX_PATH, fullpath);
				if(path[1]==':') { // check only absolute paths 
					FILE *fp;
					if(fp=fopen(path,"rb")){
						printf("%s: %s\n", ffd.cFileName, path);
						fclose(fp);
					}
				}
			}
			else {
				//printf("debug: check key=%s\n", key);
				iflag = GetPrivateProfileInt("target", key, 0, fullpath);
				dx = GetPrivateProfileInt("target", "ver0", 0, fullpath);
				//printf("iflag=%x mask=%x file=%s\n", iflag, mask, ffd.cFileName);
				if(NotMode) {
					if(!(iflag & mask)) printf("~ %s\n", ffd.cFileName);
				}
				else {
					if((iflag & mask) || (dx == dxversion)) printf("%s\n", ffd.cFileName);
				}
			}
			if(bCheckMode){
				GetPrivateProfileString("target", "icon0", "", IconBuf, MAXICONLEN, fullpath);
				int len = (int)strlen(IconBuf);
				if(len>0){
					if((len % 2)) printf("!!! corrupted icon length=%d in %s\n", len, ffd.cFileName);
					for(int idx=0; idx<len; idx++){
						char c = IconBuf[idx];
						if(((c < '0') || (c > '9')) && ((c < 'A') || (c > 'F'))){
							printf("!!! corrupted icon data in %s\n", ffd.cFileName);
							break;
						}
					}
				}
			}
		}
   }
   while (FindNextFile(hFind, &ffd) != 0);
 
   dwError = GetLastError();
   if (dwError != ERROR_NO_MORE_FILES) {
      printf("error %d\n", dwError);
   }

   FindClose(hFind);
   printf("*** END ***\n");
}

void doFinder(int argc, char*argv[])
{
	char *flagspec;
	int i;
	DWORD dwError=0;
	char szDir[MAX_PATH];

#if 0
	sscanf(flagspec,"%d:%x", &flag, &mask);
	printf("looking for flag%d:%x\n", flag, mask);
#endif

	strcpy(szDir, TEXT(".\\exports"));

	//printf("debug: flagspec=%s\n", flagspec);
	for(int arg=1; arg<argc; arg++){
		flagspec = argv[arg];
		switch(flagspec[0]) {
			case '+':
				printf("debug: option + %s\n", &flagspec[1]);
				bSearchFlag = TRUE;
				//printf("debug: bSearchFlag=+\n");
				flagspec++;
				break;
			case '-':
				printf("debug: option - %s\n", &flagspec[1]);
				bSearchFlag = TRUE;
				flagspec++;
				NotMode=TRUE;
				break;
			case '/':
				if(flagspec[1]=='d') sscanf(flagspec, "/dx=%d", &dxversion);
				if(flagspec[1]=='p') bPathMatch=TRUE;
				if(flagspec[1]=='c') bCheckMode=TRUE;
				if(flagspec[1]=='r') bRecurseMode=TRUE;
				if(flagspec[1]=='f') {
					//sscanf(flagspec, "/f=%s", szDir);
					sscanf(&flagspec[2], "%s", szDir);
					printf("debug: option /f %s\n", szDir);
				}
				break;
			default:
				break;
		}
	}

	if(bSearchFlag) {
		LPCSTR GetFlagCaption(int, int);
		for(i=0; i<32; i++) if(!strcmp(flagspec, GetFlagCaption(0, i))) {key="flag0"; mask=(0x1 << i);}
		for(i=0; i<32; i++) if(!strcmp(flagspec, GetFlagCaption(1, i))) {key="flagg0"; mask=(0x1 << i);}
		for(i=0; i<32; i++) if(!strcmp(flagspec, GetFlagCaption(2, i))) {key="flagh0"; mask=(0x1 << i);}
		for(i=0; i<32; i++) if(!strcmp(flagspec, GetFlagCaption(3, i))) {key="flagi0"; mask=(0x1 << i);}
		for(i=0; i<32; i++) if(!strcmp(flagspec, GetFlagCaption(4, i))) {key="flagj0"; mask=(0x1 << i);}
		for(i=0; i<32; i++) if(!strcmp(flagspec, GetFlagCaption(5, i))) {key="flagk0"; mask=(0x1 << i);}
		for(i=0; i<32; i++) if(!strcmp(flagspec, GetFlagCaption(6, i))) {key="flagl0"; mask=(0x1 << i);}
		for(i=0; i<32; i++) if(!strcmp(flagspec, GetFlagCaption(7, i))) {key="flagm0"; mask=(0x1 << i);}
		for(i=0; i<32; i++) if(!strcmp(flagspec, GetFlagCaption(8, i))) {key="flagn0"; mask=(0x1 << i);}
		for(i=0; i<32; i++) if(!strcmp(flagspec, GetFlagCaption(9, i))) {key="flago0"; mask=(0x1 << i);}
		for(i=0; i<32; i++) if(!strcmp(flagspec, GetFlagCaption(10,i))) {key="flagp0"; mask=(0x1 << i);}
		for(i=0; i<32; i++) if(!strcmp(flagspec, GetFlagCaption(11,i))) {key="flagq0"; mask=(0x1 << i);}
		for(i=0; i<32; i++) if(!strcmp(flagspec, GetFlagCaption(12,i))) {key="flagr0"; mask=(0x1 << i);}
		for(i=0; i<32; i++) if(!strcmp(flagspec, GetFlagCaption(13,i))) {key="flags0"; mask=(0x1 << i);}
		for(i=0; i<32; i++) if(!strcmp(flagspec, GetFlagCaption(14,i))) {key="flagt0"; mask=(0x1 << i);}
		for(i=0; i<32; i++) if(!strcmp(flagspec, GetFlagCaption(15,i))) {key="flagu0"; mask=(0x1 << i);}
		for(i=0; i<32; i++) if(!strcmp(flagspec, GetFlagCaption(16,i))) {key="flagv0"; mask=(0x1 << i);}
		for(i=0; i<32; i++) if(!strcmp(flagspec, GetFlagCaption(17,i))) {key="flagw0"; mask=(0x1 << i);}
		for(i=0; i<32; i++) if(!strcmp(flagspec, GetFlagCaption(18,i))) {key="flagx0"; mask=(0x1 << i);}
		for(i=0; i<32; i++) if(!strcmp(flagspec, GetFlagCaption(19,i))) {key="flagy0"; mask=(0x1 << i);}
		if(!key) {
			printf("error: unknown flag \"%s\"\n", flagspec);
			return;
		}
	}

	printf("debug: path=%s\n", szDir);
	FindFileRecursive(szDir);
#if 0
   do {
		DWORD iflag;
		if (ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
			//_tprintf(TEXT("  %s   <DIR>\n"), ffd.cFileName);
			if (strcmp(fd.cFileName, ".") == 0 || strcmp(fd.cFileName, "..") == 0)
				continue;
		}
		else {
			char fullpath[MAX_PATH];
			int dx;
			strcpy(fullpath, ".\\exports\\");
			strcat(fullpath, ffd.cFileName);
			if(bPathMatch){
				char path[MAX_PATH+1];
				GetPrivateProfileString("target", "path0", "", path, MAX_PATH, fullpath);
				if(path[1]==':') { // check only absolute paths 
					FILE *fp;
					if(fp=fopen(path,"rb")){
						printf("%s: %s\n", ffd.cFileName, path);
						fclose(fp);
					}
				}
			}
			else {
				iflag = GetPrivateProfileInt("target", key, 0, fullpath);
				dx = GetPrivateProfileInt("target", "ver0", 0, fullpath);
				//printf("iflag=%x mask=%x file=%s\n", iflag, mask, ffd.cFileName);
				if(NotMode) {
					if(!(iflag & mask)) printf("~ %s\n", ffd.cFileName);
				}
				else {
					if((iflag & mask) || (dx == dxversion)) printf("%s\n", ffd.cFileName);
				}
			}
			if(bCheckMode){
				GetPrivateProfileString("target", "icon0", "", IconBuf, MAXICONLEN, fullpath);
				int len = (int)strlen(IconBuf);
				if(len>0){
					if((len % 2)) printf("!!! corrupted icon length=%d in %s\n", len, ffd.cFileName);
					for(int idx=0; idx<len; idx++){
						char c = IconBuf[idx];
						if(((c < '0') || (c > '9')) && ((c < 'A') || (c > 'F'))){
							printf("!!! corrupted icon data in %s\n", ffd.cFileName);
							break;
						}
					}
				}
			}
		}
   }
   while (FindNextFile(hFind, &ffd) != 0);
 
   dwError = GetLastError();
   if (dwError != ERROR_NO_MORE_FILES) {
      printf("error %d\n", dwError);
   }

   FindClose(hFind);
   printf("*** END ***\n");
#endif
   if(bPause) getchar();
}

int main(int argc, char*argv[])
{
	char cmdbuf[80];
    printf("DxWnd export finder (c)GHO 2014-2022\n");

	if (argc < 2) {
		syntax();
		printf("enter command:\n");
		while(TRUE) {
			gets(cmdbuf);
			if(strlen(cmdbuf)<2) break;
			char *args[2];
			args[0] = "expfinder";
			args[1] = cmdbuf;
			doFinder(2, args );
			printf("enter command or press ENTER to quit:\n");
		}
	}
	else {
		doFinder(argc, argv);
	}
}

