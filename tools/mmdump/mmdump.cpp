#define  _CRT_SECURE_NO_WARNINGS
#include "windows.h"
#include "MMSystem.h"
#include "stdio.h"
#include "string.h"
#include "stdlib.h"
#include "ctype.h"

char *mmErrorString(MMRESULT err)
{
	char *syserr[] = {
		"NOERROR", "ERROR", "BADDEVICEID", "NOTENABLED", "ALLOCATED", "INVALHANDLE",
		"NODRIVER", "NOMEM", "NOTSUPPORTED", "BADERRNUM", "INVALFLAG", "INVALPARAM",
		"HANDLEBUSY", "INVALIDALIAS", "BADDB", "KEYNOTFOUND", "READERROR", "WRITEERROR",
		"DELETEERROR", "VALNOTFOUND", "NODRIVERCB", "MOREDATA"};
	char *waverr[] = {
		"BADFORMAT", "STILLPLAYING", "UNPREPARED", "SYNC"};
	char *miderr[] = {
		"UNPREPARED", "STILLPLAYING", "NOMAP", "NOTREADY", "NODEVICE", "INVALIDSETUP",
		"BADOPENMODE", "DONT_CONTINUE"};
	char *mixerr[] = {
		"INVALLINE", "INVALCONTROL", "INVALVALUE"};
	char *mioerr[] = {
		"BASE", "FILENOTFOUND", "OUTOFMEMORY", "CANNOTOPEN", "CANNOTCLOSE", "CANNOTREAD",
		"CANNOTWRITE", "CANNOTSEEK", "CANNOTEXPAND", "CHUNKNOTFOUND", "UNBUFFERED", "PATHNOTFOUND",
		"ACCESSDENIED", "SHARINGVIOLATION", "NETWORKERROR", "TOOMANYOPENFILES", "INVALIDFILE"};
	char *mcierr[] = {
		"BASE", "INVALID_DEVICE_ID", "?", "UNRECOGNIZED_KEYWORD", "?", "UNRECOGNIZED_COMMAND",
		"HARDWARE", "INVALID_DEVICE_NAME", "OUT_OF_MEMORY", "DEVICE_OPEN", "CANNOT_LOAD_DRIVER", "MISSING_COMMAND_STRING",
		"PARAM_OVERFLOW", "MISSING_STRING_ARGUMENT", "BAD_INTEGER", "PARSER_INTERNAL", "DRIVER_INTERNAL", "MISSING_PARAMETER",
		"UNSUPPORTED_FUNCTION", "FILE_NOT_FOUND", "DEVICE_NOT_READY", "INTERNAL", "DRIVER", "CANNOT_USE_ALL",
		"MULTIPLE", "EXTENSION_NOT_FOUND", "OUTOFRANGE", "?", "FLAGS_NOT_COMPATIBLE", "?",
		"FILE_NOT_SAVED", "DEVICE_TYPE_REQUIRED", "DEVICE_LOCKED", "DUPLICATE_ALIAS", "BAD_CONSTANT", "MUST_USE_SHAREABLE",
		"MISSING_DEVICE_NAME", "BAD_TIME_FORMAT", "NO_CLOSING_QUOTE", "DUPLICATE_FLAGS", "INVALID_FILE", "NULL_PARAMETER_BLOCK",
		"UNNAMED_RESOURCE", "NEW_REQUIRES_ALIAS", "NOTIFY_ON_AUTO_OPEN", "NO_ELEMENT_ALLOWED", "NONAPPLICABLE_FUNCTION", "ILLEGAL_FOR_AUTO_OPEN",
		"FILENAME_REQUIRED", "EXTRA_CHARACTERS", "DEVICE_NOT_INSTALLED", "GET_CD", "SET_CD", "SET_DRIVE",
		"DEVICE_LENGTH", "DEVICE_ORD_LENGTH", "NO_INTEGER", "?", "?", "?",
		"?", "?", "?", "?", "WAVE_OUTPUTSINUSE", "WAVE_SETOUTPUTINUSE",
		"WAVE_INPUTSINUSE", "WAVE_SETINPUTINUSE", "WAVE_OUTPUTUNSPECIFIED", "WAVE_INPUTUNSPECIFIED", "WAVE_OUTPUTSUNSUITABLE", "WAVE_SETOUTPUTUNSUITABLE",
		"WAVE_INPUTSUNSUITABLE", "WAVE_SETINPUTUNSUITABLE", "?", "?", "?", "?",
		"?", "?", "SEQ_DIV_INCOMPATIBLE", "SEQ_PORT_INUSE", "SEQ_PORT_NONEXISTENT", "SEQ_PORT_MAPNODEVICE",
		"SEQ_PORT_MISCERROR", "SEQ_TIMER", "SEQ_PORTUNSPECIFIED", "SEQ_NOMIDIPRESENT", "?", "?",
		"NO_WINDOW", "CREATEWINDOW", "FILE_READ", "FILE_WRITE", "NO_IDENTITY"};

	if((err >= MMSYSERR_NOERROR) && (err <= MMSYSERR_LASTERROR)) return syserr[err];
	if((err >= WAVERR_BASE) && (err <= WAVERR_LASTERROR)) return waverr[err-WAVERR_BASE];
	if((err >= MIDIERR_BASE) && (err <= MIDIERR_LASTERROR)) return miderr[err-MIDIERR_BASE];
	if((err >= MIXERR_BASE) && (err <= MIXERR_LASTERROR)) return mixerr[err-MIXERR_BASE];
	if(err == TIMERR_NOCANDO) return "NOCANDO";
	if(err == TIMERR_STRUCT) return "STRUCT";
	if((err >= MMIOERR_BASE) && (err <= MMIOERR_INVALIDFILE)) return mioerr[err-MMIOERR_BASE];
	if((err >= MCIERR_BASE) && (err <= MCIERR_NO_IDENTITY)) return mcierr[err-MCIERR_BASE];
	return "???";
}

