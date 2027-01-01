@echo off
rem Native Windows Borland C++ 5.0 (BCC32 + TLINK32) build for CHRGAME.DLL (Worldgroup 3.x NT)
if "%BC5%"=="" set BC5=C:\BC5
if "%WGDEV%"=="" set WGDEV=C:\WGDEV
if not exist obj mkdir obj
if not exist out mkdir out
set CFLAGS=-c -3 -Od -k- -a4 -WM -D_RTLDLL -K -w- -DGCWINNT -DSTATIC=static -Dbtvblk=dfablk -DBTVFILE=DFAFILE -DMSGFILE=HMCVFILE -Dfar= -D_far= -D__far= -Dnear= -Dhuge=
for %%f in (CHRGAME LCMOVE LCITEM LCTICK LCCHAR LCUTIL LCWALK LCVARS LCMONST LCHIGH LCSYSOP LCPLAYR LCROOM LCLOOK LCSHOP LCSPELL LCHELP LCLOCK) do (
    %BC5%\BIN\BCC32 %CFLAGS% -I. -I..\SRC -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\%%f.obj ..\SRC\%%f.C
    if errorlevel 1 exit /b 1
)
%BC5%\BIN\BCC32 %CFLAGS% -I. -I..\SRC -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\wg3_compat.obj wg3_compat.c
if errorlevel 1 exit /b 1
%BC5%\BIN\TLINK32 -V3.10 -Tpd -ap -m -s -L%BC5%\LIB %BC5%\LIB\C0D32.OBJ obj\CHRGAME.obj+obj\LCMOVE.obj+obj\LCITEM.obj+obj\LCTICK.obj+obj\LCCHAR.obj+obj\LCUTIL.obj+obj\LCWALK.obj+obj\LCVARS.obj+obj\LCMONST.obj+obj\LCHIGH.obj+obj\LCSYSOP.obj+obj\LCPLAYR.obj+obj\LCROOM.obj+obj\LCLOOK.obj+obj\LCSHOP.obj+obj\LCSPELL.obj+obj\LCHELP.obj+obj\LCLOCK.obj+obj\wg3_compat.obj,out\CHRGAME.DLL,out\CHRGAME.MAP,%BC5%\LIB\CW32MTI.LIB+%BC5%\LIB\IMPORT32.LIB+%WGDEV%\LIB\wgserver.lib+%WGDEV%\LIB\galgsbl.lib+%WGDEV%\LIB\galme.lib,CHRGAME.DEF
if errorlevel 1 exit /b 1
if exist CHRGAME.MSG %WGDEV%\BIN\WGSMSX.EXE CHRGAME.MSG
echo Built out\CHRGAME.DLL
