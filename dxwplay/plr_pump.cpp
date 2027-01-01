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

int ogg_pump()
{
	log("ogg_pump\n");

	if (!plr_vf.datasource)
        return 0;

    int pos = 0;
    int bufsize = plr_fmt.nAvgBytesPerSec / 4; // 250ms (avg at 500ms) should be enough for everyone
    char *buf = (char *)malloc(bufsize);

    while (pos < bufsize) {
        long bytes = ov_read(&plr_vf, buf + pos, bufsize - pos, 0, 2, 1, NULL);

        if (bytes == OV_HOLE) {
            free(buf);
            continue;
        }

        if (bytes == OV_EBADLINK) {
            free(buf);
            return 0;
        }

        if (bytes == OV_EINVAL) {
            free(buf);
            //free(buf);
            return 0;
        }

        if (bytes == 0) {
            free(buf);

            int i, in_queue = 0;
            for (i = 0; i < 3; i++) {
                if (plr_buffers[i] && plr_buffers[i]->dwFlags & WHDR_DONE) {
                    waveOutUnprepareHeader(plr_hwo, plr_buffers[i], sizeof(WAVEHDR));
                    free(plr_buffers[i]->lpData);
                    free(plr_buffers[i]);
                    plr_buffers[i] = NULL;
                }

                if (plr_buffers[i])
                    in_queue++;
            }

            Sleep(100);

			log("ogg in_queue=%d\n", in_queue);
            return !(in_queue == 0);
        }

        pos += bytes;
    }

    // volume control, kinda nasty
	if(plr_vol != 100){ // v2.04.98: skip for 100% volume
		int x, end = pos / 2;
		short *sbuf = (short *)buf;
		for (x = 0; x < end; x++)
			sbuf[x] = (short)(sbuf[x] * (plr_vol / 100.0f));
	}
        
    WAVEHDR *header = (WAVEHDR *)malloc(sizeof(WAVEHDR));
    header->dwBufferLength   = pos;
    header->lpData           = buf;
    header->dwUser           = 0;
    header->dwFlags          = plr_cnt == 0 ? WHDR_BEGINLOOP : 0;
    header->dwLoops          = 0;
    header->lpNext           = NULL;
    header->reserved         = 0;

	log("> dwBufferLength=%d\n", header->dwBufferLength );
	log("> lpData=%x\n", header->lpData );
	log("> dwUser=%x\n", header->dwUser );
	log("> dwFlags=%x\n", header->dwFlags );
	log("> dwLoops=%d\n", header->dwLoops );
	log("> lpNext=%x\n", header->lpNext );
	log("> reserved=%d\n", header->reserved );

    waveOutPrepareHeader(plr_hwo, header, sizeof(WAVEHDR));

    if (plr_cnt > 1) {
        WaitForSingleObject(plr_ev, INFINITE);
    }

    int i, queued = 0;
    for (i = 0; i < 3; i++) {
        if (plr_buffers[i] && plr_buffers[i]->dwFlags & WHDR_DONE) {
            waveOutUnprepareHeader(plr_hwo, plr_buffers[i], sizeof(WAVEHDR));
            free(plr_buffers[i]->lpData);
            free(plr_buffers[i]);
            plr_buffers[i] = NULL;
        }

        if (!queued && plr_buffers[i] == NULL) {
            waveOutWrite(plr_hwo, header, sizeof(WAVEHDR));
            plr_buffers[i] = header;
            queued = 1;
        }
    }

	log("ogg_pump: queued=%d plr_cnt=%d\n", queued, plr_cnt);
    if (!queued) {
        free(header);
        free(buf);
    } 

    plr_cnt++;

    return 1;
}