static char *sControlType(DWORD t)
{
	char *p;
	switch(t){
		case MIXERCONTROL_CONTROLTYPE_CUSTOM: p="CUSTOM"; break;
		case MIXERCONTROL_CONTROLTYPE_BOOLEANMETER: p="BOOLEANMETER"; break;
		case MIXERCONTROL_CONTROLTYPE_SIGNEDMETER: p="SIGNEDMETER"; break;
		case MIXERCONTROL_CONTROLTYPE_PEAKMETER: p="PEAKMETER"; break;
		case MIXERCONTROL_CONTROLTYPE_UNSIGNEDMETER: p="UNSIGNEDMETER"; break;
		case MIXERCONTROL_CONTROLTYPE_BOOLEAN: p="BOOLEAN"; break;
		case MIXERCONTROL_CONTROLTYPE_ONOFF: p="ONOFF"; break;
		case MIXERCONTROL_CONTROLTYPE_MUTE: p="MUTE"; break;
		case MIXERCONTROL_CONTROLTYPE_MONO: p="MONO"; break;
		case MIXERCONTROL_CONTROLTYPE_LOUDNESS: p="LOUDNESS"; break;
		case MIXERCONTROL_CONTROLTYPE_STEREOENH: p="STEREOENH"; break;
		case MIXERCONTROL_CONTROLTYPE_BASS_BOOST: p="BASS_BOOST"; break;
		case MIXERCONTROL_CONTROLTYPE_BUTTON: p="BUTTON"; break;
		case MIXERCONTROL_CONTROLTYPE_DECIBELS: p="DECIBELS"; break;
		case MIXERCONTROL_CONTROLTYPE_SIGNED: p="SIGNED"; break;
		case MIXERCONTROL_CONTROLTYPE_UNSIGNED: p="UNSIGNED"; break;
		case MIXERCONTROL_CONTROLTYPE_PERCENT: p="PERCENT"; break;
		case MIXERCONTROL_CONTROLTYPE_SLIDER: p="SLIDER"; break;
		case MIXERCONTROL_CONTROLTYPE_PAN: p="PAN"; break;
		case MIXERCONTROL_CONTROLTYPE_QSOUNDPAN: p="QSOUNDPAN"; break;
		case MIXERCONTROL_CONTROLTYPE_FADER: p="FADER"; break;
		case MIXERCONTROL_CONTROLTYPE_VOLUME: p="VOLUME"; break;
		case MIXERCONTROL_CONTROLTYPE_BASS: p="BASS"; break;
		case MIXERCONTROL_CONTROLTYPE_TREBLE: p="TREBLE"; break;
		case MIXERCONTROL_CONTROLTYPE_EQUALIZER: p="EQUALIZER"; break;
		case MIXERCONTROL_CONTROLTYPE_SINGLESELECT: p="SINGLESELECT"; break;
		case MIXERCONTROL_CONTROLTYPE_MUX: p="MUX"; break;  
		case MIXERCONTROL_CONTROLTYPE_MULTIPLESELECT: p="MULTIPLESELECT"; break;
		case MIXERCONTROL_CONTROLTYPE_MIXER: p="MIXER"; break;
		case MIXERCONTROL_CONTROLTYPE_MICROTIME: p="MICROTIME"; break;
		case MIXERCONTROL_CONTROLTYPE_MILLITIME: p="MILLITIME"; break;
		default: p="?"; break;
	}
	return p;
}

