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

static int ogg_tell()
{
	log("ogg_tell\n");
	//if(!plr_vf) return 0;

	int tpos = (int)ov_time_tell(&plr_vf);

	return tpos;
}

static int mp3_tell()
{
	int ret = 0;
	ret = nTrackFrames / Mp3.sampleRate;
	log("mp3_tell -> %d\n", ret);
	return ret;
}

static int flc_tell()
{
	int ret = 0;
	if(pFlac) ret = nTrackFrames / (pFlac->sampleRate * pFlac->channels);
	log("flc_tell -> %d\n", ret);
	return ret;
}

static int wav_tell()
{
	int ret = 0;
	if(pWav) ret = nTrackFrames / (pWav->sampleRate * pWav->channels);
	log("wav_tell -> %d\n", ret);
	return ret;
}

static int cda_tell()
{
	int ret = 0;
	//ret = nTrackFrames / (CDA_SAMPLERATE * CDA_CHANNELS);
	ret = nTrackFrames / (CDA_CHANNELS * CDA_BYTESPERSAMPLE);
	log("cda_tell -> %d\n", ret);
	return ret;
}

int plr_tell()
{
	int ret = 0;
	switch(gPlayer){
		case MCI_CODEC_OGGVORBIS:
			ret = ogg_tell();
			break;
		case MCI_CODEC_MP3:
			ret = mp3_tell();
			break;
		case MCI_CODEC_FLAC:
			ret = flc_tell();
			break;
		case MCI_CODEC_WAV:
			ret = wav_tell();
			break;
		case MCI_CODEC_CDA:
			ret = cda_tell();
			break;
	}
	return ret;
}