int flc_pump()
{
	MMRESULT res;
	drflac_uint64 bytes;

	log("flc_pump\n");

	void *buf = NULL;
	int pos;

	if(!pFlac) return 0; // safeguard condition
	
	log("flc_pump: bitsPerSample=%d\n", pFlac->bitsPerSample);
	switch(pFlac->bitsPerSample){
		case 16:
			pos = (size_t)flac_buffers * sizeof(drflac_int16);
			buf = malloc(pos);
			bytes = drflac_read_s16(pFlac, flac_buffers, (drwav_int16 *)buf);
			break;
		case 32:
			pos = (size_t)flac_buffers * sizeof(drflac_int32);
			buf = malloc(pos);
			bytes = drflac_read_s32(pFlac, flac_buffers, (drwav_int32 *)buf);
			break;
		default:
			break;
	}
	nTrackFrames += flac_buffers;

	log("drflac_read_s32 read bytes=%d\n", bytes);

    if (bytes == 0) {
		if(buf) { 
			log("flc_pump: free last buffer\n");
			free(buf);
		}

		int i, in_queue = 0;
		for (i = 0; i < 3; i++) {
			if (plr_buffers[i] && plr_buffers[i]->dwFlags & WHDR_DONE) {
				waveOutUnprepareHeader(plr_hwo, plr_buffers[i], sizeof(WAVEHDR));
				free(plr_buffers[i]->lpData);
				free(plr_buffers[i]);
				plr_buffers[i] = NULL;
			}

			if (plr_buffers[i])
				in_queue++;
		}

		// v2.05.20: fixed flac behavior at end of track causing crash
		log("flac in_queue=%d\n", in_queue);
		if(in_queue == 0) {
			drflac_close(pFlac);
			pFlac = NULL;
		}
        else Sleep(100);
        return !(in_queue == 0);
    }

    // volume control, kinda nasty
	if(plr_vol != 100){ // v2.04.98: skip for 100% volume
		int x, end = pos / 2;
		short *sbuf = (short *)buf;
		for (x = 0; x < end; x++)
			sbuf[x] = (short)(sbuf[x] * (plr_vol / 100.0f));
	}

    WAVEHDR *header = (WAVEHDR *)malloc(sizeof(WAVEHDR));
    header->dwBufferLength   = pos;
    header->lpData           = (LPSTR)buf;
    header->dwUser           = 0;
    header->dwFlags          = plr_cnt == 0 ? WHDR_BEGINLOOP : 0;
    header->dwLoops          = 0;
    header->lpNext           = NULL;
    header->reserved         = 0;

	log("> dwBufferLength=%d\n", header->dwBufferLength );
	log("> lpData=%x\n", header->lpData );
	log("> dwUser=%x\n", header->dwUser );
	log("> dwFlags=%x\n", header->dwFlags );
	log("> dwLoops=%d\n", header->dwLoops );
	log("> lpNext=%x\n", header->lpNext );
	log("> reserved=%d\n", header->reserved );

	if(res=waveOutPrepareHeader(plr_hwo, header, sizeof(WAVEHDR))){
		log("flc_pump: waveOutPrepareHeader error %d\n", res);
		return 0;
	}

    if (plr_cnt > 1) {
        WaitForSingleObject(plr_ev, INFINITE);
    }

    int i, queued = 0;
    for (i = 0; i < 3; i++) {
        if (plr_buffers[i] && plr_buffers[i]->dwFlags & WHDR_DONE) {
			if(res=waveOutUnprepareHeader(plr_hwo, plr_buffers[i], sizeof(WAVEHDR))){
				log("flc_pump: waveOutUnprepareHeader error %d\n", res);
				return 0;
			}
            free(plr_buffers[i]->lpData);
            free(plr_buffers[i]);
            plr_buffers[i] = NULL;
        }

        if (!queued && plr_buffers[i] == NULL) {
#ifdef PLAYDEBUG
            if(res=waveOutWrite(plr_hwo, header, sizeof(WAVEHDR)))
				log("flc_pump: waveOutWrite error %d\n", res);
			else
				log("flc_pump: waveOutWrite buffer=%d ok\n", i);
#else
			waveOutWrite(plr_hwo, header, sizeof(WAVEHDR));
#endif // PLAYDEBUG
			plr_buffers[i] = header;
            queued = 1;
        }
    }

	log("flc_pump: queued=%d plr_cnt=%d\n", queued, plr_cnt);
	if (!queued) {
        free(header);
        free(buf);
    }

    plr_cnt++;

    return 1;
}

