#include "windows.h"
#include "stdio.h"

int main(int argc, char *argv[])
{
	DWORD t0;
	LARGE_INTEGER q0;
	DWORD tick;
	LARGE_INTEGER PerformanceCount, PerformanceFrequency;
	BOOL ret;
	ret = QueryPerformanceCounter(&q0);
	if(!ret) {
		printf("ERROR: QueryPerformanceCounter unavailable\n");
		exit(1);
	}
	ret = QueryPerformanceFrequency(&PerformanceFrequency);
	if(!ret) {
		printf("ERROR: PerformanceFrequency unavailable\n");
		exit(2);
	}
	printf("performance frequency: %lld\n", PerformanceFrequency.QuadPart);
	t0 = GetTickCount();
	while(TRUE){
		ret = QueryPerformanceCounter(&PerformanceCount);
		tick = GetTickCount();
		if((tick - t0) > 1000) break;
	}
	printf("performance counter @1sec = %lld\n", PerformanceCount.QuadPart - q0.QuadPart);
	while(TRUE){
		ret = QueryPerformanceCounter(&PerformanceCount);
		tick = GetTickCount();
		if((tick - t0) > 2000) break;
	}
	printf("performance counter @2sec = %lld\n", PerformanceCount.QuadPart - q0.QuadPart);
	while(TRUE){
		ret = QueryPerformanceCounter(&PerformanceCount);
		tick = GetTickCount();
		if((tick - t0) > 3000) break;
	}
	printf("performance counter @3sec = %lld\n", PerformanceCount.QuadPart - q0.QuadPart);
	while(TRUE){
		ret = QueryPerformanceCounter(&PerformanceCount);
		tick = GetTickCount();
		if((tick - t0) > 4000) break;
	}
	printf("performance counter @4sec = %lld\n", PerformanceCount.QuadPart - q0.QuadPart);
}