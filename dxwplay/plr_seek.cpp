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

int ogg_seek(int sec)
{
	log("ogg_seek(%d)\n", sec);

	//if(!plr_vf) return 0;

	int len = (int)ov_time_total(&plr_vf, -1);

	if(sec<0) sec=0;
	if(sec > len) sec = len;

	return ov_time_seek(&plr_vf, (double)sec);
}

int mp3_seek(int sec)
{
	log("mp3_seek(%d)\n", sec);
	// to do ...
	return 0;
}

int flc_seek(int sec)
{
	int ret = 0;

	log("flc_seek(%d)\n", sec);

	if(pFlac) {
		drflac_uint64 sampleIndex = sec * pFlac->sampleRate;
		drflac_seek_to_sample(pFlac, sampleIndex);
		ret = sec;
		nTrackFrames = ret * (pFlac->sampleRate * pFlac->channels);
	}
	return ret;
}

int wav_seek(int sec)
{
	int ret = 0;

	log("%wav_seek(%d)\n", sec);

	if(pWav) {
		drwav_uint64 sampleIndex = sec * pWav->sampleRate;
		drwav_seek_to_sample(pWav, sampleIndex);
		ret = sec;
		nTrackFrames = ret * (pWav->sampleRate * pWav->channels);
	}
	return ret;
}

int cda_seek(int sec)
{
	int ret = 0;

	log("cda_seek(%d)\n", sec);

	ret = sec;
	nTrackFrames = sec * CDA_CHANNELS * CDA_BYTESPERSAMPLE;

	return ret;
}

int plr_seek(int sec)
{
	int ret = 0;
	switch(gPlayer){
		case MCI_CODEC_OGGVORBIS:
			ret = ogg_seek(sec);
			break;
		case MCI_CODEC_MP3:
			ret = mp3_seek(sec);
			break;
		case MCI_CODEC_FLAC:
			ret = flc_seek(sec);
			break;
		case MCI_CODEC_WAV:
			ret = wav_seek(sec);
			break;
		case MCI_CODEC_CDA:
			ret = cda_seek(sec);
			break;
	}
	return ret;
}
