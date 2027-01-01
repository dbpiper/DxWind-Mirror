
 /*
  *	binchunker for Unix
  *	Copyright (C) 1998-2004  Heikki Hannikainen <hessu@hes.iki.fi>
  *
  *  This program is free software; you can redistribute it and/or modify
  *  it under the terms of the GNU General Public License as published by
  *  the Free Software Foundation; either version 2 of the License, or
  *  (at your option) any later version.
  *
  *  This program is distributed in the hope that it will be useful,
  *  but WITHOUT ANY WARRANTY; without even the implied warranty of
  *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  *  GNU General Public License for more details.
  *
  *  You should have received a copy of the GNU General Public License
  *  along with this program; if not, write to the Free Software
  *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
  */

/* == also including code from ccd2cue-0.5 == */
/*
This package is a component of the GNU Operating System and is developed
by the GNU Project.

   Copyright © 2010, 2013, 2014, 2015 Bruno Félix Rezende Ribeiro

     Permission is granted to copy, distribute and/or modify this
     document under the terms of the GNU Free Documentation License,
     Version 1.3 or any later version published by the Free Software
     Foundation; with no Invariant Sections.  A copy of the license is
     included in the file ‘GNU-FREE-DOCUMENTATION-LICENSE’.
*/
/* == also including code from smokenrg.1.0 == */
/*
 *      Command line frontend program
 *
 *      Copyright (c) 1999 Mark Taylor
 *                    2000 Takehiro TOMINAGA
 *                    2010-2017 Robert Hegemann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this library; if not, write to the
 * Free Software Foundation, Inc., 59 Temple Place - Suite 330,
 * Boston, MA 02111-1307, USA.
 */

/* $Id: lame_main.c,v 1.18 2017/08/31 14:14:46 robert Exp $ */

#define _CRT_SECURE_NO_WARNINGS

#include <windows.h>
#include <winsock.h>
#include <stdio.h>
#include <tchar.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <xgetopt.h>

#ifdef _MSC_VER 
//not #if defined(_WIN32) || defined(_WIN64) because we have strncasecmp in mingw
#define strncasecmp _strnicmp
#define strcasecmp _stricmp
#define strdup _strdup
#endif

#define VERSION "1.2.7"
#define USAGE "Usage: bchunk [-v] [-r] [-p (PSX)] [-s (swabaudio)] \n" \
		"         [-w (wav)] [-m (mp3)] [-l (list only)]\n" \
        "         <image.cue> | <image.ccd> | <image.nrg>\n" \
	"Example: bchunk foo.cue foo\n" \
	"  -v  Verbose mode\n" \
	"  -r  Raw mode for MODE2/2352: write all 2352 bytes from offset 0 (VCD/MPEG)\n" \
	"  -p  PSX mode for MODE2/2352: write 2336 bytes from offset 24\n" \
	"      (default MODE2/2352 mode writes 2048 bytes from offset 24)\n"\
	"  -w  Output audio files in WAV format\n" \
	"  -s  swabaudio: swap byte order in audio tracks\n"\
	"  -i  ignoredata: do not extract data track\n"\
	"  -l  list: do not extract anything\n"\
	"  -o  encodeOgg: encode extracted file to ogg/vorbis format\n"\
	"  -m  encodeMp3: encode extracted file to mp3 format\n"
	
#define VERSTR	"binchunker for Unix, version " VERSION " by Heikki Hannikainen <hessu@hes.iki.fi>\n" \
		"\tCreated with the kind help of Bob Marietta <marietrg@SLU.EDU>,\n" \
		"\tpartly based on his Pascal (Delphi) implementation.\n" \
		"\tSupport for MODE2/2352 ISO tracks thanks to input from\n" \
		"\tGodmar Back <gback@cs.utah.edu>, Colas Nahaboo <Colas@Nahaboo.com>\n" \
		"\tand Matthew Green <mrg@eterna.com.au>.\n" \
		"\tPort to Win32 by gho (c)2019\n" \
		"\tExtension to .ccd and .nrg formats by gho (c)2020\n" \
		"\tExtension to .ogg, and .mp3 formats by gho (c)2021\n" \
		"\tincluding code from GNU ccd2cue project by Bruno Félix Rezende Ribeiro etc.\n" \
		"\tincluding code from smokenrg by Mark Taylor, Takehiro TOMINAGA, Robert Hegemann\n" \
		"\tincluding code from OggVorbis source code Copyright (c)1994-2007 by the Xiph.Org Foundation https://xiph.org/\n" \
		"\tincluding code from LAME DLL Sample Code Copyright (c) 2000 A.L. Faber\n" \
		"\tReleased under the GNU GPL, version 2 or later (at your option).\n\n"

