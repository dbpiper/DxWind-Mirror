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

extern drmp3_uint64 drmp3_get_frames_and_close(drmp3 *);

static void waveOutStop()
{
	plr_cnt = 0;
    if (plr_vf.datasource) ov_clear(&plr_vf);
    if (plr_ev){
        CloseHandle(plr_ev);
        plr_ev = NULL;
    }
    if (plr_hwo){
        waveOutReset(plr_hwo);
        int i;
        for (i = 0; i < 3; i++){
            if (plr_buffers[i] && plr_buffers[i]->dwFlags & WHDR_DONE) {
                waveOutUnprepareHeader(plr_hwo, plr_buffers[i], sizeof(WAVEHDR));
                free(plr_buffers[i]->lpData);
                free(plr_buffers[i]);
                plr_buffers[i] = NULL;
            }
        }
        waveOutClose(plr_hwo);
        plr_hwo = NULL;
    }
}

static void ogg_stop()
{
	log("ogg_stop\n");
	waveOutStop();
}

//static void mci_stop()
//{
//	log("%08.8d: mci_stop\n", GetTickCount());
//
//	char retstr[MAX_COMMAND+1];
//	mciSendString("stop mp3", retstr, MAX_COMMAND, NULL);
//	mciSendString("close mp3", retstr, MAX_COMMAND, NULL);
//	gMP3Playing = FALSE;
//	mp3_begin_timer = 0;
//}

static void flc_stop()
{
	log("flc_stop\n");
	
	if(pFlac) {
		drflac_close(pFlac);
		pFlac = NULL;
	}
	nTrackFrames = 0;
	waveOutStop();
}

static void wav_stop()
{
	log("wav_stop\n");
	
	if(pWav) {
		drwav_close(pWav);
		pWav = NULL;
	}
	nTrackFrames = 0;
	waveOutStop();
}

static void mp3_stop()
{
	log("mp3_stop\n");
	nTrackFrames = 0;
	waveOutStop();
}

static void cda_stop()
{
	log("cda_stop\n");
	
	//if(m_hCD) {
	//	CloseHandle(m_hCD);
	//	m_hCD = NULL;
	//}
	nTrackFrames = 0;
	waveOutStop();
}

void plr_stop()
{
	switch(gPlayer){
		case MCI_CODEC_OGGVORBIS:
			ogg_stop();
			break;
		case MCI_CODEC_MP3:
			mp3_stop();
			break;
		case MCI_CODEC_FLAC:
			flc_stop();
			break;
		case MCI_CODEC_WAV:
			wav_stop();
			break;
		case MCI_CODEC_CDA:
			cda_stop();
			break;
	}
}
