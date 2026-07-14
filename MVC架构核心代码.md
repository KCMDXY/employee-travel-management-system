# 员工出差管理系统 - MVC架构核心代码

## 一、架构概述

后端采用 **MVC（Model-View-Controller）** 架构模式，代码结构如下：

```
backend/
├── main.cpp              # 程序入口、路由注册
├── server.h              # 服务器全局声明
├── database.cpp/h        # 数据库连接封装（Model层基础）
├── model/
│   ├── employee_model.cpp/h   # 员工数据模型
│   └── trip_model.cpp/h       # 出差业务数据模型
├── view/
│   ├── layout.cpp/h           # 页面布局模板
│   ├── employee_view.cpp/h    # 员工端视图生成
│   └── admin_view.cpp/h       # 管理端视图生成
└── controller/
    ├── employee_controller.cpp/h  # 员工端控制器
    └── admin_controller.cpp/h     # 管理端控制器
```

---

## 二、数据库连接封装（Database）

**database.h** - 数据库操作基类：

```cpp
#ifndef DATABASE_H
#define DATABASE_H

#include <mysql.h>
#include <string>
#include <vector>
#include <map>

class Database {
public:
    bool connect(const std::string& host, const std::string& user, 
                 const std::string& password, const std::string& dbname,
                 unsigned int port = 3306);
    void disconnect();
    
    MYSQL_RES* query(const std::string& sql);
    bool execute(const std::string& sql);
    std::vector<std::map<std::string, std::string>> queryResult(const std::string& sql);
    
    std::string getLastError();
    unsigned long long getInsertId();
    
private:
    MYSQL* conn;
    std::string lastError;
};

extern Database db;

#endif
```

**职责说明**：
- 封装MySQL连接、查询、执行操作
- 提供统一的数据库接口，所有Model通过此类访问数据库
- 全局单例 `db` 供整个应用共享

---

## 三、Model层（数据模型）

### 3.1 员工模型（EmployeeModel）

**employee_model.h**：

```cpp
#ifndef EMPLOYEE_MODEL_H
#define EMPLOYEE_MODEL_H

#include "../database.h"
#include <string>
#include <vector>

// 员工档案数据结构
struct EmployeeData {
    std::string emp_id, emp_name, emp_gender, dept_id;
    std::string emp_position, emp_id_card, emp_salary_account;
    std::string emp_business_card, emp_phone, emp_address, emp_email;
};

class EmployeeModel {
public:
    EmployeeData getById(const std::string& empId);
    bool exists(const std::string& empId);
    bool updateContact(const std::string& empId,
                       const std::string& phone,
                       const std::string& email,
                       const std::string& address);
    std::vector<EmployeeData> getAll();
    bool add(const EmployeeData& emp);
    bool update(const EmployeeData& emp);
    bool remove(const std::string& empId);
};

#endif
```

### 3.2 出差业务模型（TripModel）

**trip_model.h**：

```cpp
#ifndef TRIP_MODEL_H
#define TRIP_MODEL_H

#include "../database.h"
#include <string>
#include <vector>

// 出差任务数据结构
struct TripData {
    std::string trip_id, trip_location, trip_start_time;
    std::string trip_end_time, emp_id, trip_description, trip_status;
    std::string emp_name;
};

// 出差申请数据结构
struct ApplicationData {
    std::string app_id, emp_id, app_location, app_start_time;
    std::string app_end_time, app_reason, app_status;
    std::string app_opinion, app_submit_time;
    std::string emp_name, dept_id;
};

class TripModel {
public:
    std::vector<TripData> getTripsByEmpId(const std::string& empId);
    std::vector<TripData> getAllTrips();
    bool addTrip(const TripData& trip);
    bool confirmTask(const std::string& tripId);
    bool completeTask(const std::string& tripId);
    
    std::vector<ApplicationData> getAllApplications();
    bool submitApplication(const std::string& empId,
                           const std::string& location,
                           const std::string& startTime,
                           const std::string& endTime,
                           const std::string& reason);
    bool approveApplication(const std::string& appId, const std::string& status);
};

#endif
```

**职责说明**：
- Model层负责**纯数据操作**，不包含业务逻辑和视图渲染
- 通过封装SQL语句，向Controller提供高层数据访问接口
- 数据结构（struct）作为Model与View之间的传输载体

