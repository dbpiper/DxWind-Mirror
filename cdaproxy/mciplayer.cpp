// =========================================================================== //
// ===                          CD audio emulation                         === //
// =========================================================================== //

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
* Copyright (c) 2017-2022 gho
*
* Yeah, same for me too!
*/

#define _CRT_SECURE_NO_WARNINGS 
#define _CRT_NON_CONFORMING_SWPRINTFS

#include "mciplayer.h"
#include "mciproxy.h"
#include <stdio.h>

struct play_info info = { 0, 0, 0, 0 };

mciEmuDescriptor mciEmu;
struct track_info tracks[MAX_TRACKS];

typedef int (*plr_pump_type)(void);
typedef void (*plr_stop_type)(void);
typedef int (*plr_play_type)(int);
typedef void (*plr_setvolume_type)(int);
typedef int (*plr_getvolume_type)(void);
typedef int (*plr_seek_type)(int);
typedef int (*plr_tell_type)(void);
typedef int (*plr_load_type)(track_info *, int);
typedef int (*plr_SetPath_type)(char *);

int (*pplr_pump)(void) = NULL; // initialized to NULL as a bool to make the initial player loading
void (*pplr_stop)(void);
int (*pplr_play)(int);
void (*pplr_setvolume)(int);
int (*pplr_getvolume)(void) = NULL; // initialized to NULL to know if properly initialized or not
int (*pplr_seek)(int);
int (*pplr_tell)(void);
int (*pplr_load)(track_info *, int);
int (*pplr_setPath)(char *);

int player_init()
{
    unsigned int position = 0;
	int volume;

	memset(&mciEmu, 0, sizeof(mciEmu));
	mciEmu.dwFirstTrack = 0;
	mciEmu.dwLastTrack = 0;
	//mciEmu.dwSeekedTrack = 0;
	mciEmu.dwTargetTrack = 0;
	mciEmu.playing = 0;
	mciEmu.paused = 0;
	mciEmu.dooropened = 0;
	// v2.05.86 fix: initial state is begin of track#1 in any case
	mciEmu.dwCurrentTrack = TTMMSS_ENCODE(1, 0, 0); // begin of track #1
	mciEmu.dwSeekedTrack = TTMMSS_ENCODE(1, 0, 0); // begin of track #1

	// v2.04.97: strange, but ... true? 
	// The default time format is MCI_FORMAT_MSF after a mciSendString("open cdaudio") call,
	// but it is MCI_FORMAT_TMSF after a mciSendCommand(MCI_OPEN) call.
	mciEmu.dwTimeFormat = MCI_FORMAT_UNDEFINED; // v2.04.97: strange, but ... 

	dprintf("winmm proxy (c)gho 2021-2023 v2.05.99\n");
	dprintf("dxwplay: searching tracks...\n");

    memset(tracks, 0, sizeof tracks);

	HINSTANCE hplay;

	hplay = LoadLibrary("dxwplay.dll");

	if(!hplay) {
		OutTrace("dxwplay: error loading audio CD emulator\n");
		return 0;
	}
	pplr_load =	(plr_load_type)GetProcAddress(hplay, "plr_load");
	pplr_pump =	(plr_pump_type)GetProcAddress(hplay, "plr_pump");
	pplr_stop =	(plr_stop_type)GetProcAddress(hplay, "plr_stop");
	pplr_play =	(plr_play_type)GetProcAddress(hplay, "plr_play");
	pplr_setvolume =(plr_setvolume_type)GetProcAddress(hplay, "plr_setvolume");
	pplr_getvolume =(plr_getvolume_type)GetProcAddress(hplay, "plr_getvolume");
	pplr_seek =(plr_seek_type)GetProcAddress(hplay, "plr_seek");
	pplr_tell =(plr_tell_type)GetProcAddress(hplay, "plr_tell");
	pplr_setPath = (plr_SetPath_type)GetProcAddress(hplay, "plr_setPath");

	// pplr_setPath, pplr_seek & pplr_tell: we can survive without ....
	if(!(pplr_load && pplr_pump && pplr_stop && pplr_play && pplr_setvolume && pplr_getvolume)) {
		OutTrace("dxwplay: error getting player audio CD functions\n");
		return 0;
	}

	char musicPath[MAX_PATH+1];
	GetPrivateProfileString(gWinmmRoom, "musicpath", "", musicPath, MAX_PATH, gIniPath);
	if(strlen(musicPath))(*pplr_setPath)(musicPath);

	mciEmu.dwNumTracks = (*pplr_load)(tracks, MAX_TRACKS);
	OutTrace("dxwplay: found %d tracks\n", mciEmu.dwNumTracks);
    for (DWORD i = 1; i <= mciEmu.dwNumTracks; i++) {
		if(tracks[i].type == MCI_AUDIO_TRACK) {
			if (mciEmu.dwFirstTrack == 0) mciEmu.dwFirstTrack = TTMMSS_ENCODE(i, 0, 0);	
			if (mciEmu.dwSeekedTrack == 0) mciEmu.dwSeekedTrack = mciEmu.dwFirstTrack;
			mciEmu.dwLastTrack = TTMMSS_ENCODE(i, tracks[i].length / 60, tracks[i].length % 60);
			mciEmu.dwTargetTrack = mciEmu.dwLastTrack;
		}
	}

    for (DWORD i = 1; i <= mciEmu.dwNumTracks; i++) {
		dprintf("Track %02d: [%c] %02d:%02d (%04d sec) @ %d sec\n", 
			i, 
			(tracks[i].type == MCI_AUDIO_TRACK) ? 'A' : 'D', tracks[i].length / 60, 
			tracks[i].length % 60, 
			tracks[i].length,
			tracks[i].position);
	}

    dprintf("Emulating total of %d CD tracks. First=%02d.%02d.%02d Last=%02d.%02d.%02d\n", 
		mciEmu.dwNumTracks, 
		mciEmu.dwFirstTrack>>16, (mciEmu.dwFirstTrack>>8)&0xFF, mciEmu.dwFirstTrack&0xFF,
		mciEmu.dwLastTrack>>16,  (mciEmu.dwLastTrack>>8)&0xFF,  mciEmu.dwLastTrack&0xFF);

	volume = GetPrivateProfileInt(gWinmmRoom, "volume", 100, gIniPath);
	(*pplr_setvolume)(volume);

	return mciEmu.dwNumTracks;
}

