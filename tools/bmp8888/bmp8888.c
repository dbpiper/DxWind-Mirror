#define  _CRT_SECURE_NO_WARNINGS
#include "windows.h"
#include "stdio.h"
#include "string.h"
#include "stdlib.h"
#include "ctype.h"

#define MAX_HEXDUMP 64
#define DEFAULT_HEXDUMP 16

char *hexdump(unsigned char *Buffer, int len)
{
	static char sHexBuffer[3*MAX_HEXDUMP+12];
	char *s;
	int iMaxI;
	if(!Buffer) return "(NULL)";
	s=sHexBuffer;
	iMaxI = len;
	if(iMaxI > MAX_HEXDUMP) iMaxI = MAX_HEXDUMP;
	for (int i=0; i<iMaxI; i++){
		sprintf(s, "%02.2X,", Buffer[i]); 
		s += 3;
	}
	*(--s)=0; // eliminate last comma
	if(len > iMaxI) strcpy(s, ",...");
	return sHexBuffer;
}

char *asciidump(unsigned char *Buffer, int len)
{
	static char sAsciiBuffer[MAX_HEXDUMP+12];
	char *s;
	if(!Buffer) return "(NULL)";
	strcpy(sAsciiBuffer, " | ");
	s=&sAsciiBuffer[3];
	for (int i=0; i<len; i++){
		char c = Buffer[i];
		*s++ = isprint(c) ? c : '.';
	}
	*s=0; // add string terminator
	return sAsciiBuffer;
}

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

void bmp8888(char *path)
{
	BITMAPFILEHEADER fileheader;
	BITMAPINFOHEADER ih;
	LPBITMAPINFOHEADER lpbi;
	char outpath[MAX_PATH+1];
	FILE *out;
	char buf[32];
	int seek = 0;
	int len;
	int toread;
	BOOL getfirstpixel = TRUE;
	unsigned char transparentcolor[3];
	printf("--------\n");
	printf("bmpswap: %s\n", path);
	printf("--------\n");
	FILE *f = fopen(path, "rb");
	if(f == NULL) return;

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

	if(ih.biBitCount != 24) {
		printf("wrong format\n");
		fclose(f);
		return;
	}
	else {
		strcpy(outpath, path);
		if(strlen(outpath) > 4) outpath[strlen(outpath)-4] = 0;
		sprintf_s(outpath, MAX_PATH, "%s.8888.bmp", outpath);
		out = fopen(outpath, "w+b");
		if(out == NULL) {
			printf("error: open path=\"%s\" err=%d\n", outpath, GetLastError());
			return;
		}
	
		if(ih.biClrUsed) toread = 4 * ih.biClrUsed;
		else toread = 0x1 << ih.biBitCount;

		ih.biBitCount = 32;
		// ih.biSizeImage = (ih.biSizeImage / 3) * 2;
		int rowWidth = ((ih.biBitCount *  ih.biWidth) + 31) / 32 ;
		ih.biSizeImage = rowWidth * ih.biHeight;
		ih.biCompression = BI_BITFIELDS;
		v4extra.bV4RedMask =   0x000000FF;
		v4extra.bV4GreenMask = 0x0000FF00;
		v4extra.bV4BlueMask =  0x00FF0000;
		v4extra.bV4AlphaMask = 0xFF000000;

		fwrite(&fileheader, sizeof(BITMAPFILEHEADER), 1, out); 
		fwrite(&ih, sizeof(BITMAPINFOHEADER), 1, out);
		fwrite(&v4extra, sizeof(v4extra), 1, out);

		//fseek(f, sizeof(BITMAPFILEHEADER) + ih.biSize, SEEK_SET);
	}
	printf("--------\n");

	long seekptr;
	seekptr = ftell(f);

	unsigned char green, blue, red, alpha;
	unsigned char pixbuf[3];
	DWORD pixel;
	long kount = 0;
	while(1){
		if(fread(pixbuf, 1, 3, f) != 3) break;
		if(getfirstpixel){
			memcpy(transparentcolor, pixbuf, 3);
			printf("transparent color = R%02.2xG%02.2xB%02.2x\n", pixbuf[2], pixbuf[1], pixbuf[0]); 
			getfirstpixel = FALSE;
		}
		if(feof(f)) break;
		kount++;
		red = pixbuf[2];
		green = pixbuf[1];
		blue = pixbuf[0];
		alpha = memcmp(pixbuf, transparentcolor, 3) ? 0xFF : 0x00;
		pixel = red | (green << 8) | (blue << 16) | (alpha << 24); 
		fwrite((char *)&pixel, 1, 4, out);
		if(!(kount % 256)) printf(".");
	}

	// update the file header
	seekptr = ftell(out);
	fileheader.bfSize = seekptr;
	fileheader.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + sizeof(v4extra);
	fseek(out, 0, SEEK_SET);
	fwrite(&fileheader, sizeof(BITMAPFILEHEADER), 1, out);

	// close all
	fclose(f);
	fclose(out);
}

int main(int argc, char *argv[])
{
	char *bmpfile;
	if(argc == 1){
		printf("bmp8888: (c)gho 2020\n"
			"syntax: bmp8888 paths ...\n");
		exit(0);
	}
	for (int i=1; i<argc; i++) {
		bmpfile = argv[i];
		bmp8888(bmpfile);
	}
}