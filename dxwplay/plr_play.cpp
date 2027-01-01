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

static int ogg_play(const char *path)
{
	log("ogg_play(%s)\n", path);

    if (ov_fopen(path, &plr_vf) != 0)
        return 0;

    vorbis_info *vi = ov_info(&plr_vf, -1);

    if (!vi) {
        ov_clear(&plr_vf);
        return 0;
    }

    plr_fmt.wFormatTag      = WAVE_FORMAT_PCM;
    plr_fmt.nChannels       = vi->channels;
    plr_fmt.nSamplesPerSec  = vi->rate;
    plr_fmt.wBitsPerSample  = 16;
    plr_fmt.nBlockAlign     = plr_fmt.nChannels * (plr_fmt.wBitsPerSample / 8);
    plr_fmt.nAvgBytesPerSec = plr_fmt.nBlockAlign * plr_fmt.nSamplesPerSec;
    plr_fmt.cbSize          = 0;

	log("> wFormatTag=%d\n", plr_fmt.wFormatTag);
	log("> nChannels=%d\n", plr_fmt.nChannels);
	log("> nSamplesPerSec=%d\n", plr_fmt.nSamplesPerSec);
	log("> wBitsPerSample=%d\n", plr_fmt.wBitsPerSample);
	log("> nBlockAlign=%d\n", plr_fmt.nBlockAlign);
	log("> nAvgBytesPerSec=%d\n", plr_fmt.nAvgBytesPerSec);
	log("> cbSize=%d\n", plr_fmt.cbSize);

	plr_ev = CreateEvent(NULL, 0, 1, NULL);

    return 1;
}

static int flc_play(const char *path)
{
	log("flc_play(%s)\n", path);

	nTrackFrames = 0;

	pFlac = drflac_open_file(path);
    if (pFlac == NULL) {
        // Failed to open FLAC file
		return 0;
    }

	// beware: dr_flac always produces 32 bit samples no matter what the original encoding might be!
	plr_fmt.wFormatTag      = WAVE_FORMAT_PCM;
	plr_fmt.nChannels       = pFlac->channels;
	plr_fmt.nSamplesPerSec  = pFlac->sampleRate;
	//plr_fmt.wBitsPerSample  = 32; // always 32!
	plr_fmt.wBitsPerSample  = pFlac->bitsPerSample; 
	//plr_fmt.nBlockAlign     = pFlac->channels * (32 / 8); // always 32!
	plr_fmt.nBlockAlign     = pFlac->channels * (pFlac->bitsPerSample / 8);
	plr_fmt.nAvgBytesPerSec = (pFlac->bitsPerSample / 8) * pFlac->sampleRate;
	plr_fmt.cbSize          = 0;

	drflac_uint64 length = pFlac->totalSampleCount / (pFlac->channels * pFlac->sampleRate);
	log("> samplecount=%d\n", pFlac->totalSampleCount);
	log("> length[sec]=%d\n", length);
	log("> wFormatTag=%d\n", plr_fmt.wFormatTag);
	log("> nChannels=%d\n", plr_fmt.nChannels);
	log("> nSamplesPerSec=%d\n", plr_fmt.nSamplesPerSec);
	log("> wBitsPerSample=%d\n", plr_fmt.wBitsPerSample);
	log("> nBlockAlign=%d\n", plr_fmt.nBlockAlign);
	log("> nAvgBytesPerSec=%d\n", plr_fmt.nAvgBytesPerSec);
	log("> cbSize=%d\n", plr_fmt.cbSize);

    return 1;
}

static int wav_play(const char *path)
{
	log("wav_play(%s)\n", path);

	nTrackFrames = 0;

	pWav = drwav_open_file(path);
	// Failed to open FLAC file
    if (pWav == NULL) return 0;

	// beware: dr_flac always produces 32 bit samples no matter what the original encoding might be!
	plr_fmt.wFormatTag      = WAVE_FORMAT_PCM;
	plr_fmt.nChannels       = pWav->channels;
	plr_fmt.nSamplesPerSec  = pWav->sampleRate;
	//plr_fmt.wBitsPerSample  = 32; // always 32!
	plr_fmt.wBitsPerSample  = pWav->bitsPerSample;
	//plr_fmt.nBlockAlign     = pWav->channels * (32 / 8); // always 32!
	plr_fmt.nBlockAlign     = pWav->channels * (pWav->bitsPerSample / 8); 
	plr_fmt.nAvgBytesPerSec = (pWav->bitsPerSample / 8) * pWav->sampleRate;
	plr_fmt.cbSize          = 0;

	log("> samplecount=%d\n", pWav->totalSampleCount);
	log("> length[sec]=%d\n", pWav->totalSampleCount / (pWav->channels * pWav->sampleRate));

	log("> wFormatTag=%d\n", plr_fmt.wFormatTag);
	log("> nChannels=%d\n", plr_fmt.nChannels);
	log("> nSamplesPerSec=%d\n", plr_fmt.nSamplesPerSec);
	log("> wBitsPerSample=%d\n", plr_fmt.wBitsPerSample);
	log("> nBlockAlign=%d\n", plr_fmt.nBlockAlign);
	log("> nAvgBytesPerSec=%d\n", plr_fmt.nAvgBytesPerSec);
	log("> cbSize=%d\n", plr_fmt.cbSize);

    return 1;
}

