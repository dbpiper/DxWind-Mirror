#include "stdio.h"
#include "string.h"
#include "stdlib.h"
#include "ctype.h"

int main(int argc, char *argv[])
{
	char *shortText = "short";
	char *longText = "longlonglonglong";
	printf("1: short=\"%s\" long=\"%s\"\n", shortText, longText);
	printf("2: short=\"%8s\" long=\"%8s\"\n", shortText, longText);
	printf("3: short=\"%.8s\" long=\"%.8s\"\n", shortText, longText);
	printf("4: short=\"%8.8s\" long=\"%8.8s\"\n", shortText, longText);
	printf("5: short=\"%-8s\" long=\"%-8s\"\n", shortText, longText);
	printf("6: short=\"%.-8s\" long=\"%.-8s\"\n", shortText, longText);
	printf("7: short=\"%-8.-8s\" long=\"%-8.-8s\"\n", shortText, longText);
	printf("6: short=\"%-8.8s\" long=\"%-8.8s\"\n", shortText, longText);
}