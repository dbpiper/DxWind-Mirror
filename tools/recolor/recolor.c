#define  _CRT_SECURE_NO_WARNINGS
#include "windows.h"
#include "stdio.h"
#include "string.h"
#include "stdlib.h"
#include "ctype.h"

#define MAX_HEXDUMP 64
#define DEFAULT_HEXDUMP 16

static char *sCompression(DWORD c)
{
	static char *cs[] = {
		"BI_RGB","BI_RLE8","BI_RLE4", "BI_BITFIELDS", "BI_JPEG", "BI_PNG", "other" };
	if(c > BI_PNG) return cs[BI_PNG+1];
	return cs[c];
}

#define columns 16
#define asciiflag FALSE

struct {
    DWORD        bV4RedMask;
    DWORD        bV4GreenMask;
    DWORD        bV4BlueMask;
    DWORD        bV4AlphaMask;
} v4extra;

void recolor(char *path, DWORD colorIn, DWORD colorOut)
{
	BITMAPFILEHEADER fileheader;
	BITMAPINFOHEADER ih;
	LPBITMAPINFOHEADER lpbi;
	char outpath[MAX_PATH+1];
	char buf[32];
	int seek = 0;
	int len;
	int kount = 0;
	int replaced = 0;
	FILE *f = fopen(path, "r+b");
	if(f == NULL) {
		printf("error opening %s err=%d\n", path, GetLastError());
		return;
	}

	len=fread(&fileheader, sizeof(BITMAPFILEHEADER), 1, f);
	if(len != 1){
		printf("!! missing file header\n");
		fclose(f);
		return;
	}
	if(strncmp((char *)&fileheader,"BM", 2)){
		printf("!! bad file header - no BM\n");
		fclose(f);
		return;
	}
	printf("size=%d\n", fileheader.bfSize);
	printf("reserved=%d~%d\n", fileheader.bfReserved1, fileheader.bfReserved2);
	printf("offbits=%d\n", fileheader.bfOffBits);

	//fseek(f, 0x0E, SEEK_SET); // -- INFOHEADER
	len=fread(&ih, sizeof(BITMAPINFOHEADER), 1, f);
	if(len != 1){
		printf("!! missing info header\n");
		fclose(f);
		return;
	}
	printf("hdr size=%d\n", ih.biSize);
	printf("img size (W x H)=(%d x %d)\n", ih.biWidth, ih.biHeight);
	printf("planes=%d\n", ih.biPlanes);
	printf("bpp=%d\n", ih.biBitCount);
	printf("compression=%#x(%s)\n", ih.biCompression, sCompression(ih.biCompression));
	if ((ih.biCompression == BI_BITFIELDS) &&
		!((ih.biBitCount == 16) || (ih.biBitCount == 32))){
			printf("!! BI_BITFIELDS compression requires 16 or 32 bpp color depth\n");
	}
	printf("imagesize=%d\n", ih.biSizeImage);
	printf("resolution (X x Y)=(%d x %d)\n", ih.biXPelsPerMeter, ih.biYPelsPerMeter);
	printf("ncolours=%d\n", ih.biClrUsed);
	printf("important colours=%d\n", ih.biClrImportant);

	if (ih.biCompression == BI_BITFIELDS){
		len=fread(&v4extra, sizeof(v4extra), 1, f);
		if(len != 1){
			printf("!! missing bitfields info\n");
			fclose(f);
			return;
		}
		printf("R mask=%#x\n", v4extra.bV4RedMask);
		printf("G mask=%#x\n", v4extra.bV4GreenMask);
		printf("B mask=%#x\n", v4extra.bV4BlueMask);
		printf("A mask=%#x\n", v4extra.bV4AlphaMask);
	}

	long seekptr;
	char pixbuf[4];
	seekptr = ftell(f);
	int bytecount = ih.biBitCount / 8;
	if(bytecount > 4) {
		printf("error: invalid byte count = %d\n", bytecount);
		return;
	}
	while(1){
		memset(pixbuf, 0, sizeof(pixbuf));
		if(fread(pixbuf, 1, bytecount, f) != bytecount) break;
		if(feof(f)) break;
		kount++;
		seekptr = ftell(f);
		if(!memcmp((LPVOID)pixbuf, (LPVOID)&colorIn, bytecount)){
			// replace !!
			fseek(f, -bytecount, SEEK_CUR);
			fwrite(&colorOut, 1, bytecount, f);
			replaced++;
			fseek(f, seekptr, SEEK_SET);
		}
	}
	printf("replaced %d pixels out of %d\n", replaced, kount);
	// close 
	fclose(f);
}

int main(int argc, char *argv[])
{
	char *bmpfile;
	char line[256];
	DWORD colorIn, colorOut;
	if(argc == 1){
		printf("recolor: (c)gho 2022\n"
			"syntax: recolor paths ...\n");
		exit(0);
	}
	printf("target color: 0x");
	gets(line);
	sscanf(line,"%x", &colorIn);
	printf("replaced color: 0x");
	gets(line);
	sscanf(line,"%x", &colorOut);
	printf("replacing %#x -> %#x\n", colorIn, colorOut);
	for (int i=1; i<argc; i++) {
		bmpfile = argv[i];
		recolor(bmpfile, colorIn, colorOut);
	}
}