#define CUELLEN 1024
#define SECTLEN 2352

#define WAV_RIFF_HLEN 12
#define WAV_FORMAT_HLEN 24
#define WAV_DATA_HLEN 8
#define WAV_HEADER_LEN WAV_RIFF_HLEN + WAV_FORMAT_HLEN + WAV_DATA_HLEN

/*
 *	Ugly way to convert integers to little-endian format.
 *	First let netinet's hton() functions decide if swapping should
 *	be done, then convert back.
 */

#ifdef _WIN32
#include <WinSock.h>
typedef __int32 int32_t;
typedef signed __int16	int16_t;
#define READBINARYMODE "rb"
#define WRITEBINARYMODE "wb"
#else
#include <inttypes.h>
#include <netinet/in.h>
#define READBINARYMODE "r"
#define WRITEBINARYMODE "w"
#endif

#define bswap_16(x) \
     ((((x) >> 8) & 0xff) | (((x) & 0xff) << 8))
#define bswap_32(x) \
     ((((x) & 0xff000000) >> 24) | (((x) & 0x00ff0000) >>  8) |  \
      (((x) & 0x0000ff00) <<  8) | (((x) & 0x000000ff) << 24))

#define htoles(x) bswap_16(htons(x))
#define htolel(x) bswap_32(htonl(x))

struct track_t {
	int num;
	int mode;
	int audio;
	char *modes;
	char *extension;
	int bstart;
	int bsize;
	long startsect;
	long stopsect;
	long start;
	long stop;
	struct track_t *next;
};

char *basefile = NULL;
char *binfile = NULL;
char *cuefile = NULL;
int verbose = 0;
int psxtruncate = 0;
int raw = 0;
int listonly = 0;
int swabaudio = 0;
int towav = 0;
int ignoredata = 0;
int encodeogg = 0;
int encodemp3 = 0;

// duplicates ??
unsigned g32(unsigned char *b)
{
  return (b[0] << 24) | (b[1] << 16) | (b[2] << 8) | b[3];
}

unsigned long g64(unsigned char *b)
{
  if (b[0] || b[1] || b[2] || b[3]) { printf("sorry I can't\n"); exit(1); }
  return g32(b+4);
}

/*
 *	Parse arguments
 */

void parse_args(int argc, char *argv[])
{
	int s;
	int argind;
	
	while ((s = getopt(argc, argv, "swivp?hrlmo")) != -1) {
		switch (s) {
			case 'l':
				listonly = 1;
				break;
			case 'r':
				raw = 1;
				break;
			case 'v':
				verbose = 1;
				break;
			case 'w':
				towav = 1;
				break;
			case 'p':
				psxtruncate = 1;
				break;
			case 's':
				swabaudio = 1;
				break;
			case 'i':
				ignoredata = 1;
				break;
			case 'm':
				encodemp3 = 1;
				towav = 1; // can encode wav files only!
				raw = 0; 
				break;
			case 'o':
				encodeogg = 1;
				towav = 0; // can encode raw files only!
				raw = 1; 
				break;
			case '?':
			case 'h':
				fprintf(stderr, "%s", USAGE);
				exit(0);
		}
	}

	if ((argc - optind) < 1) {
		fprintf(stderr, "%s", USAGE);
		exit(1);
	}
	
	argind = optind;
	basefile = "Track";
	while (argind < argc) {
		switch (argind - optind) {
			//case 3:
			//	binfile = strdup(argv[optind]);
			//	break;
			case 0:
				cuefile = strdup(argv[argind]);
				break;
			case 1:
				basefile = strdup(argv[argind]);
				break;
			default:
				fprintf(stderr, "%s", USAGE);
				exit(1);
		}
		argind++;
	}
}

