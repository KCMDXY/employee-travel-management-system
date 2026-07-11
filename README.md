# 员工出差管理系统 v2.0.1

## 项目概述

员工出差管理系统是一个基于 **C++ 后端（MVC架构）** 和 **HTML/CSS/JavaScript 前端** 的 Web 应用程序，用于管理员工出差相关的业务流程。系统分为员工端和管理员端两个子系统，无需登录功能，直接访问对应入口即可使用。

**最新特性**：
- ✨ 粒子特效动态背景
- 🎨 杂志风格排版设计
- 📊 可视化统计图表（柱状图、饼图）
- 📥 CSV 批量导入员工信息
- 🔍 精确/模糊高级查询
- 📱 响应式布局设计
- 🎯 图标按钮式导航栏

## 技术栈

| 层次 | 技术 | 说明 |
| --- | --- | --- |
| 后端 | C++ | 业务逻辑处理 |
| HTTP服务器 | cpp-httplib | 轻量级HTTP库 |
| 数据库 | MySQL 8.0+ | 数据存储 |
| 数据库驱动 | MySQL Connector/C | C API连接库 |
| 架构模式 | MVC | 模型-视图-控制器 |
| 前端 | HTML5 | 页面结构 |
| 样式 | CSS3 | 现代样式、动画、粒子特效 |
| 图标 | Lucide Icons | 矢量图标库 |
| 字体 | Google Fonts | Playfair Display、Inter、JetBrains Mono |
| 图表 | CSS纯手绘 | 柱状图、饼图可视化 |

## 项目结构

```
员工出差管理系统v2.0.1/
├── backend/                    # C++后端代码（MVC架构）
│   ├── main.cpp               # 主程序入口、路由注册
│   ├── database.h/cpp         # 数据库连接封装
│   ├── httplib.h/cpp          # HTTP服务器库
│   ├── server.h               # 服务器配置
│   ├── build.bat              # 编译脚本
│   ├── run.bat                # 运行脚本
│   ├── server.exe             # 编译后的可执行文件
│   ├── libmysql.dll           # MySQL动态链接库
│   ├── libcrypto-3-x64.dll    # OpenSSL加密库
│   ├── libssl-3-x64.dll       # OpenSSL SSL库
│   ├── controller/            # 控制器层
│   │   ├── admin_controller.h/cpp    # 管理员端业务处理
│   │   └── employee_controller.h/cpp # 员工端业务处理
│   ├── model/                 # 模型层
│   │   ├── employee_model.h/cpp      # 员工数据模型
│   │   └── trip_model.h/cpp          # 出差数据模型
│   └── view/                  # 视图层
│       ├── layout.h/cpp              # 页面布局模板
│       ├── admin_view.h/cpp          # 管理员端页面渲染
│       └── employee_view.h/cpp       # 员工端页面渲染
├── frontend/                  # 前端资源
│   ├── css/                   # 样式文件
│   │   └── style.css          # 通用样式（粒子特效、卡片、表单等）
│   ├── admin/                 # 管理员端静态页面
│   │   ├── index.html         # 管理控制台首页
│   │   ├── employees.html     # 员工管理页面
│   │   ├── approvals.html     # 申请审批页面
│   │   ├── tasks.html         # 任务管理页面
│   │   ├── query.html         # 高级查询页面
│   │   └── statistics.html    # 统计分析页面
│   └── employee/              # 员工端静态页面
│       ├── index.html         # 员工工作台首页
│       ├── profile.html       # 个人信息页面
│       ├── notifications.html # 出差通知页面
│       ├── apply.html         # 出差申请页面
│       └── task_confirm.html  # 任务确认页面
├── database/                  # 数据库脚本
│   ├── create_tables.sql      # 创建表结构（5张表）
│   ├── create_triggers.sql    # 创建触发器（3个）
│   ├── create_triggers.py     # Python触发器创建脚本
│   └── init_data.sql          # 初始化测试数据
├── 启动服务器.bat             # 一键启动脚本（推荐）
├── 导入员工测试数据.xlsx       # 员工数据导入示例文件
└── README.md                  # 项目说明文档
```

## 环境要求

| 软件 | 版本 | 说明 |
| --- | --- | --- |
| MySQL Server | 8.0+ | 数据库服务（安装路径：`C:\Program Files\MySQL\MySQL Server 8.0`） |
| MinGW-w64 | 8.1.0+ | C++编译器 |
| MySQL Connector/C | 8.0+ | C API驱动（已包含libmysql.dll） |

## 运行步骤

### 第一步：启动MySQL服务

确保MySQL服务已启动。可以通过以下方式检查：

```powershell
services.msc
```

