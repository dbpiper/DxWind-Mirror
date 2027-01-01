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

// A tiny class that helps us creating the header of a wave-file.
class CWaveFileHeader
{
	public:
		CWaveFileHeader();
		CWaveFileHeader( ULONG SamplingRate, USHORT BitsPerSample, USHORT Channels, ULONG DataSize );
		void Set( ULONG SamplingRate, USHORT BitsPerSample, USHORT Channels, ULONG DataSize );

	private:
		UCHAR  m_Riff_ID[4];		//'RIFF'
		ULONG  m_Riff_Size;			// FileSize-8
		UCHAR  m_Riff_Type[4];		// 'WAVE'

		UCHAR  m_Fmt_ID[4];			// 'FMT '
		ULONG  m_Fmt_Length;		// 16
		USHORT m_Fmt_Format;		// 1 (=MS PCM)
		USHORT m_Fmt_Channels;		// 1 = mono, 2 = stereo
		ULONG  m_Fmt_SamplingRate;	// Abtastrate pro Sekunde (z.B. 44100)
		ULONG  m_Fmt_DataRate;		// SamplingRate * BlockAlign
		USHORT m_Fmt_BlockAlign;	// Channels * BitsPerSample / 8
		USHORT m_Fmt_BitsPerSample;	// 8 or 16

		UCHAR  m_Data_ID[4];		// 'data'
		ULONG  m_Data_DataSize;		// Size of the following data
};

CWaveFileHeader::CWaveFileHeader()
{
	ZeroMemory( this, sizeof(*this) );
}


CWaveFileHeader::CWaveFileHeader( ULONG SamplingRate, USHORT BitsPerSample, USHORT Channels, ULONG DataSize )
{
	Set( SamplingRate, BitsPerSample, Channels, DataSize );
}


void CWaveFileHeader::Set( ULONG SamplingRate, USHORT BitsPerSample, USHORT Channels, ULONG DataSize )
{
	// Set Riff-Chunk
	CopyMemory( m_Riff_ID, "RIFF", 4 );
	m_Riff_Size = DataSize + 44;
	CopyMemory( m_Riff_Type, "WAVE", 4 );

	// Set Fmt-Chunk
	CopyMemory( m_Fmt_ID, "fmt ", 4 );
	m_Fmt_Length = 16;
	m_Fmt_Format = WAVE_FORMAT_PCM;
	m_Fmt_Channels = Channels;
	m_Fmt_SamplingRate = SamplingRate;
	m_Fmt_BlockAlign = Channels*BitsPerSample/8;
	m_Fmt_DataRate = Channels*BitsPerSample*SamplingRate/8;
	m_Fmt_BitsPerSample = BitsPerSample;

	// Set Data-Chunk
	CopyMemory( m_Data_ID, "data", 4 );
	m_Data_DataSize = DataSize;
}