static char *sControl(DWORD t)
{
	static char s[80];
	strcpy(s, "");
	if(t & MIXERCONTROL_CONTROLF_DISABLED) strcat(s, "DISABLED+");
	if(t & MIXERCONTROL_CONTROLF_MULTIPLE) strcat(s, "MULTIPLE+");
	if(t & MIXERCONTROL_CONTROLF_UNIFORM) strcat(s, "UNIFORM+");
	if(strlen(s)) s[strlen(s)-1]=0;
	return s;
}

void dumpControl(int c, HMIXER mixerHandle, LPMIXERCONTROL lpmixerControl)
{
	MMRESULT err;	

	printf("\t\tControl[%d]:\n"
		"\t\t\tControlId=%#x\n"
		"\t\t\tszName=\"%s\"\n"
		"\t\t\tszShortName=\"%s\"\n"
		"\t\t\tBounds(min/max)=(%d/%d)\n"
		"\t\t\tcMultipleItems=%d\n"
		"\t\t\tdwControlType=%#x(%s)\n"
		"\t\t\tfdwControl=%#x(%s)\n",
		c,
		lpmixerControl->dwControlID,
		lpmixerControl->szName,
		lpmixerControl->szShortName,
		lpmixerControl->Bounds.dwMinimum,
		lpmixerControl->Bounds.dwMaximum,
		lpmixerControl->cMultipleItems,
		lpmixerControl->dwControlType, 
		sControlType(lpmixerControl->dwControlType),
		lpmixerControl->fdwControl,
		sControl(lpmixerControl->fdwControl)
		);

	MIXERCONTROLDETAILS_UNSIGNED value;
	MIXERCONTROLDETAILS          mixerControlDetails;
	mixerControlDetails.cbStruct = sizeof(MIXERCONTROLDETAILS);
	mixerControlDetails.dwControlID = lpmixerControl->dwControlID;
	mixerControlDetails.cChannels = 1;
	/* This is always 0 except for a MIXERCONTROL_CONTROLF_MULTIPLE control */
	mixerControlDetails.cMultipleItems = 0;
	/* Give mixerGetControlDetails() the address of the
	   MIXERCONTROLDETAILS_UNSIGNED struct into which to return the value */
	mixerControlDetails.paDetails = &value;
	/* Tell mixerGetControlDetails() how big the MIXERCONTROLDETAILS_UNSIGNED is */
	mixerControlDetails.cbDetails = sizeof(MIXERCONTROLDETAILS_UNSIGNED);
	err = mixerGetControlDetails((HMIXEROBJ)mixerHandle, &mixerControlDetails, MIXER_GETCONTROLDETAILSF_VALUE);
	if(err) {
		printf("ERROR: mixerGetControlDetails err=%#x(%s)\n", err, mmErrorString(err));
	}
	else {
		printf("\t\t\tvalue=%d\n", value);
	}
}

