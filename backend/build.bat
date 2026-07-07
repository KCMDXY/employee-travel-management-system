@echo off
echo 正在编译员工出差管理系统...

g++ -std=c++11 -I. -I"D:\Program Files\MySQL\MySQL Server 8.0\include" -L"D:\Program Files\MySQL\MySQL Server 8.0\lib" -o server.exe main.cpp database.cpp httplib.cpp employee_handler.cpp admin_handler.cpp -lmysql -lws2_32

if %errorlevel% equ 0 (
    echo 编译成功！
    echo 生成的可执行文件：server.exe
) else (
    echo 编译失败！
)

pause
