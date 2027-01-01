#include <windows.h>
#include <stdio.h>

static BOOL FileExists(char *sTargetPath)
{
	BOOL ret;
	HANDLE hFile;
	hFile = CreateFile(sTargetPath, // file name 
		GENERIC_READ,          // open for reading 
		0,                     // do not share 
		NULL,                  // default security 
		OPEN_EXISTING,         // existing file only 
		FILE_ATTRIBUTE_NORMAL, // normal file 
		NULL);                 // no template 
    if (hFile == INVALID_HANDLE_VALUE) { 
		printf("error=%d\n", GetLastError());
        ret = FALSE;
    }
	else {
		CloseHandle(hFile);
		ret = TRUE;
	}
	printf("file %s exists=%s\n", sTargetPath, ret ? "YES" : "NO");
	return ret;
}

static BOOL FileExistsF(char *sTargetPath)
{
	BOOL ret;
	FILE *f;
	f = fopen(sTargetPath, "r");
	ret = (f != NULL);
	printf("file %s exists=%s\n", sTargetPath, ret ? "YES" : "NO");
	return ret;
}

int main(int argc, char *argv[])
{
	FileExists(argv[1]);
	FileExistsF(argv[1]);
}