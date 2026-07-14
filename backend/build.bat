@echo off
echo 正在编译员工出差管理系统（MVC架构）...

g++ -std=c++11 -I. -I"D:\Program Files\MySQL\MySQL Server 8.0\include" -L"D:\Program Files\MySQL\MySQL Server 8.0\lib" -o server.exe main.cpp database.cpp httplib.cpp ^
    model\employee_model.cpp model\trip_model.cpp ^
    view\layout.cpp view\employee_view.cpp view\admin_view.cpp ^
    controller\employee_controller.cpp controller\admin_controller.cpp ^
    utils\security_utils.cpp utils\input_validator.cpp utils\logger.cpp ^
    -lmysql -lws2_32

if %errorlevel% equ 0 (
    echo 编译成功！
    echo 生成的可执行文件：server.exe
) else (
    echo 编译失败！
)

pause
