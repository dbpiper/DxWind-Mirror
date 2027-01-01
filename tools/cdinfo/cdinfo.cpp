// CDRipper.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include <windows.h>
#include <stdio.h>

int main( int argc, char *argv[] )
{
	char drive;
	char root[8];
	char lpVolumeNameBuffer[MAX_PATH+1];
	char lpFileSystemNameBuffer[MAX_PATH+1];
	DWORD dwVolumeNameSerialNumber;
	DWORD dwFileSystemFlags;
	DWORD dwMaximumComponentLength;
	DWORD dwSectorsPerCluster;
	DWORD dwBytesPerSector;
	DWORD dwNumberOfFreeClusters;
	DWORD dwTotalNumbrOfClusters;
	BOOL ret;

	printf("cdinfo (c)Gho 2023\n"
		"\nsyntax: cdinfo <drive letter>\n\n");

	if(argc > 1) drive = argv[1][0];
	sprintf(root, "%c:\\", drive);
	ret = GetVolumeInformationA(
		root, 
		lpVolumeNameBuffer, MAX_PATH, 
		&dwVolumeNameSerialNumber, 
		&dwMaximumComponentLength, 
		&dwFileSystemFlags, 
		lpFileSystemNameBuffer, MAX_PATH);

	if(ret){
		printf("device \"%s\":\n", root);
		printf("[volume]\n");
		printf("volumeName=\"%s\"\n", lpVolumeNameBuffer);
		printf("serialNumber=%d\n", dwVolumeNameSerialNumber);
		printf("maxComponentLen=%d\n", dwMaximumComponentLength);
		printf("fsFlags=%d\n", dwFileSystemFlags);
		printf("fileSystemName=\"%s\"\n", lpFileSystemNameBuffer);
	}
	else{
		printf("GetVolumeInformationA(\"%s\") error err=%d\n", root, GetLastError());
	}

	ret = GetDiskFreeSpaceA(
		root,
		&dwSectorsPerCluster,
		&dwBytesPerSector,
		&dwNumberOfFreeClusters,
		&dwTotalNumbrOfClusters);

	if(ret){
		printf("\n[geometry]\n");
		printf("SectorsPerCluster=%d\n", dwSectorsPerCluster);
		printf("BytesPerSector=%d\n", dwBytesPerSector);
		printf("NumberOfFreeClusters=%d\n", dwNumberOfFreeClusters);
		printf("TotalNumbrOfClusters=%d\n", dwTotalNumbrOfClusters);
	}
	else{
		printf("GetDiskFreeSpaceA(\"%s\") error err=%d\n", root, GetLastError());
	}

	printf("press any key to terminate\n");
	getchar();
    return 0;
}