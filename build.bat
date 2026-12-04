@echo off
echo Building LabKeeper...
g++ -std=c++17 -Wall -Wextra src/main.cpp src/common/common.cpp src/common/auth.cpp src/admin/admin.cpp src/assistant/assistant.cpp src/student/student.cpp -o LabKeeper.exe
if %errorlevel% neq 0 (
    echo Build failed!
    pause
    exit /b 1
)
echo Build succeeded! Run LabKeeper.exe to start.
