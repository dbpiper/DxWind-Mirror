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

static int dat_length(const char *path)
{
	int len;
	FILE *fp = fopen(path, "r");
	if(fp == NULL) return 4; // 4 seconds, as before ...
	fscanf(fp, "%d", &len);
	log("dat_length: path=%s len=%d\n", path, len);
	return len;
}

static int ogg_length(const char *path)
{
    OggVorbis_File  vf;
	if (ov_fopen(path, &vf) != 0) return 0;
    int ret = (int)ov_time_total(&vf, -1);
    ov_clear(&vf);
	log("ogg_length path=%s len=%d\n", path, ret);
    return ret;
}

static int mci_length(const char *path)
{
	char command[MAX_COMMAND+1];
	char retstr[MAX_COMMAND+1];
	int ret = 0;
	sprintf(command, "status %s length", path);
	if(!mciSendString(command, retstr, MAX_COMMAND, NULL)){
		sscanf(retstr, "%d", &ret);
		ret /= 1000; // mSec to Sec
	}
	log("mci_length: path=%s len=%d\n", path, ret);
    return ret;
}

static int flc_length(const char *path)
{
	int ret;
	pFlac = drflac_open_file(path);
	// Failed to open FLAC file
	if (pFlac == NULL) return 0;

	drflac_uint64 length = pFlac->totalSampleCount / (pFlac->channels * pFlac->sampleRate);
	ret = (int)length;

	log("flc_length: path=%s len=%d\n", path, ret);
	log("> samplecount=%d\n", pFlac->totalSampleCount);
	log("> length[sec]=%d\n", length);
	drflac_close(pFlac);
	pFlac = NULL;

    return ret;
}

static int wav_length(const char *path)
{
	int ret;
	pWav = drwav_open_file(path);
	// Failed to open WAV file
	if (pWav == NULL) return 0;
	log("> totalsamplecount=%d\n", pWav->totalSampleCount);
	log("> channels=%d\n", pWav->channels);
	log("> samplerate=%d\n", pWav->sampleRate);
	log("> samplecount=%d\n", pWav->totalSampleCount);

	drwav_uint64 length = pWav->totalSampleCount / (pWav->channels * pWav->sampleRate);
	ret = (int)length;

	log("> length[sec]=%d\n", length);
	log("wav_length: path=%s len=%d\n", path, ret);

	drwav_close(pWav);
	pWav = NULL;
    return ret;
}

static int mp3_length(const char *path)
{
	int ret;
	drmp3_uint64 TotalFrameCount;

	if(!drmp3_init_file(&Mp3, path, NULL)) return 0;

	TotalFrameCount = drmp3_get_frames_and_close(&Mp3);

	log("> channels=%d\n", Mp3.channels);
	log("> samplerate=%d\n", Mp3.sampleRate);
	log("> totalframescount=%d\n", TotalFrameCount);

	//ret = (int)(TotalFrameCount / (Mp3.channels * Mp3.sampleRate));
	ret = (int)(TotalFrameCount / Mp3.sampleRate);

	log("%mp3_length: path=%s len=%d\n", path, ret);

	return ret;
}

int plr_length(const char *path, int codec)
{
	int len;
	switch(codec){
		case MCI_CODEC_DATA:
			len = dat_length(path);
			break;
		case MCI_CODEC_OGGVORBIS:
			len = ogg_length(path);
			break;
		case MCI_CODEC_MP3:
			len = mp3_length(path);
			break;
		case MCI_CODEC_FLAC:
			len = flc_length(path);
			break;
		case MCI_CODEC_WAV:
			len = wav_length(path);
			break;
		//case MCI_CODEC_CDA:
		//	len = cda_length(path);
		//	break;
	}
	return len;
}