void player_end()
{
	DWORD vol;
	char sVolume[20];
	if(!pplr_getvolume) return; // v2.05.60 test pplr_getvolume to avoid crash
	vol = (*pplr_getvolume)();
	dprintf("Saving volume level=%d\n", vol);
	sprintf(sVolume, "%d", vol);
	WritePrivateProfileString(gWinmmRoom, "volume", sVolume, gIniPath);
}

#define LOOP_TRACKER dprintf("DEBUG@%d: first=%x play=%x pause=%x last=%x mciEmu.dwCurrentTrack=%x update=%x\n", __LINE__, mciEmu.playing, mciEmu.paused, first, last, mciEmu.dwCurrentTrack, mciEmu.bUpdateTrack)

static void player_play()
{
	// v2.05.77 fix: replaced dwSeekedTrack with dwCurrentTrack
	// fixes play resume 
	int offset;
	int trackNo;
	trackNo = TTMMSS_TRACKNO(mciEmu.dwCurrentTrack);
	offset = TTMMSS_OFFSET(mciEmu.dwCurrentTrack);
	dprintf("mciplayer: dwCurrentTrack=%#x {Track=%02d Offset=%02d:%02d}\n", mciEmu.dwCurrentTrack, trackNo, offset / 60, offset % 60);
	mciEmu.playing = (*pplr_play)(trackNo);
	if(pplr_seek && offset) pplr_seek(offset);
}