在服务列表中找到 `MySQL80`，确保其状态为 **正在运行**。

### 第二步：创建数据库并执行初始化脚本

```powershell
# 登录MySQL（密码为123456）
"C:\Program Files\MySQL\MySQL Server 8.0\bin\mysql.exe" -u root -p123456

# 创建数据库
CREATE DATABASE business_trip_system DEFAULT CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

# 退出MySQL
exit

# 执行表结构创建脚本
"C:\Program Files\MySQL\MySQL Server 8.0\bin\mysql.exe" -u root -p123456 business_trip_system < database/create_tables.sql

# 执行触发器创建脚本
python database/create_triggers.py

# 执行初始化数据脚本
"C:\Program Files\MySQL\MySQL Server 8.0\bin\mysql.exe" -u root -p123456 business_trip_system < database/init_data.sql
```

### 第三步：确认数据库连接配置

数据库连接信息已在 `backend/main.cpp` 中配置：

- **主机**: localhost
- **用户名**: root
- **密码**: 123456
- **数据库**: business_trip_system
- **端口**: 3306

如需修改密码，请编辑 `backend/main.cpp` 文件第180行的 `db.connect` 函数调用。

### 第四步：编译项目（如需重新编译）

进入 `backend` 目录，运行编译脚本：

```powershell
cd backend
.\build.bat
```

编译成功后会生成 `server.exe` 文件。

**注意**：编译脚本已配置MySQL路径为 `C:\Program Files\MySQL\MySQL Server 8.0`，无需手动修改。

### 第五步：启动服务器

**方法一：双击启动（推荐）**

双击项目根目录下的 `启动服务器.bat` 文件。

**方法二：命令行启动**

```powershell
cd "E:\微信download中心\信息系统综合设计课设\员工出差管理系统v2.0.1\backend"
.\server.exe
```

服务器启动成功后会显示：
```
Database connected successfully
Server running on http://localhost:8080
```

### 第六步：访问系统

打开浏览器，访问以下地址：

| 页面 | 地址 | 说明 |
| --- | --- | --- |
| 首页 | http://localhost:8080 | 系统入口，选择员工端或管理员端 |
| 员工端 | http://localhost:8080/employee | 员工功能入口 |
| 管理员端 | http://localhost:8080/admin | 管理员功能入口 |

## 使用说明

### 员工端功能

| 功能 | 路径 | 说明 |
| --- | --- | --- |
| 工作台 | /employee | 员工端首页，快速操作入口 |
| 个人信息管理 | /employee/profile | 查询和修改个人基本信息 |
| 出差通知查询 | /employee/notifications | 查看出差通知及阅读状态 |
| 出差申请 | /employee/apply | 提交出差申请单 |
| 出差任务确认 | /employee/task_confirm | 确认任务、完成任务 |

### 管理员端功能

| 功能 | 路径 | 说明 |
| --- | --- | --- |
| 控制台 | /admin | 管理员端首页，功能模块概览 |
| 员工信息管理 | /admin/employee | 添加、修改、删除员工 |
| 部门信息管理 | /admin/department | 添加、修改、删除部门 |
| 出差申请审批 | /admin/application | 审批员工出差申请 |
| 出差任务管理 | /admin/trip | 制定、指派、管理出差任务 |
| 员工批量导入 | /admin/import | CSV批量导入员工信息 |
| 高级查询 | /admin/query | 精确/模糊查询员工和出差信息 |
| 统计分析 | /admin/statistics | 可视化统计图表分析 |

### Excel批量导入使用方法

### 步骤

1. 访问 `http://localhost:8080/admin/import` 进入批量导入页面
2. 点击上传区域或拖拽 Excel 文件（`.xlsx` / `.xls`）到虚线框内
3. 系统自动解析文件并显示预览（最多 20 行），确认数据无误
4. 点击 **导入数据** 按钮提交
5. 页面显示导入结果：成功 / 失败条数

### Excel 文件格式要求

列顺序（共 10 列）

| 序号 | 字段     | 说明               | 必填 |
| ---- | -------- | ------------------ | ---- |
| 1    | 工号     | 员工唯一标识       | 是   |
| 2    | 姓名     | -                  | 是   |
| 3    | 性别     | 男 / 女            | 是   |
| 4    | 部门编号 | 必须已存在于部门表 | 是   |
| 5    | 职位     | -                  | 是   |
| 6    | 身份证号 | 会校验唯一性       | 否   |
| 7    | 薪资账号 | -                  | 是   |
| 8    | 公务卡号 | -                  | 否   |
| 9    | 联系电话 | -                  | 否   |
| 10   | 邮箱     | -                  | 否   |

