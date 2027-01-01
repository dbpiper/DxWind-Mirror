// CDRipper.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include <windows.h>
#include <stdio.h>

int main( int argc, char *argv[] )
{
	char *format;
	int nTracks;
	MCIERROR ret;
	MCIDEVICEID id;
	MCI_OPEN_PARMSA op = { 0 };
	MCI_SET_PARMS setp = { 0 };
	MCI_STATUS_PARMS statp = { 0 };
	MCI_INFO_PARMS infop  = { 0 };
	char sBuffer[256+1];
	BOOL strings;
	DWORD dwItem = 0;

	printf("cdhack (c)Gho 2023-2025\n"
		"\nsyntax: cdhack [start_][msf|tmsf|msec][_s]\n\n");

	format = "tmsf";
	if(argc > 1) format = argv[1];

	memset(&op, 0, sizeof(op));
	op.lpstrDeviceType = (LPCTSTR)MCI_DEVTYPE_CD_AUDIO;
	op.wDeviceID = 0;
	if(ret = mciSendCommand(0, MCI_OPEN, MCI_OPEN_TYPE|MCI_OPEN_TYPE_ID|MCI_OPEN_SHAREABLE, (DWORD_PTR)&op)){
		printf( "Cannot open audio cd-drive! ret=%#x\n", ret);
        return 0;
	};
	id = op.wDeviceID;
	printf("cdaudio id=%#x\n", id);

	memset(&setp, 0, sizeof(setp));
	setp.dwTimeFormat = -1;
	if(!strcmp(format, "msf")) {
		setp.dwTimeFormat = MCI_FORMAT_MSF;
		dwItem = MCI_STATUS_LENGTH;
		strings = FALSE;
	}
	if(!strcmp(format, "tmsf")) {
		setp.dwTimeFormat = MCI_FORMAT_TMSF;
		dwItem = MCI_STATUS_LENGTH;
		strings = FALSE;
	}
	if(!strcmp(format, "msec")) {
		setp.dwTimeFormat = MCI_FORMAT_MILLISECONDS;
		dwItem = MCI_STATUS_LENGTH;
		strings = FALSE;
	}
	if(!strcmp(format, "milliseconds")) {
		setp.dwTimeFormat = MCI_FORMAT_MILLISECONDS;
		dwItem = MCI_STATUS_LENGTH;
		strings = FALSE;
	}
	if(!strcmp(format, "msf_s")) {
		setp.dwTimeFormat = MCI_FORMAT_MSF;
		dwItem = MCI_STATUS_LENGTH;
		strings = TRUE;
	}
	if(!strcmp(format, "tmsf_s")) {
		setp.dwTimeFormat = MCI_FORMAT_TMSF;
		dwItem = MCI_STATUS_LENGTH;
		strings = TRUE;
	}
	if(!strcmp(format, "start_msec")) {
		setp.dwTimeFormat = MCI_FORMAT_MILLISECONDS;
		dwItem = MCI_STATUS_POSITION;
		strings = TRUE;
	}
	if(!strcmp(format, "start_msec_s")) {
		setp.dwTimeFormat = MCI_FORMAT_MILLISECONDS;
		dwItem = MCI_STATUS_POSITION;
		strings = TRUE;
	}
	if(!strcmp(format, "start_msf")) {
		setp.dwTimeFormat = MCI_FORMAT_MSF;
		dwItem = MCI_STATUS_POSITION;
		strings = FALSE;
	}
	if(!strcmp(format, "start_msf_s")) {
		setp.dwTimeFormat = MCI_FORMAT_MSF;
		dwItem = MCI_STATUS_POSITION;
		strings = TRUE;
	}
	if(!strcmp(format, "start_tmsf")) {
		setp.dwTimeFormat = MCI_FORMAT_TMSF;
		dwItem = MCI_STATUS_POSITION;
		strings = FALSE;
	}
	if(!strcmp(format, "start_tmsf_s")) {
		setp.dwTimeFormat = MCI_FORMAT_TMSF;
		dwItem = MCI_STATUS_POSITION;
		strings = TRUE;
	}
	if(setp.dwTimeFormat == -1){
		printf( "unknown time format=%s\n", format);
        return 0;
	};

	if(ret = mciSendCommand(id, MCI_SET, MCI_SET_TIME_FORMAT, (DWORD_PTR)&setp)){
		printf( "set time format error format=%s ret=%#x\n", format, ret);
        return 0;
	};

	memset(&statp, 0, sizeof(statp));
	statp.dwItem = MCI_STATUS_NUMBER_OF_TRACKS;
	if(ret = mciSendCommand(id, MCI_STATUS, MCI_STATUS_ITEM | MCI_WAIT, (DWORD_PTR)&statp)){
		printf( "get number of tracks error ret=%#x\n", ret);
        //return 0;
	};
	printf("tracks=%d\n", statp.dwReturn);
	nTracks = statp.dwReturn;
 
	printf("\n[info]\n");
 	memset(&infop, 0, sizeof(infop));
	memset(sBuffer, 0, sizeof(sBuffer));
	infop.lpstrReturn = sBuffer;
	infop.dwRetSize = 256;
	if(ret = mciSendCommand(id, MCI_INFO, MCI_INFO_MEDIA_IDENTITY | MCI_WAIT, (DWORD_PTR)&infop)){
		printf( "cd identity error=%x\n", ret);
	}
	else {
		printf("identity=\"%s\"\n", infop.lpstrReturn);
	}
 	memset(&infop, 0, sizeof(infop));
	memset(sBuffer, 0, sizeof(sBuffer));
	infop.lpstrReturn = sBuffer;
	infop.dwRetSize = 256;
	if(ret = mciSendCommand(id, MCI_INFO, MCI_INFO_PRODUCT | MCI_WAIT, (DWORD_PTR)&infop)){
		printf( "info product error=%x\n", ret);
	}
	else {
		printf("product=\"%s\"\n", infop.lpstrReturn);
	}

	printf("\n[%s]\n", format);
	if(strings){
		char cmd[80+1];
		char retString[80+1];
		sprintf(cmd, "status cdaudio length");
		if(ret = mciSendStringA(cmd, retString, 80, NULL)){
			printf( "status error on cd\n" );
		}
		else {
			printf("cd=\"%s\"\n", retString);
		}
	}
	else {
		memset(&statp, 0, sizeof(statp));
		statp.dwItem = MCI_STATUS_LENGTH;
		if(ret = mciSendCommand(id, MCI_STATUS, MCI_STATUS_ITEM, (DWORD_PTR)&statp)){
			printf( "cd length error=%x\n", ret);
		}
		else {
			printf("cd=%d\n", statp.dwReturn);
		}
	}
	for ( int i=1; i<=nTracks; i++ )
    {
		if(strings){
			char cmd[80+1];
			char retString[80+1];
			char *query = (dwItem == MCI_STATUS_LENGTH) ? "length" : "position"; 
			sprintf(cmd, "status cdaudio %s track %d", query, i);
			if(ret = mciSendStringA(cmd, retString, 80, NULL)){
				printf( "status error on track=%d\n", i);
				break;
			};
			printf("track%02i=\"%s\"\n", i, retString);
		}
		else {
			memset(&statp, 0, sizeof(statp));
			statp.dwTrack = i;
			statp.dwItem = dwItem;
			if(ret = mciSendCommand(id, MCI_STATUS, MCI_TRACK | MCI_STATUS_ITEM, (DWORD_PTR)&statp)){
				printf( "status error on track=%d\n", i);
				break;
			};
			printf("track%02i=%d\n", i, statp.dwReturn);
		}
	}

	printf("press any key to terminate\n");
	getchar();
    return 0;
}