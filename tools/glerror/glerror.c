#include "Glu.h"
#include "stdio.h"

//const GLubyte* gluErrorString(GLenum errorCode);

int main(int argc, char *argv[])
{
	for (int i=1; i<argc; i++){
		GLenum errCode = atoi(argv[i]);
		const GLubyte *errString;
		errString = (errCode == GL_NO_ERROR) ? "no error" : (char *)gluErrorString(errCode);
		printf("OpenGL error %d: %s\n", errCode, errString);
	}
}