**注意**：

- **第一行为列标题**，内容不限，不会被导入

- **部门编号** 必须已存在于部门表中（初始化数据：D001 技术部、D002 市场部、D003 人事部）

- **每条记录至少包含 8 个字段**（前 8 列必填），不足 8 列的行会导入失败

- **重复工号** 自动执行更新操作，覆盖已有信息（姓名、性别、部门、职位）

- **身份证号** 在数据库中有唯一约束，重复会导入失败

- 系统在 **浏览器端** 解析 Excel 文件（使用 SheetJS 库），不会上传原始 Excel 文件到服务器

  **示例数据**

  | 工号 | 姓名 | 性别 | 部门编号 | 职位       | 身份证号           | 薪资账号            | 公务卡号            | 联系电话    | 邮箱                                              |
  | ---- | ---- | ---- | -------- | ---------- | ------------------ | ------------------- | ------------------- | ----------- | ------------------------------------------------- |
  | E006 | 赵八 | 男   | D001     | 测试工程师 | 123456789012345678 | 6222021234567890123 | 6222021234567890124 | 13800138006 | [zhaoba@company.com](mailto:zhaoba@company.com)   |
  | E007 | 钱九 | 女   | D002     | 财务主管   | 123456789012345679 | 6222021234567890125 | 6222021234567890126 | 13800138007 | [qianjiu@company.com](mailto:qianjiu@company.com) |

## 数据库表结构

### department（部门表）

| 字段 | 类型 | 约束 | 说明 |
| --- | --- | --- | --- |
| dept_id | VARCHAR(20) | PRIMARY KEY | 部门编号 |
| dept_name | VARCHAR(50) | NOT NULL, UNIQUE | 部门名称 |
| dept_manager | VARCHAR(20) | FOREIGN KEY | 部门负责人工号 |

### employee（员工表）

| 字段 | 类型 | 约束 | 说明 |
| --- | --- | --- | --- |
| emp_id | VARCHAR(20) | PRIMARY KEY | 工号 |
| emp_name | VARCHAR(50) | NOT NULL | 姓名 |
| emp_gender | VARCHAR(10) | NOT NULL | 性别 |
| dept_id | VARCHAR(20) | FOREIGN KEY | 部门编号 |
| emp_position | VARCHAR(50) | NOT NULL | 职位 |
| emp_id_card | VARCHAR(18) | UNIQUE | 身份证号 |
| emp_salary_account | VARCHAR(50) | NOT NULL | 薪资账号 |
| emp_business_card | VARCHAR(50) | | 公务卡号 |
| emp_phone | VARCHAR(20) | | 联系电话 |
| emp_email | VARCHAR(100) | | 邮箱 |

### business_trip（出差任务表）

| 字段 | 类型 | 约束 | 说明 |
| --- | --- | --- | --- |
| trip_id | VARCHAR(30) | PRIMARY KEY | 出差编号 |
| trip_location | VARCHAR(100) | NOT NULL | 出差地点 |
| trip_start_time | DATETIME | NOT NULL | 开始时间 |
| trip_end_time | DATETIME | NOT NULL | 结束时间 |
| emp_id | VARCHAR(20) | FOREIGN KEY | 出差人工号 |
| trip_description | TEXT | | 任务描述 |
| trip_status | VARCHAR(20) | NOT NULL | 状态：待确认/进行中/已完成 |

### trip_application（出差申请表）

| 字段 | 类型 | 约束 | 说明 |
| --- | --- | --- | --- |
| app_id | VARCHAR(30) | PRIMARY KEY | 申请编号 |
| emp_id | VARCHAR(20) | FOREIGN KEY | 申请人工号 |
| app_location | VARCHAR(100) | NOT NULL | 出差地点 |
| app_start_time | DATETIME | NOT NULL | 开始时间 |
| app_end_time | DATETIME | NOT NULL | 结束时间 |
| app_reason | TEXT | NOT NULL | 申请理由 |
| app_status | VARCHAR(20) | NOT NULL | 状态：待审批/已批准/已驳回 |
| app_opinion | TEXT | | 审批意见 |
| app_submit_time | DATETIME | | 提交时间 |

### trip_notification（出差通知表）

| 字段 | 类型 | 约束 | 说明 |
| --- | --- | --- | --- |
| notify_id | VARCHAR(30) | PRIMARY KEY | 通知编号 |
| trip_id | VARCHAR(30) | FOREIGN KEY | 出差编号 |
| notify_content | TEXT | NOT NULL | 通知内容 |
| notify_send_time | DATETIME | NOT NULL | 发送时间 |
| notify_read_status | TINYINT | NOT NULL | 阅读状态：0未阅读/1已阅读 |