char *sMode(int m)
{
	char *ret;
	switch(m){
		case 0: ret="AUDIO"; break;
		case 1: ret="MODE 1"; break;
		case 2: ret="DATA"; break;
		default: ret="unknown"; break;
	}
	return ret;
}

/*
 *	Convert a mins:secs:frames format to plain frames
 */

long time2frames(char *s)
{
	int mins = 0, secs = 0, frames = 0;
	char *p, *t;
	
	if (!(p = strchr(s, ':')))
		return -1;
	*p = '\0';
	mins = atoi(s);
	
	p++;
	if (!(t = strchr(p, ':')))
		return -1;
	*t = '\0';
	secs = atoi(p);
	
	t++;
	frames = atoi(t);
	
	return 75 * (mins * 60 + secs) + frames;
}

char *frames2time(long t)
{
	static char stime[80];
	t /= 75;
	sprintf(stime, "%02d:%02d:%02d", t/3600, (t%3600)/60, t%3600);
	return stime;
}

/*
 *	Parse the mode string
 */

void gettrackmode(struct track_t *track, char *modes)
{
	static char ext_iso[] = "iso";
	static char ext_cdr[] = "cdr";
	static char ext_wav[] = "wav";
	static char ext_ugh[] = "ugh";
	
	track->audio = 0;
	
	if (!strcasecmp(modes, "MODE1/2352")) {
		track->bstart = 16;
		track->bsize = 2048;
		track->extension = ext_iso;
		
	} else if (!strcasecmp(modes, "MODE2/2352")) {
		track->extension = ext_iso;
		if (raw) {
			/* Raw MODE2/2352 */
			track->bstart = 0;
			track->bsize = 2352;
		} else if (psxtruncate) {
			/* PSX: truncate from 2352 to 2336 byte tracks */
			track->bstart = 0;
			track->bsize = 2336;
		} else {
			/* Normal MODE2/2352 */
			track->bstart = 24;
			track->bsize = 2048;
		}
		
	} else if (!strcasecmp(modes, "MODE2/2336")) {
		/* WAS 2352 in V1.361B still work?
		 * what if MODE2/2336 single track bin, still 2352 sectors?
		 */
		track->bstart = 16;
		track->bsize = 2336;
		track->extension = ext_iso;
		
	} else if (!strcasecmp(modes, "AUDIO")) {
		track->bstart = 0;
		track->bsize = 2352;
		track->audio = 1;
		if (towav)
			track->extension = ext_wav;
		else
			track->extension = ext_cdr;
	} else {
		printf("(?) ");
		track->bstart = 0;
		track->bsize = 2352;
		track->extension = ext_ugh;
	}
}

/*
 *	return a progress bar
 */

char *progressbar(float f, int l)
{
	static char s[80];
	int i, n;
	
	n = (int)(l * f);
	for (i = 0; i < n; i++) {
		s[i] = '*';
	}
	for (; i < l; i++) {
		s[i] = ' ';
	}
	s[i] = '\0';
	
	return s;
}

/*
 *	Write a track
 */

