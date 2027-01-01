// Written by Michel Helms (MichelHelms@Web.de).
// Parts of code were taken from Idael Cardoso (http://www.codeproject.com/csharp/csharpripper.asp)
//   and from Larry Osterman (http://blogs.msdn.com/larryosterman/archive/2005/05.aspx).
// Finished at 26th of September in 2006
// Of course you are allowed to cut this lines off ;)

#include "CAudioCD.h"
#include "AudioCD_Helpers.h"

#define printerr printf("ERROR @%s:%d err=%d\n", __FILE__, __LINE__, GetLastError())

// Constructor / Destructor
CAudioCD::CAudioCD( char Drive )
{
	m_hCD = NULL;
	if ( Drive != '\0' )
		Open( Drive );
}


CAudioCD::~CAudioCD()
{
	Close();
}




// Open / Close access
BOOL CAudioCD::Open( char Drive )
{
	Close();

	// Open drive-handle
	char Fn[8] = { '\\', '\\', '.', '\\', Drive, ':', '\0' };
	if ( INVALID_HANDLE_VALUE == ( m_hCD = CreateFile( Fn, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL ) ) )
	{
		m_hCD = NULL;
		return FALSE;
	}

	// Lock drive
	if ( ! LockCD() )
	{
		UnlockCD();
		CloseHandle( m_hCD );
		m_hCD = NULL;
		return FALSE;
	}

	// Get track-table and add it to the intern array
	ULONG BytesRead;
	CDROM_TOC Table;
	if ( 0 == DeviceIoControl( m_hCD, IOCTL_CDROM_READ_TOC, NULL, 0, &Table, sizeof(Table), &BytesRead, NULL ) )
	{
		UnlockCD();
		CloseHandle( m_hCD );
		m_hCD = NULL;
		return FALSE;
	}
	for ( ULONG i=Table.FirstTrack-1; i<Table.LastTrack; i++ )
	{
		CDTRACK NewTrack;
		NewTrack.Control = Table.TrackData[i].Control;
		NewTrack.Adr = Table.TrackData[i].Adr;
		NewTrack.Address = AddressToSectors( Table.TrackData[i].Address );
		NewTrack.Length = AddressToSectors( Table.TrackData[i+1].Address ) - NewTrack.Address;
		m_aTracks.push_back( NewTrack );
	}

	// Return if track-count > 0
	return m_aTracks.size() > 0;
}


BOOL CAudioCD::IsOpened()
{
	return m_hCD != NULL;
}


void CAudioCD::Close()
{
	UnlockCD();
	m_aTracks.clear();
	CloseHandle( m_hCD );
	m_hCD = NULL;
}

// Read / Get track-data
ULONG CAudioCD::GetTrackCount()
{
	if ( m_hCD == NULL )
		return 0xFFFFFFFF;
	return m_aTracks.size();
}

ULONG CAudioCD::GetTrackTime( ULONG Track )
{
	if ( m_hCD == NULL )
		return 0xFFFFFFFF;
	if ( Track >= m_aTracks.size() )
		return 0xFFFFFFFF;

	CDTRACK& Tr = m_aTracks.at(Track);
	return Tr.Length / 75;
}

ULONG CAudioCD::GetTrackSize( ULONG Track )
{
	if ( m_hCD == NULL )
		return 0xFFFFFFFF;
	if ( Track >= m_aTracks.size() )
		return 0xFFFFFFFF;

	CDTRACK& Tr = m_aTracks.at(Track);
	return Tr.Length * RAW_SECTOR_SIZE;
}

UCHAR CAudioCD::GetTrackControl( ULONG Track )
{
	if ( m_hCD == NULL )
		return 0xFF;
	if ( Track >= m_aTracks.size() )
		return 0xFF;

	CDTRACK& Tr = m_aTracks.at(Track);
	return Tr.Control;
}

UCHAR CAudioCD::GetTrackAdr( ULONG Track )
{
	if ( m_hCD == NULL )
		return 0xFF;
	if ( Track >= m_aTracks.size() )
		return 0xFF;

	CDTRACK& Tr = m_aTracks.at(Track);
	return Tr.Adr;
}

BOOL CAudioCD::IsAudio( ULONG Track )
{
	if ( m_hCD == NULL )
		return FALSE;
	if ( Track >= m_aTracks.size() )
		return FALSE;

	CDTRACK& Tr = m_aTracks.at(Track);
	return (Tr.Control == 0x0); // to be refined and completed
}

BOOL CAudioCD::ReadTrack( ULONG TrackNr, CBuf<char>* pBuf )
{
	if ( m_hCD == NULL )
		return FALSE;

	if ( TrackNr >= m_aTracks.size() )
		return FALSE;
	CDTRACK& Track = m_aTracks.at(TrackNr);

	pBuf->Alloc( Track.Length*RAW_SECTOR_SIZE );

	RAW_READ_INFO Info;
	Info.TrackMode = CDDA;
	Info.SectorCount = SECTORS_AT_READ;

	ULONG i;
	for ( i=0; i<Track.Length/SECTORS_AT_READ; i++ )
	{
		Info.DiskOffset.QuadPart = (Track.Address + i*SECTORS_AT_READ) * CD_SECTOR_SIZE;
		ULONG Dummy;
		if ( 0 == DeviceIoControl( m_hCD, IOCTL_CDROM_RAW_READ, &Info, sizeof(Info), pBuf->Ptr()+i*SECTORS_AT_READ*RAW_SECTOR_SIZE, SECTORS_AT_READ*RAW_SECTOR_SIZE, &Dummy, NULL ) )
		{
			pBuf->Free();
			return FALSE;
		}
	}

	Info.SectorCount = Track.Length % SECTORS_AT_READ;
	if(Info.SectorCount > 0) {
		Info.DiskOffset.QuadPart = (Track.Address + i*SECTORS_AT_READ) * CD_SECTOR_SIZE;
		ULONG Dummy;
		if ( 0 == DeviceIoControl( m_hCD, IOCTL_CDROM_RAW_READ, &Info, sizeof(Info), pBuf->Ptr()+i*SECTORS_AT_READ*RAW_SECTOR_SIZE, SECTORS_AT_READ*RAW_SECTOR_SIZE, &Dummy, NULL ) ){
			pBuf->Free();
			return FALSE;
		}
	}

	return TRUE;
}

