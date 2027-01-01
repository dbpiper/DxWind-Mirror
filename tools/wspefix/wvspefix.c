#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <windows.h>

#ifdef GCC32HACK
#include "win32gcc.h"
#endif

/*
  http://download.microsoft.com/download/e/b/a/eba1050f-a31d-436b-9281-92cdfeae4b45/pecoff.doc
  http://www.microsoft.com/whdc/system/platform/firmware/PECOFF.mspx
*/

static const CCHAR *strErrorMsg[] = {
  "Done",
  "",
  "",
  "Error: the file size are too small.",
  "Error: not an executable file.",
  "Error: invalid header offset value.",
  "Error: invalid PE (Portable Executable) file.",
  "Error: invalid number of sections (zero).",
  "Error: invalid size of image (zero).",
  "Error: invalid sections header offset.",
  "Error: can not allocate memory for the section headers.",
  "Error: Virtual Size are not zero - already fixed / not a Watcom executable?"
};

int FixVirtSize(HANDLE hFile, BOOL bForce) {
IMAGE_DOS_HEADER dh;
IMAGE_NT_HEADERS nh;
IMAGE_SECTION_HEADER *sh;
DWORD i, sz, dw, *sectlist;
CCHAR name[IMAGE_SIZEOF_SHORT_NAME + 1];
IMAGE_DATA_DIRECTORY idata[2];
BOOL bHasIAT;
  /* check minimal filesize */
  sz = GetFileSize(hFile, NULL);
  if (sz < (sizeof(dh) + sizeof(nh) + sizeof(sh))) {
    return(3);
  }
  /* read and check DOS header */
  ZeroMemory(&dh, sizeof(dh));
  ReadFile(hFile, &dh, sizeof(dh), &dw, NULL);
  if (dh.e_magic != IMAGE_DOS_SIGNATURE) {
    return(4);
  }
  /* check PE header offset */
  if (sz < (dh.e_lfanew + sizeof(nh))) {
    return(5);
  }
  /* read and check PE header */
  SetFilePointer(hFile, dh.e_lfanew, NULL, FILE_BEGIN);
  ZeroMemory(&nh, sizeof(nh));
  ReadFile(hFile, &nh, sizeof(nh), &dw, NULL);
  if ((nh.Signature != IMAGE_NT_SIGNATURE) || (nh.OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR_MAGIC)) {
    return(6);
  }
  if (!nh.FileHeader.NumberOfSections) {
    return(7);
  }
  if (!nh.OptionalHeader.SizeOfImage) {
    return(8);
  }
  /* read section headers */
  i = nh.FileHeader.NumberOfSections * sizeof(sh[0]);
  dw = dh.e_lfanew + (DWORD) IMAGE_FIRST_SECTION(&nh) - ((DWORD) &nh);
  if (sz < (dw + i)) {
    return(9);
  }
  sh = (IMAGE_SECTION_HEADER *) malloc(i);
  if (!sh) {
    return(10);
  }
  sectlist = (DWORD *) malloc(sizeof(sectlist[0]) * (nh.FileHeader.NumberOfSections + 1));
  if (!sh) {
    free(sh);
    return(10);
  }
  SetFilePointer(hFile, dw, NULL, FILE_BEGIN);
  ReadFile(hFile, sh, i, &dw, NULL);
  /* MSVSCPP6: check that IAT exists */
  if ((nh.OptionalHeader.NumberOfRvaAndSizes > IMAGE_DIRECTORY_ENTRY_IAT) &&
      (nh.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IAT].VirtualAddress | nh.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IAT].Size)
    ) {
    bHasIAT = TRUE;
    /* IMAGE_DIRECTORY_ENTRY_IMPORT */
    idata[0].VirtualAddress = nh.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress;
    /* use size as section number */
    idata[0].Size = 0;
    /* IMAGE_DIRECTORY_ENTRY_IAT */
    idata[1].VirtualAddress = nh.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IAT].VirtualAddress;
    /* use size as section number */
    idata[1].Size = 0;
  } else {
    bHasIAT = FALSE;
    ZeroMemory(idata, sizeof(idata[0])*2);
  }
  sz = 0;
  printf("VirtSize SectName\n");
  /* check sections */
  for (i = 0; i < nh.FileHeader.NumberOfSections; i++) {
    /* output current section info */
    ZeroMemory(name, IMAGE_SIZEOF_SHORT_NAME + 1);
    CopyMemory(name, sh[i].Name, IMAGE_SIZEOF_SHORT_NAME);
    printf("%08lX %s\n", sh[i].Misc.VirtualSize, name);
    /* check section VirtualSize */
    sz |= sh[i].Misc.VirtualSize;
    /* sort sections in ascending order of VirtualAddress */
    sectlist[i] = sh[i].VirtualAddress;
    for (dw = i; dw; dw--) {
      if (sectlist[dw] < sectlist[dw - 1]) {
        sectlist[dw] ^= sectlist[dw - 1];
        sectlist[dw - 1] ^= sectlist[dw];
        sectlist[dw] ^= sectlist[dw - 1];
      }
    }
    /* MSVSCPP6 */
    if (bHasIAT) {
      for (dw = 0; dw < 2; dw++) {
        if (
          (sh[i].VirtualAddress <= idata[dw].VirtualAddress) &&
          (idata[dw].VirtualAddress <= (sh[i].VirtualAddress + sh[i].SizeOfRawData))
        ) {
          /* section number where this data located */
          idata[dw].Size = i;
        }
      }
    }
  }
  printf("\n");
  /* last item - size of whole image */
  sectlist[nh.FileHeader.NumberOfSections] = nh.OptionalHeader.SizeOfImage;
  /* need to be patched? */
  if ((!sz) || (bForce)) {
    /* fix VirtualSize in sections */
    for (i = 0; i < nh.FileHeader.NumberOfSections; i++) {
      /* find section in ascending sorted section list */
      for (dw = 0; dw < nh.FileHeader.NumberOfSections; dw++) {
        if (sh[i].VirtualAddress == sectlist[dw]) {
          sh[i].Misc.VirtualSize = sectlist[dw + 1] - sh[i].VirtualAddress;
          break;
        }
      }
    }
    /* write headers back */
    i = nh.FileHeader.NumberOfSections * sizeof(sh[0]);
    SetFilePointer(hFile, -i, NULL, FILE_CURRENT);
    WriteFile(hFile, sh, i, &dw, NULL);
    sz = 0;
  } else {
    sz = 11;
  }
  /* MSVSCPP6:
    1) has IAT
    2) IAT in different section than import
    3) import section doesn't have a write access
  */
  if (
    (bHasIAT) && (idata[0].Size != idata[1].Size) &&
    (!(sh[idata[0].Size].Characteristics & IMAGE_SCN_MEM_WRITE))
  ) {
    /*
      there two possible solution to that bug: remove IAT info or add
      a write access to that section - first one should be safer to do
    */
    nh.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IAT].VirtualAddress = 0;
    nh.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IAT].Size = 0;
    SetFilePointer(hFile, dh.e_lfanew, NULL, FILE_BEGIN);
    WriteFile(hFile, &nh, sizeof(nh), &dw, NULL);
    printf("Patch: IAT nulled since import in different section without write access.\n\n");
  }
  /* cleanup */
  free(sectlist);
  free(sh);
  return(sz);
}

