echo off
echo "+------------------------------------------------+
echo "|              cdaproxy kit builder              |
echo "+------------------------------------------------+

echo "Ctrl-C to abort the builder"
pause

echo "Clearing project"
del /AH /Q *.suo
del /Q *.user
del /Q *.ncb
del /Q *.aps
del /S /Q .\Release
del /S /Q .\Debug
rmdir .\Release
rmdir .\Debug
pause

echo "Clearing dynamic data"
pause

del /Q .\winmm.log

echo "done!"
pause
exit /B 0