int wav_pump()
{
	MMRESULT res;
	drwav_uint64 bytes;

	log("wav_pump\n");

	void *buf;
	int pos;

	bytes = 0;
	buf = NULL;
	if(pWav) { // safeguard condition
		log("wav_pump: bitsPerSample=%d\n", pWav->bitsPerSample);
		switch(pWav->bitsPerSample){
			case 16:
				pos = (size_t)wav_buffers * sizeof(drwav_int16);
				buf = malloc(pos);
				bytes = drwav_read_s16(pWav, wav_buffers, (drwav_int16 *)buf);
				break;
			case 32:
				pos = (size_t)wav_buffers * sizeof(drwav_int32);
				buf = malloc(pos);
				bytes = drwav_read_s32(pWav, wav_buffers, (drwav_int32 *)buf);
				break;
			default:
				break;
		}
		nTrackFrames += (int)bytes;
	}

	log("drwav_read_s32 read bytes=%d trackframes=%d\n", bytes, nTrackFrames);

    if (bytes == 0) {
		if(buf) free(buf);

		int i, in_queue = 0;
		for (i = 0; i < 3; i++) {
			if (plr_buffers[i] && plr_buffers[i]->dwFlags & WHDR_DONE) {
				waveOutUnprepareHeader(plr_hwo, plr_buffers[i], sizeof(WAVEHDR));
				free(plr_buffers[i]->lpData);
				free(plr_buffers[i]);
				plr_buffers[i] = NULL;
			}

			if (plr_buffers[i])
				in_queue++;
		}

		log("wav in_queue=%d\n", in_queue);
		// v1.01: replicated fix for flac format here
		if(in_queue == 0) {
			drwav_close(pWav);
			pWav = NULL;
		}
        else Sleep(200);
        return !(in_queue == 0);
    }

    // volume control, kinda nasty
	if(plr_vol != 100){ // v2.04.98: skip for 100% volume
		int x, end = pos / 2;
		short *sbuf = (short *)buf;
		for (x = 0; x < end; x++)
			sbuf[x] = (short)(sbuf[x] * (plr_vol / 100.0f));
	}

    WAVEHDR *header = (WAVEHDR *)malloc(sizeof(WAVEHDR));
    header->dwBufferLength   = pos;
    header->lpData           = (LPSTR)buf;
    header->dwUser           = 0;
    header->dwFlags          = plr_cnt == 0 ? WHDR_BEGINLOOP : 0;
    header->dwLoops          = 0;
    header->lpNext           = NULL;
    header->reserved         = 0;

	log("> dwBufferLength=%d\n", header->dwBufferLength );
	log("> lpData=%x\n", header->lpData );
	log("> dwUser=%x\n", header->dwUser );
	log("> dwFlags=%x\n", header->dwFlags );
	log("> dwLoops=%d\n", header->dwLoops );
	log("> lpNext=%x\n", header->lpNext );
	log("> reserved=%d\n", header->reserved );

	if(res=waveOutPrepareHeader(plr_hwo, header, sizeof(WAVEHDR))){
		log("wav_pump: waveOutPrepareHeader error %d\n", res);
		return 0;
	}

    if (plr_cnt > 1) {
        WaitForSingleObject(plr_ev, INFINITE);
    }

    int i, queued = 0;
    for (i = 0; i < 3; i++) {
        if (plr_buffers[i] && plr_buffers[i]->dwFlags & WHDR_DONE) {
			if(res=waveOutUnprepareHeader(plr_hwo, plr_buffers[i], sizeof(WAVEHDR))){
				log("wav_pump: waveOutUnprepareHeader error %d\n", res);
				return 0;
			}
            free(plr_buffers[i]->lpData);
            free(plr_buffers[i]);
            plr_buffers[i] = NULL;
        }

        if (!queued && plr_buffers[i] == NULL) {
#ifdef PLAYDEBUG
            if(res=waveOutWrite(plr_hwo, header, sizeof(WAVEHDR)))
				log("wav_pump: waveOutWrite error %d\n", res);
			else
				log("wav_pump: waveOutWrite buffer=%d ok\n", i);
#else
			waveOutWrite(plr_hwo, header, sizeof(WAVEHDR));
#endif // PLAYDEBUG
			plr_buffers[i] = header;
            queued = 1;
        }
    }

	log("wav_pump: queued=%d plr_cnt=%d\n", queued, plr_cnt);
	if (!queued) {
        free(header);
        free(buf);
    }

    plr_cnt++;

    return 1;
}

