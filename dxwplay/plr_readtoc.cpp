#define  _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>
#include "dxwplay.h"

#define PLAYRAWDISKTRACKS

static ULONG AddressToSectors(UCHAR Addr[4])
{
	ULONG Sectors = ( Addr[1] * (CD_BLOCKS_PER_SECOND*60) ) + ( Addr[2]*CD_BLOCKS_PER_SECOND) + Addr[3];
	return Sectors - 150;
}

int plr_readtoc(char drive, track_info *tracks, int max)
{
	if(!bSetPath) InitRootPath();

	log("plr_readtoc: drive=%c:\n", drive);
	gCDDrive = drive;

	if(drive == '?') return 0;

	// initialize
	if(codecs) free(codecs);
	codecs = (int *)malloc((max+1)*sizeof(int));
	memset(codecs, 0, (max+1)*sizeof(int));
	for (int i = 0; i < max; i++) memset(&tracks[i], 0, sizeof(track_info));

	char Fn[8] = { '\\', '\\', '.', '\\', drive, ':', '\0' };

	if(INVALID_HANDLE_VALUE == (m_hCD = CreateFile(Fn, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL ))){
		log("plr_readtoc: open CD %s err=%d\n", Fn, GetLastError());
		//m_hCD = NULL;
		return FALSE;
	}

	// Get track-table and build a track list
	ULONG BytesRead;
	CDROM_TOC Table;
	if (0 == DeviceIoControl(m_hCD, IOCTL_CDROM_READ_TOC, NULL, 0, &Table, sizeof(Table), &BytesRead, NULL)){
		log("plr_readtoc: ioctl READ_TOC err=%d\n", GetLastError());
		CloseHandle(m_hCD);
		m_hCD = NULL;
		return FALSE;
	}

	log("plr_readtoc: first=%d last=%d\n", Table.FirstTrack, Table.LastTrack);

	for (ULONG i=Table.FirstTrack-1; i<Table.LastTrack; i++ ){
		track_info *pTrack = &tracks[i+1];
		ULONG Address = AddressToSectors(Table.TrackData[i].Address);
		ULONG Length = AddressToSectors(Table.TrackData[i+1].Address) - AddressToSectors(Table.TrackData[i].Address);
		char cTrackType = (Table.TrackData[i].Control == 0x0) ? 'a' : 'd';
		log("plr_readtoc: track=%d type=%c addr[sect]=%d len[sect]=%d\n", 
			i+1, cTrackType, Address, Length);

		pTrack->position = Address / 75;
		pTrack->length = Length / 75;
		switch(cTrackType){
			case 'a': pTrack->type = MCI_AUDIO_TRACK; codecs[i+1] = MCI_CODEC_CDA; break;
			case 'd': pTrack->type = MCI_DATA_TRACK;  codecs[i+1] = MCI_CODEC_DATA; break;
		}
	}
	for (int iTrackNo=1; iTrackNo<=Table.LastTrack; iTrackNo++ ){
		track_info *pTrack = &tracks[iTrackNo];
		char cTrackType;
		switch(pTrack->type){
			case MCI_AUDIO_TRACK: cTrackType='A'; break;
			case MCI_DATA_TRACK: cTrackType='D'; break;
			default: cTrackType='?'; break;
		}
		log("cache put track=%d type=%c pos=%d len=%d\n", iTrackNo, cTrackType, pTrack->position, pTrack->length);
	}

	gTracks = tracks; // save the pointer
	return (int)Table.LastTrack;
}