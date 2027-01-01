/*
* Copyright (c) 2012 Toni Spets <toni.spets@iki.fi>
*
* Permission to use, copy, modify, and distribute this software for any
* purpose with or without fee is hereby granted, provided that the above
* copyright notice and this permission notice appear in all copies.
*
* THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
* WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
* MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
* ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
* WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
* ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
* OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/

/*
* Copyright (c) 2017-2021 gho
*
* Yeah, same for me too!
*/

#define  _CRT_SECURE_NO_WARNINGS

// drflac switches
#define DR_FLAC_IMPLEMENTATION
#define DR_FLAC_NO_CRC

// drwav switches
#define DR_WAV_IMPLEMENTATION
#define DR_MP3_IMPLEMENTATION
#define DR_FLAC_NO_CRC

#include <vorbis/vorbisfile.h>
#include <flac/dr_flac.h>
#include <wav/dr_wav.h>
#include <mp3/dr_mp3.h>
#include <stdio.h>
#include <windows.h>
#include "dxwplay.h"

char sRootPath[MAX_PATH+1];
BOOL bSetPath = FALSE;

LPCSTR plr_version()
{
#ifdef PLAYDEBUG
	return "v1.07.debug";
#else
	return "v1.07";
#endif
}

drflac* pFlac = NULL;
drwav* pWav = NULL;
drmp3 Mp3;

int nTrackFrames; // frames read so far
char *folderSuffix = "";

int *codecs = NULL;
int gPlayer = 0;
BOOL gMP3Playing = FALSE;
DWORD mp3_begin_timer = 0;
DWORD mp3_end_timer = 0;
HANDLE mp3Handler = NULL;
track_info *gTracks;
// for cda play
int TrackAddress = 0;
int nMaxFrames;
HANDLE m_hCD = NULL;
char gCDDrive = ' '; 

WAVEFORMATEX    plr_fmt;
HWAVEOUT        plr_hwo         = NULL;
OggVorbis_File  plr_vf;
HANDLE          plr_ev          = NULL;
int             plr_cnt         = 0;
int             plr_vol         = 100;
WAVEHDR         *plr_buffers[3] = { NULL, NULL, NULL };

drmp3_uint64 drmp3_get_frames_and_close(drmp3* pMP3)
{
    if(pMP3 == NULL) return 0;

    drmp3_uint64 totalFramesRead = 0;
    drmp3_uint64 framesCapacity = 0;
    float* pFrames = NULL;

    float temp[4096];
    for (;;) {
        drmp3_uint64 framesToReadRightNow = DRMP3_COUNTOF(temp) / pMP3->channels;
        drmp3_uint64 framesJustRead = drmp3_read_pcm_frames_f32(pMP3, framesToReadRightNow, temp);
        if (framesJustRead == 0) break;
        totalFramesRead += framesJustRead;
        // If the number of frames we asked for is less that what we actually read it means we've reached the end.
        if (framesJustRead != framesToReadRightNow) break;
    }

    drmp3_uninit(pMP3);
    return totalFramesRead;
}

int plr_setPath(char *path)
{
	bSetPath = TRUE;
	strcpy(sRootPath, path);
	return TRUE;
}

