#include "windows.h"
#include "stdio.h"

int main(int argc, char *argv[])
{
	for(char drive='C'; drive<='Z'; drive++){
		char RootPathName[8];
		DWORD SectorsPerCluster, BytesPerSector, NumberOfFreeClusters, TotalNumberOfClusters;
		DWORD mbFree, mbTotal;
		sprintf(RootPathName, "%c:\\", drive);
		if(GetDiskFreeSpaceA(RootPathName, &SectorsPerCluster, &BytesPerSector, &NumberOfFreeClusters, &TotalNumberOfClusters)){
			printf("disk %c: SectorsPerCluster=%d BytesPerSector=%d NumberOfFreeClusters=%d TotalNumberOfClusters=%d\n",
				drive, SectorsPerCluster, BytesPerSector, NumberOfFreeClusters, TotalNumberOfClusters);

			mbFree = ((NumberOfFreeClusters / 1024) * (SectorsPerCluster * BytesPerSector)) / 1024;
			mbTotal = ((TotalNumberOfClusters / 1024) * (SectorsPerCluster * BytesPerSector)) / 1024;

			printf("\tfree %d MByte / total %d MByte\n\n", mbFree, mbTotal);
		}
	}
	printf("press any key to quit ...");
	getchar();
}
