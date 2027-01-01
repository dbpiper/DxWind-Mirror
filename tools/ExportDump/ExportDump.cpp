
#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <winbase.h>
#include <tchar.h> 
#include <stdio.h>

#define MAXDATALEN 2048 

void dumpElement(char *key, int i, char *path)
{
	char retString[MAXDATALEN+1];
	char fromKeyName[20];
	char toKeyName[20];
	sprintf(fromKeyName, "%s%d", key, i);
	GetPrivateProfileString("target", fromKeyName, "", retString, MAXDATALEN, ".\\dxwnd.ini");
	sprintf(toKeyName, "%s0", key);
	WritePrivateProfileString("target", toKeyName, retString, path);
}

BOOL dumpEntry(int i)
{
	FILE *expFile;
	char path[MAX_PATH+1];
	char keyName[MAX_PATH+1];
	char retString[80+1];
	int version = 2;
	sprintf(keyName, "title%d", i, path);
	GetPrivateProfileString("target", keyName, "", retString, MAX_PATH, ".\\dxwnd.ini");
	//printf("debug: %s -> %s\n", keyName, retString);
	// check if the entry exists or the list is terminated
	if(strlen(retString) == 0) return FALSE;

	// clear invalid characters for file pathnames
	size_t badCharIndex;
	while((badCharIndex = strcspn(retString, "<>:\"/\\|?*")) < strlen(retString)) strcpy(&retString[badCharIndex], &retString[badCharIndex + 1]);

	// build a new export, adding a version number if necessary
	sprintf(path, ".\\expdump\\%s.dxw", retString);
	while((expFile = fopen(path, "r")) != NULL){
		fclose(expFile);
		sprintf(path, ".\\expdump\\%s(%d).dxw", retString, version++);
	}
	printf("building export file \"%s\"\n", path);

	// copy the content
	dumpElement("title", i, path);
	dumpElement("path", i, path);
	dumpElement("startfolder", i, path);
	dumpElement("launchpath", i, path);
	dumpElement("cmdline", i, path);
	dumpElement("msshims", i, path);
	dumpElement("icon", i, path);
	dumpElement("module", i, path);
	dumpElement("opengllib", i, path);
	dumpElement("notes", i, path);
	dumpElement("registry", i, path);
	dumpElement("ver", i, path);
	dumpElement("monitorid", i, path);
	dumpElement("filterid", i, path);
	dumpElement("renderer", i, path);
	dumpElement("coord", i, path);
	dumpElement("flag", i, path);
	dumpElement("flagg", i, path);
	dumpElement("flagh", i, path);
	dumpElement("flagi", i, path);
	dumpElement("flagj", i, path);
	dumpElement("flagk", i, path);
	dumpElement("flagl", i, path);
	dumpElement("flagm", i, path);
	dumpElement("flagn", i, path);
	dumpElement("flago", i, path);
	dumpElement("flagp", i, path);
	dumpElement("flagq", i, path);
	dumpElement("flagr", i, path);
	dumpElement("flags", i, path);
	dumpElement("flagt", i, path);
	dumpElement("flagu", i, path);
	dumpElement("flagv", i, path);
	dumpElement("flagw", i, path);
	dumpElement("flagx", i, path);
	dumpElement("flagy", i, path);
	dumpElement("tflag", i, path);
	dumpElement("dflag", i, path);
	dumpElement("dflagb", i, path);
	dumpElement("posx", i, path);
	dumpElement("posy", i, path);
	dumpElement("sizx", i, path);
	dumpElement("sizy", i, path);
	dumpElement("maxfps", i, path);
	dumpElement("initts", i, path);
	dumpElement("winver", i, path);
	dumpElement("maxres", i, path);
	dumpElement("swapeffect", i, path);
	dumpElement("maxddinterface", i, path);
	dumpElement("slowratio", i, path);
	dumpElement("scanline", i, path);
	dumpElement("initresw", i, path);
	dumpElement("initresh", i, path);
	dumpElement("fakehddrive", i, path);
	dumpElement("fakecddrive", i, path);
	dumpElement("cdadrive", i, path);
	dumpElement("wavevol", i, path);
	dumpElement("midivol", i, path);
	dumpElement("cdvol", i, path);
	dumpElement("gvol", i, path);
	dumpElement("codepage", i, path);
	dumpElement("lang", i, path);
	dumpElement("country", i, path);
	dumpElement("commitaddress", i, path);
	dumpElement("commitlength", i, path);
	return TRUE;
}

int main(int argc, char*argv[])
{
	int k;
    printf("DxWnd export dumper (c)GHO 2023\n");

	if(!CreateDirectory (".\\expdump", NULL)){
		if(GetLastError() != ERROR_ALREADY_EXISTS){
			printf("error %d in CreateDirectory(.\\expdump)\n", GetLastError());
			exit(-1);
		}
	}

	for(k=0; k<256; k++){
		if(!dumpEntry(k)) break;
	}
	printf("Expdump: %d exports created\n", k);
}

