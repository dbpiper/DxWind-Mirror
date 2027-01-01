//#define DXWASYNCPLAY
//#define PLAYDEBUG
#define CACHETRACKINFO
#define TRACETIME

#ifdef PLAYDEBUG
#define log(f, ...) soundlog(f, __VA_ARGS__)
extern void soundlog(const char *, ...);
#else
#define log(f, ...)
#endif

typedef struct _track_info
{
    unsigned int type;		// either MCI_DATA_TRACK or MCI_AUDIO_TRACK
    unsigned int length;    // seconds
    unsigned int position;  // seconds
} track_info;

typedef enum _TRACK_MODE_TYPE
{
	YellowMode2,
	XAForm2,
	CDDA
} TRACK_MODE_TYPE, *PTRACK_MODE_TYPE;

typedef struct __RAW_READ_INFO
{
	LARGE_INTEGER  DiskOffset;
	ULONG  SectorCount;
	TRACK_MODE_TYPE  TrackMode;
} RAW_READ_INFO, *PRAW_READ_INFO;

#ifndef _TRACK_DATA
// These structures are defined somewhere in the windows-api

#define MAXIMUM_NUMBER_TRACKS	100
typedef struct _TRACK_DATA
{
	UCHAR Reserved;
	UCHAR Control : 4;
	UCHAR Adr : 4;
	UCHAR TrackNumber;
	UCHAR Reserved1;
	UCHAR Address[4];
} TRACK_DATA;

typedef struct _CDROM_TOC
{
	UCHAR Length[2];
	UCHAR FirstTrack;
	UCHAR LastTrack;
	TRACK_DATA TrackData[MAXIMUM_NUMBER_TRACKS];
} CDROM_TOC;
#endif

extern track_info *gTracks;
extern char sRootPath[];
extern char *folderSuffix;
extern int nTrackFrames; // frames read so far
extern int nMaxFrames; // frames to reach the end of track
extern BOOL bSetPath;
extern void InitRootPath();
extern int *codecs;
extern int gPlayer;
extern char gCDDrive;

extern WAVEFORMATEX plr_fmt;
extern HWAVEOUT plr_hwo;
extern HANDLE plr_ev;
extern int plr_cnt;
extern int plr_vol;
extern WAVEHDR *plr_buffers[];
extern char gCDDrive;
extern int TrackAddress;
extern HANDLE m_hCD;

extern int plr_rip(char);
extern int plr_length(const char *, int);
extern void plr_stop(void);
extern void plr_setvolume(int);
extern int plr_getvolume(void);

#define MCI_DATA_TRACK 1
#define MCI_AUDIO_TRACK 2

#define MCI_CODEC_DATA 0
#define MCI_CODEC_OGGVORBIS 1
#define MCI_CODEC_MP3 2
#define MCI_CODEC_WAV 3
#define MCI_CODEC_FLAC 4
#define MCI_CODEC_CDA 5

#define RAW_SECTOR_SIZE			2352
#define CD_SECTOR_SIZE			2048
#define SECTORS_AT_READ			20
#define CD_BLOCKS_PER_SECOND	75
#define IOCTL_CDROM_RAW_READ	0x2403E
#define IOCTL_CDROM_READ_TOC	0x24000
#define MAX_COMMAND 256

#define MCI_CODEC_FIRST 0
#define MCI_CODEC_LAST 5

#define wav_buffers 44100 // 44100 = (44100/2) * 2 that is 5000 mSec of stereo sound data
#define flac_buffers 44100 // 44100 = (44100/2) * 2 that is 5000 mSec of stereo sound data
#define mp3_frames2read 11025 

#define CDA_SAMPLERATE 44100
#define CDA_CHANNELS 2
#define CDA_BYTESPERSAMPLE 2