int player_main()
{
    DWORD first;
    DWORD last;
	DWORD begin_timer, elapsed_timer;
	BOOL repeat;

	repeat = GetPrivateProfileInt(gWinmmRoom, "repeat", 0, gIniPath);

	dprintf("Begin of player thread\n");
    while (1) {
		if(!mciEmu.playing) {
			Sleep(100); // not too big, it could emulate hardware inertia ...
			continue;
		}

		//set track info
        if (mciEmu.bUpdateTrack) {
			int track;
			int offset;
            first = info.first;
            last = info.last;
            mciEmu.dwCurrentTrack = first;
            mciEmu.bUpdateTrack = 0;
			track = TTMMSS_TRACKNO(mciEmu.dwCurrentTrack);
			offset = TTMMSS_OFFSET(mciEmu.dwCurrentTrack);
			if(pplr_seek && offset) pplr_seek(offset);
			elapsed_timer = 1000 * offset;
			dprintf("seeking to track=%d offset=%d\n", track, offset);
        }

        //stop if at end of 'playlist'
        //note "last" track is NON-inclusive
		if (mciEmu.dwCurrentTrack >= last){
			dprintf("Reached last track: %02d\n", TTMMSS_TRACKNO(mciEmu.dwCurrentTrack));
			if(repeat) {
				// replay tracks from beginning
				mciEmu.dwCurrentTrack = first;
				player_play();
			}
			else {
				mciEmu.playing = 0; 
				if (info.play_callback){
					LRESULT lres;
					// v2.05.78: never clear info.play_callback AFTER the message shipment 
					// because you could clear a new callback specification. 
					// Fixes "Frogger 2 Swampy's revenge" interrupted track repetition.
					HWND hwnd = (HWND)info.play_callback;
					info.play_callback = NULL;
					dprintf("Sending MM_MCINOTIFY MCI_NOTIFY_SUCCESSFUL message on EOT devid=%#x hwnd=%#x\n", 
						mciEmu.dwDevID, hwnd);
					lres = SendMessageA(hwnd, MM_MCINOTIFY, MCI_NOTIFY_SUCCESSFUL, mciEmu.dwDevID);
					dprintf("Sent MM_MCINOTIFY MCI_NOTIFY_SUCCESSFUL message: hwnd=%#x, res=%#x\n", hwnd, lres);
					continue;
				}
			}
		}
		else {
			// play mciEmu.dwCurrentTrack song
			player_play();
		}

		begin_timer = GetTickCount() - (1000 * TTMMSS_OFFSET(mciEmu.dwCurrentTrack));
        while (1) {
            //check control signals
			if(pplr_tell){
				elapsed_timer = (*pplr_tell)();
			}
			else{
				elapsed_timer = (GetTickCount() - begin_timer) / 1000;
			}
			mciEmu.dwCurrentTrack = TTMMSS_ENCODE(TTMMSS_TRACKNO(mciEmu.dwCurrentTrack), elapsed_timer / 60, elapsed_timer % 60);

			if(mciEmu.paused){ // MCI_PAUSE
				if(mciEmu.bUpdateTrack) break;
				Sleep(100);
				continue;
			}

			if (!mciEmu.playing) { //MCI_STOP
				(*pplr_stop)(); //end playback
				LRESULT lres;
				HWND hwnd;
				if (info.stop_callback){ // v2.05.38 fix: send MM_MCINOTIFY only if requested
					hwnd = (HWND)info.stop_callback;
					info.stop_callback = NULL;
					dprintf("Sending MM_MCINOTIFY MCI_NOTIFY_SUCCESSFUL message on STOP devid=%#x hwnd=%#x\n", 
						mciEmu.dwDevID, hwnd);
					lres = SendMessageA(hwnd, MM_MCINOTIFY, MCI_NOTIFY_SUCCESSFUL, mciEmu.dwDevID);
					dprintf("Sent MM_MCINOTIFY MCI_NOTIFY_SUCCESSFUL message: hwnd=%#x, res=%#x\n", hwnd, lres);
				}
				else if (info.play_callback){ // v2.05.38 fix: send MM_MCINOTIFY only if requested
					hwnd = (HWND)info.play_callback;
					info.play_callback = NULL;
					dprintf("Sending MM_MCINOTIFY MCI_NOTIFY_ABORTED message on STOP devid=%#x hwnd=%#x\n", 
						mciEmu.dwDevID, hwnd);
					lres = SendMessageA(hwnd, MM_MCINOTIFY, MCI_NOTIFY_ABORTED, mciEmu.dwDevID);
					dprintf("Sent MM_MCINOTIFY MCI_NOTIFY_ABORTED message: hwnd=%#x, res=%#x\n", hwnd, lres);
				}
				break;
			}

			if ((*pplr_pump)() == 0) {
				//done mciEmu.playing song
                break;
			}

			if (mciEmu.bUpdateTrack) { //MCI_PLAY
                break;
			}

			Sleep(10); // to avoid brakeless loop
        }

		if(mciEmu.playing) {
			mciEmu.dwCurrentTrack = TTMMSS_ENCODE(TTMMSS_TRACKNO(mciEmu.dwCurrentTrack)+1, 0, 0);
			// dprintf("curtrack=%#x @%d\n", mciEmu.dwCurrentTrack, __LINE__);
		}
    }
    (*pplr_stop)();

    mciEmu.playing = 0;
	dprintf("End of player thread\n");
    return 0;
}

char* player_get_status()
{
	if(mciEmu.playing) return "PLAY";
	if(mciEmu.dooropened) return "DOOR_OPEN";
	if(mciEmu.paused) return "PAUSE";
	return "STOP";
}

void player_set_status(DWORD status)
{
	switch(status){
		case MCI_STOP:
			mciEmu.playing = 0;
			mciEmu.paused = 0;
			break;
		case MCI_PAUSE:
			mciEmu.paused = 1;
			mciEmu.playing = 0;
			break;
		case MCI_RESUME:
			mciEmu.paused = 0;
			mciEmu.playing = 1;
			break;
		case MCI_PLAY:
            mciEmu.bUpdateTrack = 1;
            mciEmu.playing = 1;
			mciEmu.paused = 0;
			break;
		case MCIEMU_DOOR_OPEN:
			mciEmu.playing = 0;
			mciEmu.paused = 0;
			mciEmu.dooropened = 1;
			break;
		case MCIEMU_DOOR_CLOSED:
			mciEmu.dooropened = 0;
			break;
	}
}
