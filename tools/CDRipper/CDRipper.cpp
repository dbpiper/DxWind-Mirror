// CDRipper.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"

#include "CAudioCD.h"
#include <stdio.h>

#define MY_CDROM_DRIVE 'X'

void OnAudioCDProgress( ULONG Track, ULONG Percentage, VOID* Param )
{
    printf( "Ripping track nr. %i\n", Track );
    printf( ": Progress at %i%%\n", Percentage );
}

int main( int argc, char *argv[] )
{
    CAudioCD AudioCD;
	char drive;

	printf("CDRipper (c)Michel Helms & Gho 2006-2021\n"
		"\nsyntax: CDRipper [drive letter]\n\n");

	drive = 'D';
	if(argc > 1) drive = argv[1][0];

    if ( ! AudioCD.Open( drive ) )
    {
		printf( "Cannot open %c: cd-drive!\n", drive );
        return 0;
    }

    ULONG TrackCount = AudioCD.GetTrackCount();
    printf( "Track-Count: %i\n", TrackCount );

    for ( ULONG i=0; i<TrackCount; i++ )
    {
		char path[MAX_PATH];

        ULONG Time = AudioCD.GetTrackTime( i );
		BOOL IsAudio = AudioCD.IsAudio( i );
        printf( "Track %i: %i:%.2i; type %s %i bytes of size\n", i+1,
            Time/60, Time%60, 
			AudioCD.IsAudio( i ) ? "audio" : "data ",
			AudioCD.GetTrackSize(i) );

		//printf( "Track %i: Control=%#x Adr=%#x\n", i+1, 
		//	AudioCD.GetTrackControl(i), AudioCD.GetTrackAdr(i) );

		if ( AudioCD.IsAudio( i )) {
			sprintf(path, ".\\Track%02i.wav", i+1);

			if ( ! AudioCD.ExtractTrack( i, path )) 
			printf( "Cannot extract track: err=%i\n", GetLastError() );
		}
	}

    return 0;
}