int writetrack(FILE *bf, struct track_t *track, char *bname)
{
	char *fname;
	FILE *f;
	char buf[SECTLEN+10];
	long sz, sect, realsz, reallen;
	char c, *p, *p2, *ep;
	int32_t l;
	int16_t i;
	float fl;
	
	if (!(fname = (char *)malloc(strlen(bname) + 8))) {
		fprintf(stderr, "main(): malloc() failed, out of memory\n");
		exit(4);
	}
	sprintf(fname, "%s%2.2d.%s", bname, track->num, track->extension);
	
	printf("%2d: %s ", track->num, fname);
	
	if (!(f = fopen(fname, WRITEBINARYMODE))) {
		fprintf(stderr, " Could not fopen track file: %s\n", strerror(errno));
		exit(4);
	}
	
	if (fseek(bf, track->start, SEEK_SET)) {
		fprintf(stderr, " Could not fseek to track location: %s\n", strerror(errno));
		exit(4);
	}
	
	reallen = (track->stopsect - track->startsect + 1) * track->bsize;
	if (verbose) {
		printf("\n mmc sectors %ld->%ld (%ld)", track->startsect, track->stopsect, track->stopsect - track->startsect + 1);
		printf("\n mmc bytes %ld->%ld (%ld)", track->start, track->stop, track->stop - track->start + 1);
		printf("\n sector data at %d, %d bytes per sector", track->bstart, track->bsize);
		printf("\n real data %ld bytes", (track->stopsect - track->startsect + 1) * track->bsize);
		printf("\n");
	}

	printf("                                          ");
	
	if ((track->audio) && (towav)) {
		// RIFF header
		fputs("RIFF", f);
		l = htolel(reallen + WAV_DATA_HLEN + WAV_FORMAT_HLEN + 4);
		fwrite(&l, 4, 1, f);  // length of file, starting from WAVE
		fputs("WAVE", f);
		// FORMAT header
		fputs("fmt ", f);
		l = htolel(0x10);     // length of FORMAT header
		fwrite(&l, 4, 1, f);
		i = htoles(0x01);     // constant
		fwrite(&i, 2, 1, f);
		i = htoles(0x02);	// channels
		fwrite(&i, 2, 1, f);
		l = htolel(44100);	// sample rate
		fwrite(&l, 4, 1, f);
		l = htolel(44100 * 4);	// bytes per second
		fwrite(&l, 4, 1, f);
		i = htoles(4);		// bytes per sample
		fwrite(&i, 2, 1, f);
		i = htoles(2*8);	// bits per channel
		fwrite(&i, 2, 1, f);
		// DATA header
		fputs("data", f);
		l = htolel(reallen);
		fwrite(&l, 4, 1, f);
	}
	
	realsz = 0;
	sz = track->start;
	sect = track->startsect;
	fl = 0;
	while ((sect <= track->stopsect) && (fread(buf, SECTLEN, 1, bf) > 0)) {
		if (track->audio) {
			if (swabaudio) {
				/* swap low and high bytes */
				p = &buf[track->bstart];
				ep = p + track->bsize;
				while (p < ep) {
					p2 = p + 1;
					c = *p;
					*p = *p2;
					*p2 = c;
					p += 2;
				}
			}
		}
		if (fwrite(&buf[track->bstart], track->bsize, 1, f) < 1) {
			fprintf(stderr, " Could not write to track: %s\n", strerror(errno));
			exit(4);
		}
		sect++;
		sz += SECTLEN;
		realsz += track->bsize;
		if (((sz / SECTLEN) % 500) == 0) {
			fl = (float)realsz / (float)reallen;
			printf("\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b%4ld/%-4ld MB  [%s] %3.0f %%", realsz/1024/1024, reallen/1024/1024, progressbar(fl, 20), fl * 100);
			fflush(stdout);
		}
	}
	
	fl = (float)realsz / (float)reallen;
	printf("\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b%4ld/%-4ld MB  [%s] %3.0f %%", realsz/1024/1024, reallen/1024/1024, progressbar(1, 20), fl * 100);
	fflush(stdout);
	
	if (ferror(bf)) {
		fprintf(stderr, " Could not read from %s: %s\n", binfile, strerror(errno));
		exit(4);
	}
	
	if (fclose(f)) {
		fprintf(stderr, " Could not fclose track file: %s\n", strerror(errno));
		exit(4);
	}
	
	printf("\n");
	return 0;
}