static int mp3_play(const char *path)
{
	log("mp3_play(%s)\n", path);

	nTrackFrames = 0;

	if(!drmp3_init_file(&Mp3, path, NULL)) return 0;
	log("> channels=%d\n", Mp3.channels);
	log("> samplerate=%d\n", Mp3.sampleRate);
	log("> dataConsumed=%d\n", Mp3.dataConsumed);
	log("> dataSize=%d\n", Mp3.dataSize);
	log("> dataCapacity=%d\n", Mp3.dataCapacity);
	log("> sizeof(float)=%d\n", sizeof(float));

	// beware: dr_flac always produces 16 bit (SHORT) mp3 PCM samples
	plr_fmt.wFormatTag      = WAVE_FORMAT_PCM;
	plr_fmt.nChannels       = Mp3.channels;
	plr_fmt.nSamplesPerSec  = Mp3.sampleRate;
	plr_fmt.wBitsPerSample  = 8 * sizeof(SHORT); 
	plr_fmt.nBlockAlign     = sizeof(SHORT) * Mp3.channels; 
	plr_fmt.nAvgBytesPerSec = plr_fmt.nBlockAlign * plr_fmt.nSamplesPerSec;
	plr_fmt.cbSize          = 0;

	log("> wFormatTag=%d\n", plr_fmt.wFormatTag);
	log("> nChannels=%d\n", plr_fmt.nChannels);
	log("> nSamplesPerSec=%d\n", plr_fmt.nSamplesPerSec);
	log("> wBitsPerSample=%d\n", plr_fmt.wBitsPerSample);
	log("> nBlockAlign=%d\n", plr_fmt.nBlockAlign);
	log("> nAvgBytesPerSec=%d\n", plr_fmt.nAvgBytesPerSec);
	log("> cbSize=%d\n", plr_fmt.cbSize);

    return 1;
}

static int cda_play(char drive, int track)
{
	log("cda_play(disk=\"%c:\" track=%d)\n", drive, track);

	nTrackFrames = 0;

	// beware: dr_flac always produces 32 bit samples no matter what the original encoding might be!
	plr_fmt.wFormatTag      = WAVE_FORMAT_PCM;
	plr_fmt.nChannels       = 2;
	plr_fmt.nSamplesPerSec  = 44100;
	plr_fmt.wBitsPerSample  = 16; // always 16?
	plr_fmt.nBlockAlign     = plr_fmt.nChannels * (plr_fmt.wBitsPerSample / 8); 
	plr_fmt.nAvgBytesPerSec = (plr_fmt.wBitsPerSample / 8) * plr_fmt.nSamplesPerSec;
	plr_fmt.cbSize          = 0;

	log("> wFormatTag=%d\n", plr_fmt.wFormatTag);
	log("> nChannels=%d\n", plr_fmt.nChannels);
	log("> nSamplesPerSec=%d\n", plr_fmt.nSamplesPerSec);
	log("> wBitsPerSample=%d\n", plr_fmt.wBitsPerSample);
	log("> nBlockAlign=%d\n", plr_fmt.nBlockAlign);
	log("> nAvgBytesPerSec=%d\n", plr_fmt.nAvgBytesPerSec);
	log("> cbSize=%d\n", plr_fmt.cbSize);

	TrackAddress = gTracks[track].position * CD_BLOCKS_PER_SECOND;
	nMaxFrames = gTracks[track].length * (CDA_CHANNELS * CDA_BYTESPERSAMPLE);

	return 1;
}

int plr_play(int track)
{
	int ret = 1;
	char path[MAX_PATH];
	plr_stop();
	gPlayer = codecs[track];
	switch(gPlayer){
		case MCI_CODEC_OGGVORBIS:
			sprintf(path, "%s\\Music%s\\Track%02d.ogg", sRootPath, folderSuffix, track);
			ret = ogg_play(path);
			break;
		case MCI_CODEC_MP3:
			sprintf(path, "%s\\Music%s\\Track%02d.mp3", sRootPath, folderSuffix, track);
			ret = mp3_play(path);
			break;
		case MCI_CODEC_WAV:
			sprintf(path, "%s\\Music%s\\Track%02d.wav", sRootPath, folderSuffix, track);
			ret = wav_play(path);
			break;
		case MCI_CODEC_FLAC:
			sprintf(path, "%s\\Music%s\\Track%02d.flac", sRootPath, folderSuffix, track);
			ret = flc_play(path);
			break;
		case MCI_CODEC_CDA:
			ret = cda_play(gCDDrive, track);
			break;
	}
	if(!ret) return ret;

	plr_ev = CreateEvent(NULL, 0, 1, NULL);

    if ((ret=waveOutOpen(&plr_hwo, WAVE_MAPPER, &plr_fmt, (DWORD_PTR)plr_ev, 0, CALLBACK_EVENT)) != MMSYSERR_NOERROR){
		log("plr_play: waveOutOpen WAVE_MAPPER error=%d\n", ret);
#ifdef TRYHARDER
		UINT ndev = waveOutGetNumDevs();
		if(ndev == 0) {
			log("plr_play: waveOutGetNumDevs=%d\n", ndev);
			return 0;
		}
		ret=waveOutOpen(&plr_hwo, ndev-1, &plr_fmt, (DWORD_PTR)plr_ev, 0, CALLBACK_EVENT);
		if(ret != MMSYSERR_NOERROR){
			log("plr_play: waveOutOpen ndev=%d error=%d\n", ndev, ret);
			return 0;
		}
#else
		return 0;
#endif
    }

    return 1;
}