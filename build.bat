@echo off
cd /d "%~dp0"
g++ D:\DSA\project_1\UI\UI.cpp D:\DSA\project_1\UI\win_title_bar.cpp D:\DSA\project_1\Algorithm\sub_function.cpp D:\DSA\project_1\Algorithm\Algorithm.cpp -I"D:\DSA\project_1\UI\raylib\include" -L"D:\DSA\project_1\UI\raylib\lib" -lraylib -lopengl32 -lgdi32 -lwinmm -ldwmapi -o test.exe
if %errorlevel% neq 0 (
	pause
	exit /b %errorlevel%
)
test.exe
@echo Done!