void dumpLines(HMIXER mixerHandle, UINT destinations)
{
	MMRESULT err;	
	//for (UINT i = 0; i < mixcaps.cDestinations; i++){
	for (UINT i = 0; i < destinations; i++){
		MIXERLINE     mixerline;
		MIXERCONTROL       mixerControlArray[10];
		MIXERLINECONTROLS  mixerLineControls;
		LPMIXERCONTROL	   lpmixerControl;

		mixerline.cbStruct = sizeof(MIXERLINE);
		mixerline.dwDestination = i;

		err = mixerGetLineInfo((HMIXEROBJ)mixerHandle, &mixerline, MIXER_GETLINEINFOF_DESTINATION);
		if (err) {
			printf("ERROR: mixerGetLineInfo err=%#x(%s)\n", err, mmErrorString(err));
		}
		else {
			printf("Destination[%d]: dwLineID=%#x szName=\"%s\"\n", i, mixerline.dwLineID, mixerline.szName);

			mixerLineControls.cbStruct = sizeof(MIXERLINECONTROLS);
			mixerLineControls.cControls = (mixerline.cControls > 10) ? 10: mixerline.cControls;
			mixerLineControls.dwLineID = 0xFFFF0000;
			mixerLineControls.pamxctrl = &mixerControlArray[0];
			mixerLineControls.cbmxctrl = sizeof(MIXERCONTROL);
			printf("\tSource[DEFAULT]: dwLineID=%#x szName=\"%s\"\n", mixerline.dwLineID, mixerline.szName);

			/* Retrieve info on all controls for this line simultaneously */
			if ((err = mixerGetLineControls((HMIXEROBJ)mixerHandle, &mixerLineControls, MIXER_GETLINECONTROLSF_ALL))){
				/* An error */
				printf("ERROR: mixerGetLineControls err=%#x(%s)\n", err, mmErrorString(err));
			}
			else {
				lpmixerControl = mixerLineControls.pamxctrl;
				for (UINT c = 0; c < mixerLineControls.cControls; c++, lpmixerControl++)
					dumpControl(c, mixerHandle, lpmixerControl);
			}

			/* Print out the name of each source line in this destination */
			int numSrc = mixerline.cConnections;
			for (int n = 0; n < numSrc; n++){
				mixerline.cbStruct = sizeof(MIXERLINE);
				mixerline.dwDestination = i;
				mixerline.dwSource = n;

				err = mixerGetLineInfo((HMIXEROBJ)mixerHandle, &mixerline, MIXER_GETLINEINFOF_SOURCE);
				if (err) {
					printf("ERROR: mixerGetLineInfo err=%#x(%s)\n", err, mmErrorString(err));
				}
				else {
					printf("\tSource[%d]: dwLineID=%#x szName=\"%s\"\n", n, mixerline.dwLineID, mixerline.szName);

					mixerLineControls.cbStruct = sizeof(MIXERLINECONTROLS);
					mixerLineControls.cControls = (mixerline.cControls > 10) ? 10: mixerline.cControls;
					mixerLineControls.dwLineID = mixerline.dwLineID;
					mixerLineControls.pamxctrl = &mixerControlArray[0];
					mixerLineControls.cbmxctrl = sizeof(MIXERCONTROL);

					/* Retrieve info on all controls for this line simultaneously */
					if ((err = mixerGetLineControls((HMIXEROBJ)mixerHandle, &mixerLineControls, MIXER_GETLINECONTROLSF_ALL))){
						/* An error */
						printf("ERROR: mixerGetLineControls err=%#x(%s)\n", err, mmErrorString(err));
					}
					else {
						lpmixerControl = mixerLineControls.pamxctrl;
						for (UINT c = 0; c < mixerLineControls.cControls; c++, lpmixerControl++)
							dumpControl(c, mixerHandle, lpmixerControl);
					}
				}
			}
		}
	}
}

void dumpMixer(UINT mixIdx)
{
	HMIXER        mixerHandle;
	MIXERCAPS     mixcaps;
	MMRESULT err;	

	printf("\nmixer#%d:\n", mixIdx);

	/* Get info about the next device */
	err = mixerGetDevCaps(mixIdx, &mixcaps, sizeof(MIXERCAPS));
	if (err) {
		printf("ERROR: mixerGetDevCaps err=%#x(%s)\n", err, mmErrorString(err));
	}
	else {
		/* Display its ID number and name */
		printf("szPname=\"%s\"\n", mixcaps.szPname);
		printf("cDestinations=%d\n", mixcaps.cDestinations);
	}

	/* Open the mixer associated with the default
	   Audio/MIDI card in the computer */
	err = mixerOpen(&mixerHandle, mixIdx, 0, 0, MIXER_OBJECTF_MIXER);
	if (err) {
		printf("ERROR: mixerOpen err=%#x(%s)\n", err, mmErrorString(err));
	}
	else {
		dumpLines(mixerHandle, mixcaps.cDestinations);
	}

	mixerClose(mixerHandle);
}