#ifdef BCHUNKDEBUG
void save_track(FILE *in, int i, unsigned long tstart, unsigned long tend)
{
	char buf[4096];
	char n[32];
	FILE *out;
	unsigned long len = tend - tstart;
	long pos;

	pos = ftell(in);

	fseek(in, tstart, SEEK_SET);

	sprintf(n, "%3.3d.raw", i);
	out = fopen(n, "wb"); if (!out) { perror(n); exit(1); }
	while (len) {
		unsigned long d = len;
		if (d > 4096) d = 4096;
		if (fread(buf, d, 1, in) == -1) { perror("input file"); exit(1); }
		if (fwrite(buf, d, 1, out) == -1) { perror(n); exit(1); }
		len -= d;
	}
	if (fclose(out) == -1) { perror(n); exit(1); }

	fseek(in, pos, SEEK_SET);
}
#endif 

/*
 *	Main
 */

/*
typedef struct _wavefile
{
	char riff[4];           // '4
	int bytes;              // '8
	char wave[4];           // '12
	char format[4];         // '16
	int chunksize;          // '20
	short formattag;        // '22
	short channels;         // '24
	int samplespersecond;   // '28
	int avebytespersec;     // '32
	short blockalign;       // '34
	short bitspersample;    // '36
	char pad[8];            // '44
} wavefile;
*/

static void str2lower(char *s)
{
	while(*s) *s = (char)tolower(*s++);
}

