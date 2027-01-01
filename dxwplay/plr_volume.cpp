#define  _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>
#include <vorbis/vorbisfile.h>
#include <flac/dr_flac.h>
#include <wav/dr_wav.h>
#include <mp3/dr_mp3.h>
#include "dxwplay.h"

extern track_info *gTracks;
extern drflac* pFlac;
extern drwav* pWav;
extern drmp3 Mp3;
extern OggVorbis_File  plr_vf;

void plr_setvolume(int vol)
{
	log("plr_setvol(%d)\n", vol);

	if (vol < 0) vol = 0;
    if (vol > 100) vol = 100;
    plr_vol = vol;

	switch(gPlayer){
		case MCI_CODEC_MP3: 
		case MCI_CODEC_WAV:
		case MCI_CODEC_CDA:
			{
				char command[MAX_COMMAND+1];
				char retstr[20+1];
				// beware: mci volume ranges 0 to 1000
				sprintf(command, "setaudio mp3 volume to %d", 10 * plr_vol);
				mciSendString(command, retstr, 20, NULL); // set mci volume 
			}
			break;
	}
}

int plr_getvolume(void)
{
	log("plr_getvol: vol=%d\n", plr_vol);
    return plr_vol;
}
