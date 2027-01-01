#include <windows.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>
#include <tchar.h>

void syntax()
{
	printf("syntax: cdlocktest <path> <offset>\n");
    exit(0);
}

int recursive=0;
int matching=0;
int caseinsensitive=0;
int dumpsasciistring=0;
int dumpsshjisstring=0;

unsigned char *htos(unsigned char *);
unsigned char *utos(unsigned char *, int *);
static void bgrep(char *path, unsigned char *, int, int);
static void showasciistring(FILE *);
static void showshjisstring(FILE *);

int main(int argc, char *argv[])
{
	HANDLE f;
	char buffer[4096];
	DWORD read;

    printf("cdlocktest - by GHO v01.02 (c)2026\n");
    if (argc < 3) syntax();

	f = CreateFileA(argv[1], GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	printf("f=%#x\n", f);

	SetFilePointer(f, atoi(argv[2]), 0, 0);
	ReadFile(f, buffer, 1, &read, 0);
	if(read == 1){
		printf("c=%c(%#x)\n", buffer[0], buffer[0]);
	}
	else {
		printf("error %d\n", GetLastError());
	}

	CloseHandle(f);

}