BOOL CAudioCD::ExtractTrack( ULONG TrackNr, LPCTSTR Path )
{
	if ( m_hCD == NULL )
		return FALSE;

	ULONG Dummy;

	if ( TrackNr >= m_aTracks.size() )
		return FALSE;
	CDTRACK& Track = m_aTracks.at(TrackNr);

	HANDLE hFile = CreateFile( Path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
	if ( hFile == INVALID_HANDLE_VALUE )
		return FALSE;

	CWaveFileHeader WaveFileHeader( 44100, 16, 2, Track.Length*RAW_SECTOR_SIZE );
	WriteFile( hFile, &WaveFileHeader, sizeof(WaveFileHeader), &Dummy, NULL );

	CBuf<char> Buf( SECTORS_AT_READ * RAW_SECTOR_SIZE );

	RAW_READ_INFO Info;
	Info.TrackMode = CDDA;
	Info.SectorCount = SECTORS_AT_READ;

	ULONG i;
	for ( i=0; i<Track.Length/SECTORS_AT_READ; i++ ){
		Info.DiskOffset.QuadPart = (Track.Address + i*SECTORS_AT_READ) * CD_SECTOR_SIZE;
		if ( 0 == DeviceIoControl( m_hCD, IOCTL_CDROM_RAW_READ, &Info, sizeof(Info), Buf, SECTORS_AT_READ*RAW_SECTOR_SIZE, &Dummy, NULL ) ){
			//printerr;
			return FALSE;
		}

		WriteFile( hFile, Buf, Buf.Size(), &Dummy, NULL );
	}

	Info.SectorCount = Track.Length % SECTORS_AT_READ;
	if(Info.SectorCount > 0){
		Info.DiskOffset.QuadPart = (Track.Address + i*SECTORS_AT_READ) * CD_SECTOR_SIZE;
		if ( 0 == DeviceIoControl( m_hCD, IOCTL_CDROM_RAW_READ, &Info, sizeof(Info), Buf, Info.SectorCount*RAW_SECTOR_SIZE, &Dummy, NULL ) ){
			//printerr;
			return FALSE;
		}

		WriteFile( hFile, Buf, Info.SectorCount*RAW_SECTOR_SIZE, &Dummy, NULL );
	}

	return CloseHandle( hFile );
}




// Lock / Unlock CD-Rom Drive
BOOL CAudioCD::LockCD()
{
	if ( m_hCD == NULL )
		return FALSE;
	ULONG Dummy;
	PREVENT_MEDIA_REMOVAL pmr = { TRUE };
	return 0 != DeviceIoControl( m_hCD, IOCTL_STORAGE_MEDIA_REMOVAL, &pmr, sizeof(pmr), NULL, 0, &Dummy, NULL );
}


BOOL CAudioCD::UnlockCD()
{
	if ( m_hCD == NULL )
		return FALSE;
	ULONG Dummy;
	PREVENT_MEDIA_REMOVAL pmr = { FALSE };
	return 0 != DeviceIoControl( m_hCD, IOCTL_STORAGE_MEDIA_REMOVAL, &pmr, sizeof(pmr), NULL, 0, &Dummy, NULL );
}




// General operations
BOOL CAudioCD::InjectCD()
{
	if ( m_hCD == NULL )
		return FALSE;
	ULONG Dummy;
	return 0 != DeviceIoControl( m_hCD, IOCTL_STORAGE_LOAD_MEDIA, NULL, 0, NULL, 0, &Dummy, NULL );
}


BOOL CAudioCD::IsCDReady( char Drive )
{
	HANDLE hDrive;
	if ( Drive != '\0' )
	{
		// Open drive-handle if a drive is specified
		char Fn[8] = { '\\', '\\', '.', '\\', Drive, ':', '\0' };
		if ( INVALID_HANDLE_VALUE == ( hDrive = CreateFile( Fn, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL ) ) )
			return FALSE;
	}
	else
	{
		// Otherwise, take our open handle
		if ( m_hCD == NULL )
			return FALSE;
		hDrive = m_hCD;
	}

	ULONG Dummy;
	BOOL Success = DeviceIoControl( hDrive, IOCTL_STORAGE_CHECK_VERIFY2, NULL, 0, NULL, 0, &Dummy, NULL );

	if ( m_hCD != hDrive )
		CloseHandle( hDrive );

	return Success;
}


BOOL CAudioCD::EjectCD()
{
	if ( m_hCD == NULL )
		return FALSE;
	ULONG Dummy;
	return 0 != DeviceIoControl( m_hCD, IOCTL_STORAGE_EJECT_MEDIA, NULL, 0, NULL, 0, &Dummy, NULL );
}
