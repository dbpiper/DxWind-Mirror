#define  _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>
#include <vorbis/vorbisfile.h>
#include <flac/dr_flac.h>
#include <wav/dr_wav.h>
#include <mp3/dr_mp3.h>
#include "dxwplay.h"

int plr_load(track_info *tracks, int max)
{
	int last_track = 0; 
	int position = 0;

	if(!bSetPath) InitRootPath();

	log("plr_load\n");

	// initialize
	if(codecs) free(codecs);
	codecs = (int *)malloc((max+1)*sizeof(int));
	memset(codecs, 0, (max+1)*sizeof(int));
	for (int i = 0; i < max; i++) memset(&tracks[i], 0, sizeof(track_info));

#ifdef CACHETRACKINFO
	char sCachePath[MAX_PATH];
	sprintf_s(sCachePath, MAX_PATH, "%s\\Music%s\\tracklen.nfo", sRootPath, folderSuffix);
	FILE *fpTrackInfo = fopen(sCachePath, "r");
	if(fpTrackInfo){
		log("plr_load: cache found, loading ...\n");
		while (!feof(fpTrackInfo)){
			int iTrackNo, iTrackLen, iTrackPos;
			char cTrackType;
			track_info *pTrack;
			if(fscanf(fpTrackInfo, "track=%d type=%c pos=%d len=%d\n", &iTrackNo, &cTrackType, &iTrackPos, &iTrackLen) != 4) break;
			log("plr_load: cache get track=%d type=%c pos=%d len=%d\n", iTrackNo, cTrackType, iTrackPos, iTrackLen);
			if((iTrackNo<1) || (iTrackNo >= max)) break; 
			pTrack = &tracks[iTrackNo];
			pTrack->length = iTrackLen;
			pTrack->position = iTrackPos;
			switch(cTrackType){
				case 'w': pTrack->type = MCI_AUDIO_TRACK; codecs[iTrackNo] = MCI_CODEC_WAV; break;
				case 'o': pTrack->type = MCI_AUDIO_TRACK; codecs[iTrackNo] = MCI_CODEC_OGGVORBIS; break;
				case 'm': pTrack->type = MCI_AUDIO_TRACK; codecs[iTrackNo] = MCI_CODEC_MP3; break;
				case 'f': pTrack->type = MCI_AUDIO_TRACK; codecs[iTrackNo] = MCI_CODEC_FLAC; break;
				case 'a': pTrack->type = MCI_AUDIO_TRACK; codecs[iTrackNo] = MCI_CODEC_CDA; break;
				case 'd': pTrack->type = MCI_DATA_TRACK;  codecs[iTrackNo] = MCI_CODEC_DATA; break;
			}
			if(iTrackNo > last_track) last_track = iTrackNo;
		}
		fclose(fpTrackInfo);
		gTracks = tracks; // save the pointer
		log("plr_load: returns last_track=%d\n", last_track);
		return last_track;
	}
#endif

	// skip track 0, it is a placeholder
    for (int i = 1; i < max; i++) {
		char path[MAX_PATH+1];
		FILE *fp;

		tracks[i].length = 0;
		for(int codec = MCI_CODEC_FIRST; codec <= MCI_CODEC_LAST; codec++){
			char *ext;
			switch(codec){
				case MCI_CODEC_DATA:
					ext = "dat"; 
					break;
				case MCI_CODEC_OGGVORBIS:
					ext = "ogg"; 
					break;
				case MCI_CODEC_MP3:
					ext = "mp3"; 
					break;
				case MCI_CODEC_WAV:
					ext = "wav"; 
					break;
				case MCI_CODEC_FLAC:
					ext = "flac"; 
					break;
			}
			_snprintf_s(path, sizeof path, MAX_PATH, "%s\\Music%s\\Track%02d.%s", sRootPath, folderSuffix, i, ext);
			fp = fopen(path, "r");
			if(fp) {
				log("plr_load: found codec=%d path=%s \n", codec, path);
				fclose(fp);
				codecs[i] = codec;
				tracks[i].length = plr_length(path, codec);
				break;
			}
		}

        if (tracks[i].length < 4){
            tracks[i].type = MCI_DATA_TRACK;
			tracks[i].length = 4; // missing tracks are 4 second data tracks for us
        }
        else {
			last_track = i;
			tracks[i].type = codecs[i] == MCI_CODEC_DATA ? MCI_DATA_TRACK : MCI_AUDIO_TRACK;
        }

        tracks[i].position = position;
        position += tracks[i].length;
    }

#ifdef CACHETRACKINFO
	fpTrackInfo = fopen(sCachePath, "w");
	if(fpTrackInfo){
		log("plr_load: building cache ...\n");
		for(int iTrackNo=1; iTrackNo<=last_track; iTrackNo++) {
			char cTrackType;
			track_info *pTrack;
			pTrack = &tracks[iTrackNo];
			if(pTrack->type == MCI_DATA_TRACK) cTrackType = 'd';
			else {
				switch(codecs[iTrackNo]){
					case MCI_CODEC_WAV: cTrackType = 'w'; break;
					case MCI_CODEC_OGGVORBIS: cTrackType = 'o'; break;
					case MCI_CODEC_MP3: cTrackType = 'm'; break;
					case MCI_CODEC_FLAC: cTrackType = 'f'; break;
					case MCI_CODEC_DATA: cTrackType = 'd'; break;
				}
			}
			fprintf(fpTrackInfo, "track=%d type=%c pos=%d len=%d\n", iTrackNo, cTrackType, pTrack->position, pTrack->length);
			log("plr_load: cache put track=%d type=%c pos=%d len=%d\n", iTrackNo, cTrackType, pTrack->position, pTrack->length);
		}
		fclose(fpTrackInfo);
	}
	else {
		log("plr_load: cache creation err=%d path=%s\n", GetLastError(), sCachePath);
	}
#endif

	gTracks = tracks; // save the pointer
	log("plr_load: returns last_track=%d\n", last_track);
	return last_track;
}

void plr_change(int cdindex)
{
	static char sSuffix[2+1];
	log("plr_change: load cd index=%d\n", cdindex);
	if(cdindex<0) cdindex=0;
	if(cdindex>8) cdindex=8;
	if(cdindex) {
		sprintf_s(sSuffix, 3, "%02d", cdindex+1);
		folderSuffix = &sSuffix[0];

	}
	else {
		folderSuffix = "";
	}
	log("plr_change: folder=\"Music%s\"\n", folderSuffix);
}