void dumpAux(int auxIdx)
{
	AUXCAPS auxcaps;
	MMRESULT err;	
	DWORD volume;

	printf("\naux#%d:\n", auxIdx);

	/* Get info about the next device */
	err = auxGetDevCaps(auxIdx, &auxcaps, sizeof(AUXCAPS));
	if (err) {
		printf("ERROR: auxGetDevCaps err=%#x(%s)\n", err, mmErrorString(err));
	}
	else {
		WORD tech = auxcaps.wTechnology;
		DWORD sup = auxcaps.dwSupport;
		printf("\tszPname=\"%s\"\n", auxcaps.szPname);
		printf("\twMid=\"%#x\"\n", auxcaps.wMid);
		printf("\twPid=\"%#x\"\n", auxcaps.wPid);
		printf("\tvDriverVersion=%#x\n", auxcaps.vDriverVersion);
		printf("\twTechnology=%#x(%s)\n", 
			tech,
			tech == AUXCAPS_AUXIN ? "AUXIN" : (tech == AUXCAPS_CDAUDIO ? "CDAUDIO" : "??"));
		printf("dwSupport=%#x(%s)\n", 
			sup,
			sup == AUXCAPS_LRVOLUME ? "LRVOLUME" : (sup == AUXCAPS_VOLUME ? "VOLUME" : "??"));
		//printf("wReserved1: \"%%x\"\n", auxcaps.wReserved1);
	}

	err = auxGetVolume(auxIdx, &volume);
	if (err) {
		printf("ERROR: auxGetVolume err=%#x(%s)\n", err, mmErrorString(err));
	}
	else {
		printf("\tvolume=%x\n", volume);
	}
}

void dumpWaveIn(int winIdx)
{
	WAVEINCAPS wincaps;
	MMRESULT err;	

	printf("\nwaveIn#%d:\n", winIdx);

	/* Get info about the next device */
	err = waveInGetDevCaps(winIdx, &wincaps, sizeof(WAVEINCAPS));
	if (err) {
		printf("ERROR: waveInGetDevCaps err=%#x(%s)\n", err, mmErrorString(err));
	}
	else {
		printf("\tszPname=\"%s\"\n", wincaps.szPname);
		printf("\twMid=\"%#x\"\n", wincaps.wMid);
		printf("\twPid=\"%#x\"\n", wincaps.wPid);
		printf("\tvDriverVersion=%#x\n", wincaps.vDriverVersion);
		printf("\twChannels=%d\n", wincaps.wChannels);
	}
}

void dumpWaveOut(int woutIdx)
{
	WAVEOUTCAPS woutcaps;
	MMRESULT err;	

	printf("\nwaveOut#%d:\n", woutIdx);

	/* Get outfo about the next device */
	err = waveOutGetDevCaps(woutIdx, &woutcaps, sizeof(WAVEOUTCAPS));
	if (err) {
		printf("ERROR: waveOutGetDevCaps err=%#x(%s)\n", err, mmErrorString(err));
	}
	else {
		printf("\tszPname=\"%s\"\n", woutcaps.szPname);
		printf("\twMid=\"%#x\"\n", woutcaps.wMid);
		printf("\twPid=\"%#x\"\n", woutcaps.wPid);
		printf("\tvDriverVersion=%#x\n", woutcaps.vDriverVersion);
		printf("\twChannels=%d\n", woutcaps.wChannels);
	}
}

int main(int argc, char *argv[])
{
	int mixCount = mixerGetNumDevs();
	printf("mixers: %d\n", mixCount);

	for (int mixIdx=0; mixIdx<mixCount; mixIdx++){
		dumpMixer(mixIdx);
	}

	printf("\n");
	int auxCount = auxGetNumDevs();
	printf("aux: %d\n", auxCount);
	for (int auxIdx=0; auxIdx<auxCount; auxIdx++){
		dumpAux(auxIdx);
	}

	printf("\n");
	int waveInCount = waveInGetNumDevs();
	printf("waveIn: %d\n", waveInCount);
	for (int waveInIdx=0; waveInIdx<waveInCount; waveInIdx++){
		dumpWaveIn(waveInIdx);
	}

	printf("\n");
	int waveOutCount = waveOutGetNumDevs();
	printf("waveOut: %d\n", waveOutCount);
	for (int waveOutIdx=0; waveOutIdx<waveOutCount; waveOutIdx++){
		dumpWaveOut(waveOutIdx);
	}
	//pause ...
	getchar();
}
