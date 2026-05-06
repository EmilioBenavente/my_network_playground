@echo off

set CommonCompilerFlags=-nologo -MTd -GR- -Gm- -EHa- -Od -Oi -WX -W4 -wd4100 -wd4201 -wd4996 -wd4305 -DECB_INTERNAL=1 -DECB_SLOW=1 -DECB_WIN32=1 -Z7 -FC
set CommonLinkerFlags=-incremental:no -opt:ref user32.lib gdi32.lib winmm.lib Ws2_32.lib

IF NOT EXIST ..\..\build mkdir ..\..\build


pushd ..\..\build

del *.pdb > NUL 2> NUL

REM x64 Build
cl %CommonCompilerFlags% -Fmwin32_server.map ..\learn_network_code\code\win32_ecb_server.c /link %CommonLinkerFlags%
cl %CommonCompilerFlags% -Fmwin32_client.map ..\learn_network_code\code\win32_ecb_client.c /link %CommonLinkerFlags%


REM x86 Build
REM cl %CommonCompilerFlags%  ..\learn_network_code\code\win32_ecb_server.c /link -subsystem:windows,5.1 %CommonLinkerFlags%
REM cl %CommonCompilerFlags%  ..\learn_network_code\code\win32_ecb_client.c /link -subsystem:windows,5.1 %CommonLinkerFlags%

popd