int main(int argc, char **argv)
{
	char s[CUELLEN+1];
	char *p, *t;
	int i, idx;
	struct track_t *tracks = NULL;
	struct track_t *track = NULL;
	struct track_t *prevtrack = NULL;
	struct track_t **prevp = &tracks;
	int isCue = 0;
	int isCcd = 0;
	int isNrg = 0;
	
	FILE *binf = NULL;
	FILE *cuef = NULL;
	
	printf("%s", VERSTR);
	
	parse_args(argc, argv);
	
	str2lower(cuefile);
	if(strstr(cuefile, ".cue")) {
		printf("type=cue\n");
		isCue = 1;
	}
	if(strstr(cuefile, ".ccd")) {
		printf("type=ccd\n");
		isCcd = 1;
	}
	if(strstr(cuefile, ".nrg")) {
		printf("type=nrg\n");
		isNrg = 1;
	}

	if(isCue || isCcd){
		if (!((cuef = fopen(cuefile, "r")))) {
			fprintf(stderr, "Could not open file %s: %s\n", cuefile, strerror(errno));
			return 2;
		}
		
		if(isCue){
			printf("Reading the CUE file:\n");
			/* We don't really care about the first line. */
			/* gho update: we care, get bin path from here */
			while (TRUE) {
				if (!fgets(s, CUELLEN, cuef)) {
					fprintf(stderr, "Could not read first line from %s: %s\n", cuefile, strerror(errno));
					return 3;
				}
				str2lower(s);
				if(!strncmp(s, "file", 4)) break;
			}
		}

		BOOL found = FALSE;
		if(isCue){
			char *q = strchr(s, '"');
			binfile = q + 1;
			q = strchr(binfile, '"');
			*q = 0;
			if (strlen(binfile)) {
				FILE *ftest = fopen(binfile, "r");
				if(ftest != NULL){
					fclose(ftest);
					found = TRUE;
					printf("data file: %s\n", binfile);
				}
			}
		}

		if(!found){
			binfile = strdup(cuefile);
			p = binfile + strlen(binfile) - 4;
			if(isCue){
				if(strstr(s, ".bin")) strcpy(p, ".bin");
				//if(strstr(s, ".BIN")) strcpy(p, ".bin");
				if(strstr(s, ".img")) strcpy(p, ".img");
				//if(strstr(s, ".IMG")) strcpy(p, ".img");
			}
			if(isCcd){
				strcpy(p, ".img");
			}
			printf("data file: \"%s\"\n", binfile);
		}

	}

	if(isNrg){
		binfile = strdup(cuefile);
	}
	
	if (!((binf = fopen(binfile, READBINARYMODE)))) {
		fprintf(stderr, "Could not open BIN %s: %s\n", binfile, strerror(errno));
		return 2;
	}
	
	if(isCue){
		i = 0;
		while (fgets(s, CUELLEN, cuef)) {
			while ((p = strchr(s, '\r')) || (p = strchr(s, '\n')))
				*p = '\0';
			
			if ((p = strstr(s, "TRACK"))) {
				printf("\nTrack ");
				if (!(p = strchr(p, ' '))) {
					fprintf(stderr, "... ouch, no space after TRACK.\n");
					continue;
				}
				p++;
				if (!(t = strchr(p, ' '))) {
					fprintf(stderr, "... ouch, no space after track number.\n");
					continue;
				}
				*t = '\0';
			
				prevtrack = track;
				if (!(track = (track_t *)malloc(sizeof(struct track_t)))) {
					fprintf(stderr, "main(): malloc() failed, out of memory\n");
					exit(4);
				}
				*prevp = track;
				prevp = &track->next;
				track->next = NULL;
				track->num = atoi(p);
			
				p = t + 1;
				printf("%2d: %-12.12s ", track->num, p);
				track->modes = strdup(p);
				track->extension = NULL;
				track->mode = 0;
				track->audio = 0;
				track->bsize = track->bstart = -1;
				track->bsize = -1;
				track->startsect = track->stopsect = -1;
			
				gettrackmode(track, p);
			
			} else if ((p = strstr(s, "INDEX"))) {
				if (!(p = strchr(p, ' '))) {
					printf("... ouch, no space after INDEX.\n");
					continue;
				}
				p++;
				if (!(t = strchr(p, ' '))) {
					printf("... ouch, no space after index number.\n");
					continue;
				}
				*t = '\0';
				t++;
				idx = atoi(p);
				printf(" %s %s", p, t);
				track->startsect = time2frames(t);
				track->start = track->startsect * SECTLEN;
				if (verbose)
					printf(" (startsect %ld ofs %ld)", track->startsect, track->start);
				if ((prevtrack) && (prevtrack->stopsect < 0)) {
					prevtrack->stopsect = track->startsect;
					prevtrack->stop = track->start - 1;
				}
			}
		}
	
		if (track) {
			fseek(binf, 0, SEEK_END);
			track->stop = ftell(binf);
			track->stopsect = track->stop / SECTLEN;
		}
	
		printf("\n\n");
	}
	
	if(isCcd){
		i = 0;
		while (fgets(s, CUELLEN, cuef)) {
			while ((p = strchr(s, '\r')) || (p = strchr(s, '\n')))
				*p = '\0';
			
			if ((p = strstr(s, "[TRACK"))) {
				printf("\nTrack ");
				if (!(p = strchr(p, ' '))) {
					fprintf(stderr, "... ouch, no space after TRACK.\n");
					continue;
				}
				p++;
				if (!(t = strchr(p, ']'))) {
					fprintf(stderr, "... ouch, no closure after track number.\n");
					continue;
				}
				*t = '\0';
			
				prevtrack = track;
				if (!(track = (track_t *)malloc(sizeof(struct track_t)))) {
					fprintf(stderr, "main(): malloc() failed, out of memory\n");
					exit(4);
				}
				*prevp = track;
				prevp = &track->next;
				track->next = NULL;
				track->num = atoi(p);
			
				p = t + 1;
				printf("%2d: ", track->num);
				track->modes = strdup(p);
				track->extension = NULL;
				track->mode = 0;
				track->audio = 0;
				track->bsize = track->bstart = -1;
				track->bsize = -1;
				track->startsect = track->stopsect = -1;
						
			} else if ((p = strstr(s, "MODE"))) {

				if (!(p = strchr(p, '='))) {
					printf("... ouch, no equal sign after MODE.\n");
					continue;
				}
				p++;
				track->mode = atoi(p);
				switch(track->mode){
					case 0: 
						gettrackmode(track, "AUDIO"); 
						break;
					case 1:
					case 2:
						gettrackmode(track, "MODE2/2352"); // ???
						break;
				}
				printf("%-12.12s ", sMode(track->mode));

			} else if ((p = strstr(s, "INDEX"))) {
				if (!(p = strchr(p, ' '))) {
					printf("... ouch, no space after INDEX.\n");
					continue;
				}
				p++;
				if (!(t = strchr(p, '='))) {
					printf("... ouch, no equal sign after index number.\n");
					continue;
				}
				*t = '\0';
				t++;
				idx = atoi(p);
				printf(" %s %s", p, t);
				track->startsect = atoi(t);
				track->start = track->startsect * SECTLEN;
				if (verbose)
					printf(" (startsect %ld ofs %ld)", track->startsect, track->start);
				if ((prevtrack) && (prevtrack->stopsect < 0)) {
					prevtrack->stopsect = track->startsect;
					prevtrack->stop = track->start - 1;
				}
			}
		}
	
		if (track) {
			fseek(binf, 0, SEEK_END);
			track->stop = ftell(binf);
			track->stopsect = track->stop / SECTLEN;
		}
	
		printf("\n\n");
	}

	if(isNrg){
		unsigned char b[80];
		long offset;
		long size;
		if (fseek(binf, -12, SEEK_END) == -1) { 
			printf("Error %d in fseek END-12\n", GetLastError());
			return 1; 
		}
		if (fread(b, 12, 1, binf) != 1) { 
			printf("Error %d while reading nrg header\n", GetLastError());
			return 1; 
		}
		if (b[0] != 'N' || b[1] != 'E' || b[2] != 'R' || b[3] != '5') {
			printf("Unrecognized nrg file\n");
			return 1;
		}

		offset = g64(b+4);
		printf("offset of first chunk: %lu (0x%8.8lx)\n", offset, offset);
		if (fseek(binf, offset, SEEK_SET) == -1) { 
			printf("Error %d in fseek %d\n", GetLastError(), offset);
			return 1; 
		}
		if (fread(b, 8, 1, binf) != 1) { 
			printf("Error %d in fread\n", GetLastError());
			return 1; 
		}
		size = g32(b+4);
		printf("first chunk: %c%c%c%c (size %u)\n", b[0], b[1], b[2], b[3], size);

		while(true){
			offset += size + 8;
			if (fseek(binf, offset, SEEK_SET) == -1) { 			
				printf("Error %d in fseek @%d\n", GetLastError(), offset);
				return 1; 
			}
			if (fread(b, 8, 1, binf) != 1) { 
				printf("Error %d in fread\n", GetLastError());
				return 1; 
			}
			size = g32(b+4);
			printf("chunk: %c%c%c%c (size %u)\n", b[0], b[1], b[2], b[3], size);

			b[4] = 0;

			if (!strcmp((const char *)b, "SINF")) {
				int val;
				if (fread(b, 4, 1, binf) != 1) {
					printf("Error %d in fread\n", GetLastError());
					return 1; 
				}
				val = g32(b);
				printf("# tracks = %d\n", val);
			} else if (!strcmp((const char *)b, "DAOX")) {
				int i;
				int tmin, tmax;
				if (fread(b, 22, 1, binf) != 1) {
					printf("Error %d in fread\n", GetLastError());
					return 1; 
				}
				tmin = b[20];
				tmax = b[21];
				printf("first track %d last track %d\n", tmin, tmax);
				for (i = tmin; i <= tmax; i++) {
					unsigned long tstart, tend;
					unsigned long pregap;
					unsigned int mode;
					unsigned int sector_size;
					if (fread(b, 42, 1, binf) != 1) { 
						printf("Error %d in fread\n", GetLastError());
						return 1; 
					}
					tstart = g64(b+10+4+4+8);
					tend = g64(b+10+4+4+8+8);
					pregap = g64(b+10+4+4);
					mode = g32(b+10+4);
					sector_size = g32(b+10);
					printf("  track %d: start %lu end %lu mode %8.8x sect %u gap %lu\n",
					i, tstart, tend, mode, sector_size, pregap);
#ifdef BCHUNKDEBUG
					// save_track(binf, i, tstart, tend);
#endif
					// update linked list

					prevtrack = track;
					if (!(track = (track_t *)malloc(sizeof(struct track_t)))) {
						fprintf(stderr, "main(): malloc() failed, out of memory\n");
						exit(4);
					}
					*prevp = track;
					prevp = &track->next;
					track->next = NULL;
					// set values
					track->start = tstart;
					track->startsect = (track->start / SECTLEN);
					track->stop = tend;
					track->stopsect = (track->stop / SECTLEN);
					track->num = i;				
					//track->modes = strdup(p);
					track->extension = NULL;
					//track->audio = 1;
					switch(mode){
						case 0x07000001: 
							gettrackmode(track, "AUDIO"); 
							break;
						case 0x02000001: // Tzar.nrg
						case 0x06000001: // Asghan.nrg
						case 0x00000001: // Imperialism.nrg
							gettrackmode(track, "MODE1/2352"); // ???
							break;
					}
					track->bsize = SECTLEN;
					// ???
				}
			} 
			else if (!strcmp((const char *)b, "CDTX")) {
				int ss = size;
				int track = -1;
				int pos = ftell(binf);
				while (ss > 0) {
				if (fread(b, 18, 1, binf) != 1) { 
					printf("Error %d in fread\n", GetLastError());
					return 1; 
				}
				printf("type %2.2x %2.2x %2.2x %2.2x %c%c%c%c%c%c%c%c%c%c%c%c\n",
				b[0], b[1], b[2], b[3],
				b[4] == 0 ? '*' : b[4], b[5] == 0 ? '*' : b[5],
				b[6] == 0 ? '*' : b[6], b[7] == 0 ? '*' : b[7],
				b[8] == 0 ? '*' : b[8], b[9] == 0 ? '*' : b[9],
				b[10] == 0 ? '*' : b[10], b[11] == 0 ? '*' : b[11],
				b[12] == 0 ? '*' : b[12], b[13] == 0 ? '*' : b[13],
				b[14] == 0 ? '*' : b[14], b[15] == 0 ? '*' : b[15]);
				ss -= 18;
			}
			fseek(binf, pos, SEEK_SET);
			ss = size;
			/* we suppose titles in order: album title, track 1, track 2, ... */
			while (ss > 0) {
				int i;
				if (fread(b, 18, 1, binf) != 1) {
					printf("Error %d in fread\n", GetLastError());
					return 1; 
				}
				if (b[0] != 0x80) { 
					ss -= 18; 
					continue; 
				}
				if (track == -1) { 
					printf("Album title: "); 
					track = 0; 
				}
				for (i = 4; i < 16; i++) {
					if (b[i] == 0) printf("\nTrack %d: ", ++track);
					else printf("%c", b[i]);
				}
				ss -= 18;
			}
			printf("\n");
			} else if (!strcmp((const char *)b, "END!")) break;
		}
	}

	if(!listonly) {
		printf("Writing tracks:\n\n");
		for (track = tracks; (track); track = track->next){
			printf("track %d start=%d stop=%d blocksize=%d ext=%s audio=%d\n",
				track->num, track->start, track->stop, track->bsize, track->extension, track->audio);
			if(ignoredata && !track->audio) continue;
			writetrack(binf, track, basefile);

			if(encodemp3){
				extern int compress_mp3(char *, char *, int, int, int);
				char wavfname[MAX_PATH+1];
				char mp3fname[MAX_PATH+1];
				sprintf(wavfname, "%s%2.2d.wav", basefile, track->num);
				sprintf(mp3fname, "%s%2.2d.mp3", basefile, track->num);
				compress_mp3(wavfname, mp3fname, 44100, 128, 2);
				DeleteFile(wavfname);
			}
			if(encodeogg){
				extern int ogg_encode(char *, char *);
				char cdrfname[MAX_PATH + 1];
				char oggfname[MAX_PATH + 1];
				sprintf(cdrfname, "%s%2.2d.cdr", basefile, track->num);
				sprintf(oggfname, "%s%2.2d.ogg", basefile, track->num);
				ogg_encode(cdrfname, oggfname);
				DeleteFile(cdrfname);
			}
		}
	}
		
	if(binf) fclose(binf);
	if(cuef) fclose(cuef);
	
	return 0;
}