BOOL plr_dumptrack(int TrackNr, ULONG Address, ULONG Length, HANDLE m_hCD)
{
	ULONG Dummy;
	char sPath[MAX_PATH];

	sprintf_s(sPath, MAX_PATH, "%s\\Music\\Track%02i.wav", sRootPath, TrackNr+1);

	HANDLE hFile = CreateFile( sPath, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
	if ( hFile == INVALID_HANDLE_VALUE ){
		log("plr_dumptrack: CreateFile err=%d\n", GetLastError());
		return FALSE;
	}

	CWaveFileHeader WaveFileHeader( 44100, 16, 2, Length * RAW_SECTOR_SIZE );
	WriteFile( hFile, &WaveFileHeader, sizeof(WaveFileHeader), &Dummy, NULL );

	char Buf[SECTORS_AT_READ * RAW_SECTOR_SIZE];

	RAW_READ_INFO Info;
	Info.TrackMode = CDDA;
	Info.SectorCount = SECTORS_AT_READ;

	ULONG i;
	for ( i=0; i<Length/SECTORS_AT_READ; i++ ){
		Info.DiskOffset.QuadPart = (Address + i*SECTORS_AT_READ) * CD_SECTOR_SIZE;
		if ( 0 == DeviceIoControl( m_hCD, IOCTL_CDROM_RAW_READ, &Info, sizeof(Info), Buf, SECTORS_AT_READ*RAW_SECTOR_SIZE, &Dummy, NULL ) ){
			log("plr_dumptrack: IOCTL_CDROM_RAW_READ err=%d\n", GetLastError());
			CloseHandle(hFile);
			return FALSE;
		}

		WriteFile( hFile, Buf, sizeof(Buf), &Dummy, NULL );
	}

	Info.SectorCount = Length % SECTORS_AT_READ;
	if(Info.SectorCount > 0){
		Info.DiskOffset.QuadPart = (Address + i*SECTORS_AT_READ) * CD_SECTOR_SIZE;
		if ( 0 == DeviceIoControl( m_hCD, IOCTL_CDROM_RAW_READ, &Info, sizeof(Info), Buf, Info.SectorCount*RAW_SECTOR_SIZE, &Dummy, NULL ) ){
			log("plr_dumptrack: IOCTL_CDROM_RAW_READ err=%d\n", GetLastError());
			CloseHandle(hFile);
			return FALSE;
		}

		WriteFile( hFile, Buf, Info.SectorCount*RAW_SECTOR_SIZE, &Dummy, NULL );
	}

	CloseHandle(hFile);
	return TRUE;
}

int plr_rip(char drive)
{
	if(!bSetPath) InitRootPath();

	log("plr_rip: drive=%c:\n", drive);
	gCDDrive = drive;

	if(drive == '?') return 0;

	char sCachePath[MAX_PATH];
	sprintf_s(sCachePath, MAX_PATH, "%s\\Music\\tracklen.nfo", sRootPath);
	FILE *fpTrackInfo = fopen(sCachePath, "r");
	if(fpTrackInfo != NULL) {
		log("plr_rip: can't overwrite tracklen.nfo\n");
		fclose(fpTrackInfo);
		return -1;
	}
	sprintf_s(sCachePath, MAX_PATH, "%s\\Music", sRootPath);
	CreateDirectoryA(sCachePath, NULL);
	sprintf_s(sCachePath, MAX_PATH, "%s\\Music\\tracklen.nfo", sRootPath);
	fpTrackInfo = fopen(sCachePath, "w");
	if(fpTrackInfo == NULL) {
		log("plr_rip: create %s err=%d\n", sCachePath, GetLastError());
		return FALSE;
	}

	char Fn[8] = { '\\', '\\', '.', '\\', drive, ':', '\0' };

	if(INVALID_HANDLE_VALUE == (m_hCD = CreateFile(Fn, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL ))){
		log("plr_rip: open CD %s err=%d\n", Fn, GetLastError());
		fclose(fpTrackInfo);
		return FALSE;
	}

	// Get track-table and build a track list
	ULONG BytesRead;
	CDROM_TOC Table;
	if (0 == DeviceIoControl(m_hCD, IOCTL_CDROM_READ_TOC, NULL, 0, &Table, sizeof(Table), &BytesRead, NULL)){
		log("plr_rip: ioctl READ_TOC err=%d\n", GetLastError());
		fclose(fpTrackInfo);
		CloseHandle(m_hCD);
		m_hCD = NULL;
		return FALSE;
	}

	log("plr_rip: first=%d last=%d\n", Table.FirstTrack, Table.LastTrack);

	for (ULONG i=Table.FirstTrack-1; i<Table.LastTrack; i++ ){
		ULONG Address = AddressToSectors(Table.TrackData[i].Address);
		ULONG Length = AddressToSectors(Table.TrackData[i+1].Address) - AddressToSectors(Table.TrackData[i].Address);
		char cTrackType = (Table.TrackData[i].Control == 0x0) ? 'w' : 'd';
		fprintf(fpTrackInfo, "track=%d type=%c pos=%d len=%d\n", 
			i+1, 
			cTrackType, 
			Address / CD_BLOCKS_PER_SECOND,
			Length / CD_BLOCKS_PER_SECOND);
		log("plr_rip: track=%d type=%c addr[sect]=%d len[sect]=%d\n", 
			i+1, cTrackType, Address, Length);

		if(cTrackType == 'w') {
			if(!plr_dumptrack(i, Address, Length, m_hCD)) return FALSE;
		}
	}
	fclose(fpTrackInfo);
	CloseHandle(m_hCD);
	return TRUE;
}