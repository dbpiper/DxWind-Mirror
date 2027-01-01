#include "Windows.h"
#include "stdio.h"

//const GLubyte* gluErrorString(GLenum errorCode);

int main(int argc, char *argv[])
{
	int res;
	HDC hdc = GetDC(GetDesktopWindow());
	printf("desktop hdc=%#x\n", hdc);
	for (int i=1; i<argc; i++){
		char *arg = argv[i];
		if(!strcmp(arg, "NUMCOLORS")){
			res = GetDeviceCaps(hdc, NUMCOLORS);
			printf("NUMCOLORS=%d\n", res);
		}
		if(!strcmp(arg, "HORZSIZE")){
			res = GetDeviceCaps(hdc, HORZSIZE);
			printf("HORZSIZE=%d\n", res);
		}
		if(!strcmp(arg, "VERTSIZE")){
			res = GetDeviceCaps(hdc, VERTSIZE);
			printf("VERTSIZE=%d\n", res);
		}
		if(!strcmp(arg, "HORZRES")){
			res = GetDeviceCaps(hdc, HORZRES);
			printf("HORZRES=%d\n", res);
		}
		if(!strcmp(arg, "VERTRES")){
			res = GetDeviceCaps(hdc, VERTRES);
			printf("VERTRES=%d\n", res);
		}
		if(!strcmp(arg, "BITSPIXEL")){
			res = GetDeviceCaps(hdc, BITSPIXEL);
			printf("BITSPIXEL=%d\n", res); 
		}
		if(!strcmp(arg, "NUMBRUSHES")){
			res = GetDeviceCaps(hdc, NUMBRUSHES);
			printf("NUMBRUSHES=%d\n", res);
		}
		if(!strcmp(arg, "NUMPENS")){
			res = GetDeviceCaps(hdc, NUMPENS);
			printf("NUMPENS=%d\n", res);
		}
		if(!strcmp(arg, "NUMFONTS")){
			res = GetDeviceCaps(hdc, NUMFONTS);
			printf("NUMFONTS=%d\n", res);
		}
		if(!strcmp(arg, "SIZEPALETTE")){
			res = GetDeviceCaps(hdc, SIZEPALETTE);
			printf("SIZEPALETTE=%d\n", res);
		}
		if(!strcmp(arg, "NUMRESERVED")){
			res = GetDeviceCaps(hdc, NUMRESERVED);
			printf("NUMRESERVED=%d\n", res);
		}
		if(!strcmp(arg, "LOGPIXELSX")){
			res = GetDeviceCaps(hdc, LOGPIXELSX);
			printf("LOGPIXELSX=%d\n", res);
		}
		if(!strcmp(arg, "LOGPIXELSY")){
			res = GetDeviceCaps(hdc, LOGPIXELSY);
			printf("LOGPIXELSY=%d\n", res);
		}
		if(!strcmp(arg, "ASPECTX")){
			res = GetDeviceCaps(hdc, ASPECTX);
			printf("ASPECTX=%d\n", res);
		}
		if(!strcmp(arg, "ASPECTY")){
			res = GetDeviceCaps(hdc, ASPECTY);
			printf("ASPECTY=%d\n", res);
		}
		if(!strcmp(arg, "ASPECTXY")){
			res = GetDeviceCaps(hdc, ASPECTXY);
			printf("ASPECTXY=%d\n", res);
		}
	}
}