int mp3_pump()
{
	MMRESULT res;
	drmp3_uint64 nFramesRead;

	log("mp3_pump\n");

	float *buf = (float *)malloc(mp3_frames2read * Mp3.channels * sizeof(float));
    nFramesRead = drmp3_read_pcm_frames_f32(&Mp3, mp3_frames2read, buf);
	nTrackFrames += (int)nFramesRead;
	log("drmp3_read_s32 read frames=%d\n", nFramesRead);

    if (nFramesRead == 0) {
		int i, in_queue = 0;
		for (i = 0; i < 3; i++) {
			if (plr_buffers[i] && plr_buffers[i]->dwFlags & WHDR_DONE) {
				waveOutUnprepareHeader(plr_hwo, plr_buffers[i], sizeof(WAVEHDR));
				free(plr_buffers[i]->lpData);
				free(plr_buffers[i]);
				plr_buffers[i] = NULL;
			}

			if (plr_buffers[i])
				in_queue++;
		}

		drmp3_free(&Mp3, NULL);
        Sleep(100);
		log("mp3 in_queue=%d\n", in_queue);
        return !(in_queue == 0);
    }

	drmp3_int16 *bufs = (drmp3_int16 *)malloc(mp3_frames2read * Mp3.channels * sizeof(SHORT));
	drmp3dec_f32_to_s16(buf, bufs, (int)nFramesRead * Mp3.channels);
	free(buf);

	// volume control, kinda nasty
	if(plr_vol < 100){ // v2.04.98: skip for 99-100% volume
		int x;
		drmp3_uint64 end = nFramesRead * Mp3.channels;
		for (x = 0; x < end; x++)
			bufs[x] = (short)(bufs[x] * (plr_vol / 100.0f));
	}

    WAVEHDR *header = (WAVEHDR *)malloc(sizeof(WAVEHDR));
	header->dwBufferLength   = mp3_frames2read * Mp3.channels * sizeof(SHORT);
    header->lpData           = (LPSTR)bufs;
    header->dwUser           = 0;
    header->dwFlags          = plr_cnt == 0 ? WHDR_BEGINLOOP : 0;
    header->dwLoops          = 0;
    header->lpNext           = NULL;
    header->reserved         = 0;

	log("> dwBufferLength=%d\n", header->dwBufferLength );
	log("> lpData=%x\n", header->lpData );
	log("> dwUser=%x\n", header->dwUser );
	log("> dwFlags=%x\n", header->dwFlags );
	log("> dwLoops=%d\n", header->dwLoops );
	log("> lpNext=%x\n", header->lpNext );
	log("> reserved=%d\n", header->reserved );

	if(res=waveOutPrepareHeader(plr_hwo, header, sizeof(WAVEHDR))){
		log("mp3_pump waveOutPrepareHeader error %d\n", res);
		free(bufs);
		return 0;
	}

    if (plr_cnt > 1) {
        WaitForSingleObject(plr_ev, INFINITE);
    }

    int i, queued = 0;
    for (i = 0; i < 3; i++) {
        if (plr_buffers[i] && plr_buffers[i]->dwFlags & WHDR_DONE) {
			if(res=waveOutUnprepareHeader(plr_hwo, plr_buffers[i], sizeof(WAVEHDR))){
				log("mp3_pump waveOutUnprepareHeader error %d\n", res);
				return 0;
			}
            free(plr_buffers[i]->lpData);
            free(plr_buffers[i]);
            plr_buffers[i] = NULL;
        }

        if (!queued && plr_buffers[i] == NULL) {
#ifdef PLAYDEBUG
            if(res=waveOutWrite(plr_hwo, header, sizeof(WAVEHDR)))
				log("mp3_pump: waveOutWrite error %d\n", res);
			else
				log("mp3_pump: waveOutWrite buffer=%d ok\n", i);
#else
			waveOutWrite(plr_hwo, header, sizeof(WAVEHDR));
#endif // PLAYDEBUG
			plr_buffers[i] = header;
            queued = 1;
        }
    }

	log("mp3_pump: queued=%d plr_cnt=%d\n", queued, plr_cnt);
	if (!queued) {
        free(header);
    }

    plr_cnt++;

    return 1;
}

