#include <stdio.h>

void buildwav()
{
	unsigned char wavfile[44] = {
		'R', 'I', 'F', 'F', '$', '\0', '\0', '\0', 
		'W', 'A', 'V', 'E', 'f', 'm', 't', ' ',
		0x10, 0, 0, 0, 1, 0, 1, 0, 
		0x44, 0xAC, 0, 0, 0x88, 0x58, 1, 0, 
		2, 0, 0x10, 0, 'd', 'a', 't', 'a', 
		0, 0, 0, 0
	};

	FILE *fwav = fopen("winmm.wav", "rb");
	if(fwav != NULL){
		// the file exists
		fclose(fwav);
		return;
	}

	fwav = fopen("winmm.wav", "wb");
	fwrite(wavfile, 1, sizeof(wavfile), fwav);
	fclose(fwav);
}

