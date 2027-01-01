#include <windows.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>
#include <tchar.h>

void syntax()
{
    printf("\nsyntax: bgrep [-r|-m|-c|-a|-j] -h<val>|-u<val>|<val> <path> ...\n");
    printf("\n");
    printf("-r\trecurse directories\n");
    printf("-m\treport only matching files\n");
    printf("-c\tcase insensitive search\n");
    printf("-h\tsearch buffer written as hex array\n");
    printf("-u\tsearch for unicode string\n");
    printf("-a\treport whole matching ASCII string\n");
    printf("-j\treport whole matching ASCII/Shift-JIS string\n");
    exit(0);
}

int recursive=0;
int matching=0;
int caseinsensitive=0;
int dumpsasciistring=0;
int dumpsshjisstring=0;

unsigned char *htos(unsigned char *);
unsigned char *utos(unsigned char *, int *);
static void bgrep(char *path, unsigned char *, int, int);
static void showasciistring(FILE *);
static void showshjisstring(FILE *);

int main(int argc, char *argv[])
{
    int argi;
    unsigned char *s;
    int slen=0;


    printf("bgrep - binary grep by GHO v01.02 (c)2011,2025\n");
    if (argc < 3) syntax();

    for (argi=1; argi<argc; ++argi)
    {
        if (argv[argi][0]!='-') break;
        switch (argv[argi][1])
        {
        case 'h':
            s=htos(&argv[argi][2]);
            slen=strlen(&argv[argi][2])/2;
            break;
        case 'u':
            s=utos(&argv[argi][2],&slen);
            break;
        case 'r':
            recursive=1;
            break;
        case 'm':
            matching=1;
            break;
        case 'c':
            caseinsensitive=1;
            break;
        case 'a':
            dumpsshjisstring=0;
            dumpsasciistring=1;
            break;
        case 'j':
            dumpsasciistring=0;
            dumpsshjisstring=1;
            break;
        default:
            syntax();
            break;
        }
    }

    if (slen==0)
    {
        s=argv[argi];
        slen=strlen(argv[argi]);
        ++argi;
    }

    for (; argi<argc; ++argi) bgrep(argv[argi], s, slen, caseinsensitive);
}

static void bgrep(char *path, unsigned char *s, int slen, int ci)
{
    unsigned char *p;
    int c;
    struct _stat buf;
    int result;

    if (ci)
    {
        int i; char *c;
        for(i=0; i<slen; i++)
        {
            c = &s[i];
            if (*c>='a' && *c<='z') *c += 'A'-'a';
        }
    }

    p = s;
    result = _stat( path, &buf );
    if( result != 0 )
    {
        perror( path );
        switch (errno)
        {
        case ENOENT:
            printf("File not found.\n");
            break;
        case EINVAL:
            printf("Invalid parameter to _stat.\n");
            break;
        default:
            /* Should never be reached. */
            printf("Unexpected error in _stat.\n");
        }
        return;
    }
    //printf("st_mode=%d\n",buf.st_mode);
    if (buf.st_mode & _S_IFDIR)
    {
        if (!matching) printf("dir  : %s\n",path);
        if (!recursive)
        {
            return;
        }
        else
        {
            char szDir[MAX_PATH+1];
            char szFile[MAX_PATH+1];
            HANDLE hFind = INVALID_HANDLE_VALUE;
            WIN32_FIND_DATA ffd;

            strncpy(szDir, path, MAX_PATH);
            strncat(szDir, "\\*", MAX_PATH);
            szDir[MAX_PATH]=0; // you never know...
            hFind = FindFirstFile(szDir, &ffd);
            if (INVALID_HANDLE_VALUE == hFind)
            {
                perror(szDir);
                return;
            }
            do
            {
                if (!strcmp(ffd.cFileName,".")) continue;
                if (!strcmp(ffd.cFileName,"..")) continue;
                strncpy(szFile, path, MAX_PATH);
                strncat(szFile, "\\", MAX_PATH);
                strncat(szFile, ffd.cFileName, MAX_PATH);
                //printf("recursing to %s, searching=%s\n",szFile, s);
                bgrep(szFile, s, slen, ci);
            }
            while (FindNextFile(hFind, &ffd) != 0);
            FindClose(hFind);
        }

    }
    else
    {
        FILE *in;
        if (!matching) printf("file : %s\n",path);

        in=fopen(path,"rb");
        if (in==NULL)
        {
            perror(path);
            return;
        }
        while ((c=fgetc(in))!=EOF)
        {
            if (ci)
            {
                if (c>='a' && c<='z') c += 'A'-'a';
            }
            if ((unsigned char)c==*p)
            {
                p++;
                if ((p-s)==slen)
                {
                    if (matching)
                    {
                        printf("match: %08X %s", ftell(in)-slen, path);
                    }
                    else
                    {
                        printf("match: %08X", ftell(in)-slen);
                    }
					if (dumpsasciistring) showasciistring(in);
					if (dumpsshjisstring) showshjisstring(in);
					printf("\n");
                    p = s;
                }
            }
            else
            {
                p=s;
            }
        }
        fclose(in);
    }
}

unsigned char *htos(unsigned char *s)
{
    static char hbuf[1024];
    unsigned char *p, *q;
    int len;
    p=s;
    q=hbuf;
    for(len=strlen(s)/2; len; --len)
    {
        char hexx[3];
        int hval;
        memcpy(hexx,p,2);
        hexx[2]=0;
        sscanf(hexx,"%02X",&hval);
        *q=(unsigned char)hval;
        p+=2;
        q++;
    }
    return(hbuf);
}

unsigned char *utos(unsigned char *s, int *ulen)
{
    static char ubuf[1024];
    unsigned char *p, *q;
    int len;
    p=s;
    q=ubuf;
    len=strlen(s);
    *ulen=2*len;
    for(; len; --len)
    {
        *q++=*p;
        *q++=0;
        p++;
    }
    return(ubuf);
}


#define isansi(c) ((c>=' ') && (c<='~'))
#define iskanji(c) ((c>=0x81) && (c<=0x9F))

static void showasciistring(FILE *f)
{
	long seekp;
	int c;
	seekp=ftell(f);
	// search backwards ....
	c=fgetc(f);
	while (1){
		fseek(f, -2, SEEK_CUR);
		c=fgetc(f);
		if (!isansi(c)) break;
	}
	// print forward ...
	printf(" : ");
	while (1){
		c=fgetc(f);
		if (isansi(c))
            fputchar(c);
		else
            break;
	}
	fseek(f, seekp, SEEK_SET);
	return;
}

static void showshjisstring(FILE *f)
{
	long seekp;
	int c1, c2, c;
	seekp=ftell(f);
	// search backwards ....
	c=fgetc(f);
	while (1){
		fseek(f, -3, SEEK_CUR);
		c1=fgetc(f);
		c2=fgetc(f);
		if (iskanji(c1)) {
            fseek(f, -1, SEEK_CUR);
            continue;
		}
		if (isansi(c2)) continue;
		break;
	}
	// print forward ...
	printf(" : ");
	while (1){
		c=fgetc(f);
		if (isansi(c))
            fputchar(c);
		else
		if (iskanji(c)){
		    fputchar(c);
		    fputchar(fgetc(f));
		}
		else
            break;
	}
	fseek(f, seekp, SEEK_SET);
	return;
}