---

## 四、View层（视图生成）

### 4.1 布局模板（Layout）

**layout.h**：

```cpp
#ifndef LAYOUT_H
#define LAYOUT_H

#include <string>

class Layout {
public:
    static std::string employeeHeader();   // 员工端页面头部
    static std::string adminHeader();      // 管理端页面头部
    static std::string footer();           // 公共页面尾部
};

#endif
```

### 4.2 员工端视图（EmployeeView）

**employee_view.h**：

```cpp
#ifndef EMPLOYEE_VIEW_H
#define EMPLOYEE_VIEW_H

#include "../model/employee_model.h"
#include "../model/trip_model.h"
#include <string>
#include <vector>

class EmployeeView {
public:
    static std::string renderIndex(int deptCount, int empCount,
                                   int tripCount, int pendCount);
    static std::string renderProfile(const EmployeeData& emp,
                                     const TripStats& stats,
                                     const std::string& deptName,
                                     const std::vector<TripData>& recentTrips);
    static std::string renderApplyForm(int totalApps, int pendingApps);
    static std::string renderTaskList(const std::vector<TripData>& trips,
                                      const std::string& empId);
    // ... 其他视图方法
};

#endif
```

### 4.3 管理端视图（AdminView）

**admin_view.h**：

```cpp
#ifndef ADMIN_VIEW_H
#define ADMIN_VIEW_H

#include "../model/employee_model.h"
#include "../model/trip_model.h"
#include <string>
#include <vector>

class AdminView {
public:
    static std::string renderIndex(int deptCount, int empCount,
                                   int pendCount, int tripCount);
    static std::string renderEmployeeList(const std::vector<EmployeeData>& emps);
    static std::string renderAppList(const std::vector<ApplicationData>& apps);
    static std::string renderStatistics(
        const std::vector<std::map<std::string,std::string>>& empStats,
        const std::vector<std::map<std::string,std::string>>& tripStats,
        const std::vector<std::map<std::string,std::string>>& statusStats,
        const std::vector<std::map<std::string,std::string>>& monthStats);
    // ... 其他视图方法
};

#endif
```

**职责说明**：
- View层负责**纯视图生成**，所有方法为静态方法
- 根据Model提供的数据，生成完整的HTML片段
- 不包含业务逻辑判断，只负责数据到HTML的转换

---

## 五、Controller层（控制器）

### 5.1 员工端控制器（EmployeeController）

**employee_controller.h**：

```cpp
#ifndef EMPLOYEE_CONTROLLER_H
#define EMPLOYEE_CONTROLLER_H

#include "../server.h"
#include "../model/employee_model.h"
#include "../model/trip_model.h"

class EmployeeController {
public:
    void index(const httplib::Request& req, httplib::Response& res);
    void profile(const httplib::Request& req, httplib::Response& res);
    void updateProfile(const httplib::Request& req, httplib::Response& res);
    void notifications(const httplib::Request& req, httplib::Response& res);
    void apply(const httplib::Request& req, httplib::Response& res);
    void submitApply(const httplib::Request& req, httplib::Response& res);
    void taskConfirm(const httplib::Request& req, httplib::Response& res);
    void confirmTask(const httplib::Request& req, httplib::Response& res);
    void completeTask(const httplib::Request& req, httplib::Response& res);

private:
    EmployeeModel empModel;
    TripModel tripModel;
};

#endif
```

### 5.2 管理端控制器（AdminController）

**admin_controller.h**：

```cpp
#ifndef ADMIN_CONTROLLER_H
#define ADMIN_CONTROLLER_H

#include "../server.h"
#include "../model/employee_model.h"
#include "../model/trip_model.h"

class AdminController {
public:
    void index(const httplib::Request& req, httplib::Response& res);
    void employeeList(const httplib::Request& req, httplib::Response& res);
    void saveEmployee(const httplib::Request& req, httplib::Response& res);
    void departmentList(const httplib::Request& req, httplib::Response& res);
    void applicationList(const httplib::Request& req, httplib::Response& res);
    void approveApplication(const httplib::Request& req, httplib::Response& res);
    void tripList(const httplib::Request& req, httplib::Response& res);
    void importPage(const httplib::Request& req, httplib::Response& res);
    void importPost(const httplib::Request& req, httplib::Response& res);
    void query(const httplib::Request& req, httplib::Response& res);
    void statistics(const httplib::Request& req, httplib::Response& res);

private:
    EmployeeModel empModel;
    TripModel tripModel;
};

#endif
```