int cda_pump()
{
	MMRESULT res;

	log("cda_pump\n", GetTickCount());

	void *buf;
	int pos;

	DWORD BytesRead;

	pos = SECTORS_AT_READ*RAW_SECTOR_SIZE;
	buf = malloc(pos);

	RAW_READ_INFO Info;
	Info.TrackMode = CDDA;
	Info.SectorCount = SECTORS_AT_READ;

	if(m_hCD == NULL) {
		log("ASSERT: m_hCD == NULL\n");
		return FALSE;
	}
	int CurrentOffset = TrackAddress + nTrackFrames*SECTORS_AT_READ;
	Info.DiskOffset.QuadPart = (TrackAddress + nTrackFrames*SECTORS_AT_READ) * CD_SECTOR_SIZE;
	log("cda_pump: Info {TrackMode=%d SectorCount=%d DiskOffset=%#lx}\n",
		Info.TrackMode,
		Info.SectorCount,
		Info.DiskOffset.QuadPart);

	if ( 0 == DeviceIoControl( m_hCD, IOCTL_CDROM_RAW_READ, &Info, sizeof(Info), buf, SECTORS_AT_READ*RAW_SECTOR_SIZE, &BytesRead, NULL ) )
	{
		log("DeviceIoControl IOCTL_CDROM_RAW_READ err=%d\n", GetLastError());
		free(buf);
		return FALSE;
	}

	nTrackFrames++;

	log("ioctl read bytes=%d trackframes=%d\n", BytesRead, nTrackFrames);

    //if (bytes == 0) {
    if (nTrackFrames >= nMaxFrames) {
		if(buf) free(buf);

		int i, in_queue = 0;
		for (i = 0; i < 3; i++) {
			if (plr_buffers[i] && plr_buffers[i]->dwFlags & WHDR_DONE) {
				waveOutUnprepareHeader(plr_hwo, plr_buffers[i], sizeof(WAVEHDR));
				free(plr_buffers[i]->lpData);
				free(plr_buffers[i]);
				plr_buffers[i] = NULL;
			}

			if (plr_buffers[i])
				in_queue++;
		}

		log("cda in_queue=%d\n", in_queue);
		if(in_queue) Sleep(200);
        return !(in_queue == 0);
    }

    // volume control, kinda nasty
	if(plr_vol != 100){ // v2.04.98: skip for 100% volume
		int x, end = pos / 2;
		short *sbuf = (short *)buf;
		for (x = 0; x < end; x++)
			sbuf[x] = (short)(sbuf[x] * (plr_vol / 100.0f));
	}

    WAVEHDR *header = (WAVEHDR *)malloc(sizeof(WAVEHDR));
    header->dwBufferLength   = pos;
    header->lpData           = (LPSTR)buf;
    header->dwUser           = 0;
    header->dwFlags          = plr_cnt == 0 ? WHDR_BEGINLOOP : 0;
    header->dwLoops          = 0;
    header->lpNext           = NULL;
    header->reserved         = 0;

	log("> dwBufferLength=%d\n", header->dwBufferLength );
	log("> lpData=%x\n", header->lpData );
	log("> dwUser=%x\n", header->dwUser );
	log("> dwFlags=%x\n", header->dwFlags );
	log("> dwLoops=%d\n", header->dwLoops );
	log("> lpNext=%x\n", header->lpNext );
	log("> reserved=%d\n", header->reserved );

	if(res=waveOutPrepareHeader(plr_hwo, header, sizeof(WAVEHDR))){
		log("cda_pump: waveOutPrepareHeader error %d\n", res);
		return 0;
	}

    if (plr_cnt > 1) {
        WaitForSingleObject(plr_ev, INFINITE);
    }

    int i, queued = 0;
    for (i = 0; i < 3; i++) {
        if (plr_buffers[i] && plr_buffers[i]->dwFlags & WHDR_DONE) {
			if(res=waveOutUnprepareHeader(plr_hwo, plr_buffers[i], sizeof(WAVEHDR))){
				log("cda_pump: waveOutUnprepareHeader error %d\n", res);
				return 0;
			}
            free(plr_buffers[i]->lpData);
            free(plr_buffers[i]);
            plr_buffers[i] = NULL;
        }

        if (!queued && plr_buffers[i] == NULL) {
#ifdef PLAYDEBUG
            if(res=waveOutWrite(plr_hwo, header, sizeof(WAVEHDR)))
				log("cda_pump: waveOutWrite error %d\n", res);
			else
				log("cda_pump: waveOutWrite buffer=%d ok\n", i);
#else
			waveOutWrite(plr_hwo, header, sizeof(WAVEHDR));
#endif // PLAYDEBUG
			plr_buffers[i] = header;
            queued = 1;
        }
    }

	log("cda_pump: queued=%d plr_cnt=%d\n", queued, plr_cnt);
	if (!queued) {
        free(header);
        free(buf);
    }

    plr_cnt++;

    return 1;
}

int plr_pump()
{
	int ret = 1;
	switch(gPlayer){
		case MCI_CODEC_OGGVORBIS:
			ret = ogg_pump();
			break;
		case MCI_CODEC_MP3:
			ret = mp3_pump();
			break;
		case MCI_CODEC_FLAC:
			ret = flc_pump();
			break;
		case MCI_CODEC_WAV:
			ret = wav_pump();
			break;
		case MCI_CODEC_CDA:
			ret = cda_pump();
			break;
	}
	return ret;
}