## 触发器说明

| 触发器名称 | 触发事件 | 功能 |
| --- | --- | --- |
| trg_dept_manager_update | AFTER UPDATE ON employee | 更新员工信息时，同步更新部门负责人引用 |
| trg_application_approved | AFTER UPDATE ON trip_application | 出差申请批准时，自动创建出差任务 |
| trg_trip_create_notify | AFTER INSERT ON business_trip | 创建出差任务时，自动发送出差通知 |

## 测试数据

### 部门数据

| 部门编号 | 部门名称 | 负责人 |
| --- | --- | --- |
| D001 | 技术部 | E001 |
| D002 | 市场部 | E002 |
| D003 | 人事部 | E003 |

### 员工数据

| 工号 | 姓名 | 性别 | 部门 | 职位 | 联系电话 |
| --- | --- | --- | --- | --- | --- |
| E001 | 张三 | 男 | D001 | 高级工程师 | 13800138001 |
| E002 | 李四 | 女 | D002 | 市场经理 | 13800138002 |
| E003 | 王五 | 男 | D003 | 人事主管 | 13800138003 |
| E004 | 赵六 | 女 | D001 | 软件工程师 | 13800138004 |
| E005 | 钱七 | 男 | D002 | 销售代表 | 13800138005 |

## 修改记录

| 修改时间 | 修改内容 | 修改位置 |
| --- | --- | --- |
| 2026-07-11 | 数据库密码从 `qwe123` 修改为 `123456` | backend/main.cpp |
| 2026-07-11 | MySQL路径从 `D:\Program Files\MySQL\` 修改为 `C:\Program Files\MySQL\` | backend/build.bat |
| 2026-07-11 | MySQL路径从 `D:\PROGRA~1\MySQL\` 修改为 `C:\PROGRA~1\MySQL\` | 启动服务器.bat |

## 注意事项

1. **MySQL密码**：默认密码为 `123456`，如需修改请编辑 `backend/main.cpp`
2. **字符集**：数据库使用UTF-8字符集，确保连接编码正确
3. **端口占用**：如果端口8080被占用，请释放端口或修改代码中的端口号
4. **运行目录**：服务器必须在 `backend` 目录下运行，否则CSS文件无法加载
5. **动态链接库**：确保 `libmysql.dll`、`libcrypto-3-x64.dll`、`libssl-3-x64.dll` 与 `server.exe` 在同一目录下
6. **前端资源**：CSS文件位于 `../frontend/css/style.css`，服务器启动时会自动加载

## 课程设计要求完成情况

| 要求 | 状态 | 说明 |
| --- | --- | --- |
| 用户管理（员工类、管理员类） | ✅ | 两个独立子系统 |
| 员工信息管理（增删改查） | ✅ | 完整CRUD操作 |
| 员工信息批量导入 | ✅ | CSV文件导入 |
| 出差管理（任务制定、指派、通知） | ✅ | 完整出差流程 |
| 出差申请审批 | ✅ | 审批流程管理 |
| 查询模块（精确、模糊） | ✅ | 高级查询功能 |
| 统计模块（可视化） | ✅ | 柱状图、饼图、趋势图 |
| 数据库设计（3NF规范） | ✅ | 5张表，符合3NF |
| 外键约束 | ✅ | 表间外键关联 |
| 触发器（至少2个） | ✅ | 3个触发器 |
| 可视化界面 | ✅ | 粒子特效、杂志排版 |
| 无需登录功能 | ✅ | 直接访问两个子系统 |

## 常见问题

### Q1: 编译失败，提示找不到mysql头文件？

**解决**：确保MySQL安装路径为 `C:\Program Files\MySQL\MySQL Server 8.0`，或修改 `build.bat` 中的 `-I` 路径参数。

### Q2: 运行时提示找不到动态链接库？

**解决**：确保 `libmysql.dll`、`libcrypto-3-x64.dll`、`libssl-3-x64.dll` 与 `server.exe` 在同一目录下。

### Q3: 网页显示空白或CSS不生效？

**解决**：检查服务器是否在 `backend` 目录下运行，确保CSS文件路径正确。

### Q4: 数据库连接失败？

**解决**：
1. 检查MySQL服务是否启动
2. 确认用户名和密码正确（默认密码为 `123456`）
3. 确认数据库 `business_trip_system` 已创建

### Q5: 启动服务器.bat双击后崩溃？

**解决**：
1. 检查MySQL服务是否启动
2. 确认 `backend` 目录下存在 `server.exe` 和必要的DLL文件
3. 确认数据库密码正确（已修改为 `123456`）