**职责说明**：
- Controller层是**业务逻辑中枢**，负责协调Model和View
- 接收HTTP请求 → 解析参数 → 调用Model获取数据 → 调用View生成HTML → 设置响应
- 不直接操作数据库，也不直接拼接HTML

---

## 六、路由注册与程序入口

**main.cpp** - 核心路由配置：

```cpp
void setup_routes(httplib::Server& server) {
    EmployeeController empCtrl;
    AdminController adminCtrl;

    // 员工端路由：Controller负责解析请求 → 调用Model → 调用View → 返回响应
    server.Get("/employee",                  [&](const auto& req, auto& res) { empCtrl.index(req, res); });
    server.Get("/employee/profile",          [&](const auto& req, auto& res) { empCtrl.profile(req, res); });
    server.Post("/employee/update_profile",  [&](const auto& req, auto& res) { empCtrl.updateProfile(req, res); });
    server.Get("/employee/notifications",    [&](const auto& req, auto& res) { empCtrl.notifications(req, res); });
    server.Get("/employee/apply",            [&](const auto& req, auto& res) { empCtrl.apply(req, res); });
    server.Post("/employee/submit_apply",    [&](const auto& req, auto& res) { empCtrl.submitApply(req, res); });
    server.Get("/employee/task_confirm",     [&](const auto& req, auto& res) { empCtrl.taskConfirm(req, res); });
    server.Post("/employee/confirm_task",    [&](const auto& req, auto& res) { empCtrl.confirmTask(req, res); });

    // 管理端路由
    server.Get("/admin",                     [&](const auto& req, auto& res) { adminCtrl.index(req, res); });
    server.Get("/admin/employee",            [&](const auto& req, auto& res) { adminCtrl.employeeList(req, res); });
    server.Post("/admin/save_employee",      [&](const auto& req, auto& res) { adminCtrl.saveEmployee(req, res); });
    server.Get("/admin/application",         [&](const auto& req, auto& res) { adminCtrl.applicationList(req, res); });
    server.Post("/admin/approve_application",[&](const auto& req, auto& res) { adminCtrl.approveApplication(req, res); });
    server.Get("/admin/statistics",          [&](const auto& req, auto& res) { adminCtrl.statistics(req, res); });
    // ... 更多路由
}

int main() {
    if (!db.connect("localhost", "root", "123456", "business_trip_system", 3306)) {
        std::cerr << "Database connection failed: " << db.getLastError() << std::endl;
        return 1;
    }

    httplib::Server server;
    setup_routes(server);
    server.start("0.0.0.0", 8080);
    return 0;
}
```

---

## 七、MVC架构流程图

```
HTTP Request
      │
      ▼
┌─────────────────────────────────────────┐
│           Controller层                   │
│  ① 解析请求参数                          │
│  ② 调用Model获取/写入数据                │
│  ③ 调用View生成HTML响应                  │
│  ④ 设置HTTP Response                    │
└───────────────────┬─────────────────────┘
                    │
        ┌───────────┴───────────┐
        │                       │
        ▼                       ▼
┌───────────────┐     ┌───────────────────┐
│    Model层    │     │      View层       │
│  数据访问封装  │     │   HTML视图生成    │
│  SQL语句封装   │     │   布局模板渲染    │
│  业务实体定义  │     │   静态方法调用    │
└───────┬───────┘     └───────────────────┘
        │
        ▼
┌───────────────┐
│   Database    │
│  MySQL连接    │
│  查询/执行    │
└───────────────┘
```

---

## 八、架构设计特点

| 特点 | 说明 |
|------|------|
| **职责分离** | Controller只做协调，Model只做数据，View只做渲染 |
| **高内聚低耦合** | 各层独立，修改某一层不影响其他层 |
| **可测试性** | Model可单独测试数据逻辑，View可单独测试渲染效果 |
| **代码复用** | 公共布局通过Layout类复用，相似业务逻辑通过Model复用 |
| **可扩展性** | 新增功能只需添加对应的Controller方法和路由 |
