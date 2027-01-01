Watcom Virtual Size PE Fix v1.1
(c) CTPAX-X Team 2009,2017
http://www.CTPAX-X.org/

This tool fixes zeroed Virtual Size of PE sections in programs written in old
Watcom C++ to avoid error "Program.exe is not a valid Win32 application."
on Windows NT and newer operation systems.
Also patches Microsoft Visual C++ 6 programs where IAT in different section
than import causes 0xC0000005 (EXCEPTION_ACCESS_VIOLATION) error on startup.

DO NOT FORGET TO BACKUP YOUR FILES BEFORE USING THIS TOOL!
THIS PROGRAM IS PROVIDED AS-IS, WITHOUT ANY WARRANTY!


Version history:
v1.1
- rewritten from scratch in C
- add support for misplaced IAT

v1.0
- first public release