int main(int argc, char *argv[]) {
HANDLE fl;
int r;
  printf("Watcom Virtual Size PE Fix v1.1\n(c) CTPAX-X Team 2009,2017\nhttp://www.CTPAX-X.org/\n\n");
  if ((argc < 2) || (argc > 3)) {
    printf(
      "This tool fixes zeroed Virtual Size of PE sections in programs written in old\n"
      "Watcom C++ to avoid error \"Program.exe is not a valid Win32 application.\"\n"
      "on Windows NT and newer operation systems.\n"
      "Also patches Microsoft Visual C++ 6 programs where IAT in different section\n"
      "than import causes 0xC0000005 (EXCEPTION_ACCESS_VIOLATION) error on startup.\n\n"
    );
    printf(
      "DO NOT FORGET TO BACKUP YOUR FILES BEFORE USING THIS TOOL!\n"
      "THIS PROGRAM IS PROVIDED AS-IS, WITHOUT ANY WARRANTY!\n\n"
      "Usage: wvspefix.exe <filename.exe> [/f]\n"
      "/f - force to fix file even if Virtual Size are not zero.\n\n"
    );
    return(1);
  }
  fl = CreateFile(argv[1], GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
  if (fl == INVALID_HANDLE_VALUE) {
    printf("Error: can''t open input file for read-write.\n\n");
    return(2);
  }
  r = FixVirtSize(fl, (argc == 3));
  CloseHandle(fl);
  printf("%s\n\n", strErrorMsg[r]);
  return(r);
}
