#include "admin_handler.h"
#include <sstream>

std::string get_admin_header() {
    return R"(<!DOCTYPE html><html lang="zh-CN"><head>
<meta charset="UTF-8"><meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>管理员端 - 员工出差管理系统</title>
<link href="https://fonts.googleapis.com/css2?family=Inter:wght@400;500;600&family=JetBrains+Mono:wght@400;700&family=Playfair+Display:ital,wght@0,400;0,700;1,400&display=swap" rel="stylesheet">
<link rel="stylesheet" href="/css/style.css">
<script src="https://unpkg.com/lucide@latest"></script>
</head><body>
<canvas id="particle-canvas"></canvas>
<header id="navbar">
<div class="container nav-container">
<a href="/" class="logo serif">TRIP MANAGER</a>
<nav class="nav-links">
<a href="/" class="nav-btn"><i data-lucide="home"></i><span>首页</span></a>
<a href="/employee" class="nav-btn"><i data-lucide="user"></i><span>员工端</span></a>
<a href="/admin" class="nav-btn active"><i data-lucide="settings"></i><span>管理员端</span></a>
</nav>
</div>
</header>
<main><div class="container">)";
}

void handle_admin_index(const httplib::Request& req, httplib::Response& res) {
    std::string html = get_admin_header();
    html += R"(
<div class="section-header">
<h2 class="section-title serif">管理员端 / Admin Portal</h2>
<span class="section-meta mono">SYSTEM MANAGEMENT</span>
</div>
<div class="data-grid">
<div class="data-card c-blue"><div class="data-num mono">7</div><div class="data-label serif">管理模块</div></div>
<div class="data-card c-orange"><div class="data-num mono">3</div><div class="data-label serif">部门数量</div></div>
<div class="data-card c-green"><div class="data-num mono">5</div><div class="data-label serif">员工数量</div></div>
<div class="data-card c-pink"><div class="data-num mono">2</div><div class="data-label serif">待审批</div></div>
</div>
<div class="menu-grid">
<a href="/admin/employee" class="menu-card menu-admin">
<div class="menu-card-icon"><i data-lucide="users"></i></div>
<h3 class="serif">员工信息管理</h3>
<p class="sans">管理员工基本信息</p>
</a>
<a href="/admin/department" class="menu-card menu-admin">
<div class="menu-card-icon"><i data-lucide="building"></i></div>
<h3 class="serif">部门信息管理</h3>
<p class="sans">管理部门组织结构</p>
</a>
<a href="/admin/application" class="menu-card menu-admin">
<div class="menu-card-icon"><i data-lucide="file-check"></i></div>
<h3 class="serif">出差申请审批</h3>
<p class="sans">审批员工出差申请</p>
</a>
<a href="/admin/trip" class="menu-card menu-admin">
<div class="menu-card-icon"><i data-lucide="plane"></i></div>
<h3 class="serif">出差任务管理</h3>
<p class="sans">管理出差任务分配</p>
</a>
<a href="/admin/import" class="menu-card menu-admin">
<div class="menu-card-icon"><i data-lucide="upload"></i></div>
<h3 class="serif">员工批量导入</h3>
<p class="sans">CSV批量导入员工信息</p>
</a>
<a href="/admin/query" class="menu-card menu-admin">
<div class="menu-card-icon"><i data-lucide="search"></i></div>
<h3 class="serif">高级查询</h3>
<p class="sans">精确/模糊查询员工和出差信息</p>
</a>
<a href="/admin/statistics" class="menu-card menu-admin">
<div class="menu-card-icon"><i data-lucide="bar-chart-2"></i></div>
<h3 class="serif">统计分析</h3>
<p class="sans">出差数据可视化统计分析</p>
</a>
</div>
)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_employee(const httplib::Request& req, httplib::Response& res) {
    std::string sql = "SELECT * FROM employee";
    auto result = db.queryResult(sql);
    
    std::string html = get_admin_header();
    html += R"(
<div class="section-header">
<h2 class="section-title">员工信息管理 / Employees</h2>
<span class="section-meta">MANAGE YOUR TEAM</span>
</div>
<div class="table-container">
<table><tr><th>工号</th><th>姓名</th><th>性别</th><th>部门</th><th>职位</th><th>联系电话</th><th>邮箱</th><th>操作</th></tr>)";
    
    for (auto& row : result) {
        html += R"(<tr><td>)" + row["emp_id"] + R"(</td><td>)" + row["emp_name"] + R"(</td><td>)" + row["emp_gender"] + R"(</td><td>)" + row["dept_id"] + R"(</td><td>)" + row["emp_position"] + R"(</td><td>)" + row["emp_phone"] + R"(</td><td>)" + row["emp_email"] + R"(</td><td><div class="table-actions"><a href="/admin/edit_employee?emp_id=)" + row["emp_id"] + R"(">编辑</a> | <a href="/admin/delete_employee?emp_id=)" + row["emp_id"] + R"(">删除</a></div></td></tr>)";
    }
    
    html += R"(</table></div><a href="/admin/add_employee" class="btn btn-primary" style="margin-top: 20px;">添加员工</a>)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_add_employee(const httplib::Request& req, httplib::Response& res) {
    std::string html = get_admin_header();
    html += R"(
<div class="section-header">
<h2 class="section-title">添加员工 / Add Employee</h2>
<span class="section-meta">NEW TEAM MEMBER</span>
</div>
<form method="post" action="/admin/save_employee">
<label>工号 / Employee ID</label>
<input type="text" name="emp_id" required>
<label>姓名 / Name</label>
<input type="text" name="emp_name" required>
<label>性别 / Gender</label>
<input type="text" name="emp_gender" required>
<label>部门编号 / Department ID</label>
<input type="text" name="dept_id">
<label>职位 / Position</label>
<input type="text" name="emp_position" required>
<label>身份证号 / ID Card</label>
<input type="text" name="emp_id_card">
<label>薪资账号 / Salary Account</label>
<input type="text" name="emp_salary_account" required>
<label>公务卡号 / Business Card</label>
<input type="text" name="emp_business_card">
<label>联系电话 / Phone</label>
<input type="text" name="emp_phone">
<label>家庭住址 / Address</label>
<input type="text" name="emp_address">
<label>邮箱 / Email</label>
<input type="text" name="emp_email">
<input type="submit" value="添加">
</form>
)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_save_employee(const httplib::Request& req, httplib::Response& res) {
    auto params = parse_form_data(req.body);
    
    std::string sql = "INSERT INTO employee (emp_id, emp_name, emp_gender, dept_id, emp_position, emp_id_card, emp_salary_account, emp_business_card, emp_phone, emp_address, emp_email) VALUES ('" + params["emp_id"] + "', '" + params["emp_name"] + "', '" + params["emp_gender"] + "', '" + params["dept_id"] + "', '" + params["emp_position"] + "', '" + params["emp_id_card"] + "', '" + params["emp_salary_account"] + "', '" + params["emp_business_card"] + "', '" + params["emp_phone"] + "', '" + params["emp_address"] + "', '" + params["emp_email"] + "')";
    
    if (db.execute(sql)) {
        std::string html = get_admin_header();
        html += R"(<div class="message message-success">员工添加成功 / Employee added successfully</div><a href="/admin/employee" class="btn btn-primary">返回列表</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    } else {
        std::string html = get_admin_header();
        html += R"(<div class="message message-error">添加失败: )" + db.getLastError() + R"(</div><a href="/admin/add_employee" class="btn btn-primary">返回重试</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    }
}

void handle_admin_edit_employee(const httplib::Request& req, httplib::Response& res) {
    std::string empId = req.params.find("emp_id") != req.params.end() ? req.params.at("emp_id") : "";
    
    std::string sql = "SELECT * FROM employee WHERE emp_id = '" + empId + "'";
    auto result = db.queryResult(sql);
    
    if (result.empty()) {
        std::string html = get_admin_header();
        html += R"(<div class="message message-error">员工不存在 / Employee not found</div>)";
        html += get_footer();
        res.set_content(html, "text/html");
        return;
    }
    
    auto& emp = result[0];
    std::string html = get_admin_header();
    html += R"(
<div class="section-header">
<h2 class="section-title">编辑员工 / Edit Employee</h2>
<span class="section-meta">EMPLOYEE: )" + empId + R"(</span>
</div>
<form method="post" action="/admin/update_employee">
<input type="hidden" name="emp_id" value=")" + emp["emp_id"] + R"(">
<label>姓名 / Name</label>
<input type="text" name="emp_name" value=")" + emp["emp_name"] + R"(" required>
<label>性别 / Gender</label>
<input type="text" name="emp_gender" value=")" + emp["emp_gender"] + R"(" required>
<label>部门编号 / Department ID</label>
<input type="text" name="dept_id" value=")" + emp["dept_id"] + R"(">
<label>职位 / Position</label>
<input type="text" name="emp_position" value=")" + emp["emp_position"] + R"(" required>
<label>身份证号 / ID Card</label>
<input type="text" name="emp_id_card" value=")" + emp["emp_id_card"] + R"(">
<label>薪资账号 / Salary Account</label>
<input type="text" name="emp_salary_account" value=")" + emp["emp_salary_account"] + R"(" required>
<label>公务卡号 / Business Card</label>
<input type="text" name="emp_business_card" value=")" + emp["emp_business_card"] + R"(">
<label>联系电话 / Phone</label>
<input type="text" name="emp_phone" value=")" + emp["emp_phone"] + R"(">
<label>家庭住址 / Address</label>
<input type="text" name="emp_address" value=")" + emp["emp_address"] + R"(">
<label>邮箱 / Email</label>
<input type="text" name="emp_email" value=")" + emp["emp_email"] + R"(">
<input type="submit" value="保存">
</form>
)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_update_employee(const httplib::Request& req, httplib::Response& res) {
    auto params = parse_form_data(req.body);
    
    std::string sql = "UPDATE employee SET emp_name = '" + params["emp_name"] + "', emp_gender = '" + params["emp_gender"] + "', dept_id = '" + params["dept_id"] + "', emp_position = '" + params["emp_position"] + "', emp_id_card = '" + params["emp_id_card"] + "', emp_salary_account = '" + params["emp_salary_account"] + "', emp_business_card = '" + params["emp_business_card"] + "', emp_phone = '" + params["emp_phone"] + "', emp_address = '" + params["emp_address"] + "', emp_email = '" + params["emp_email"] + "' WHERE emp_id = '" + params["emp_id"] + "'";
    
    if (db.execute(sql)) {
        std::string html = get_admin_header();
        html += R"(<div class="message message-success">员工信息更新成功 / Employee updated successfully</div><a href="/admin/employee" class="btn btn-primary">返回列表</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    } else {
        std::string html = get_admin_header();
        html += R"(<div class="message message-error">更新失败: )" + db.getLastError() + R"(</div><a href="/admin/employee" class="btn btn-primary">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    }
}

void handle_admin_delete_employee(const httplib::Request& req, httplib::Response& res) {
    std::string empId = req.params.find("emp_id") != req.params.end() ? req.params.at("emp_id") : "";
    
    std::string sql = "DELETE FROM employee WHERE emp_id = '" + empId + "'";
    
    if (db.execute(sql)) {
        std::string html = get_admin_header();
        html += R"(<div class="message message-success">员工删除成功 / Employee deleted</div><a href="/admin/employee" class="btn btn-primary">返回列表</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    } else {
        std::string html = get_admin_header();
        html += R"(<div class="message message-error">删除失败: )" + db.getLastError() + R"(</div><a href="/admin/employee" class="btn btn-primary">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    }
}

void handle_admin_department(const httplib::Request& req, httplib::Response& res) {
    std::string sql = "SELECT * FROM department";
    auto result = db.queryResult(sql);
    
    std::string html = get_admin_header();
    html += R"(
<div class="section-header">
<h2 class="section-title">部门信息管理 / Departments</h2>
<span class="section-meta">ORGANIZATION STRUCTURE</span>
</div>
<div class="table-container">
<table><tr><th>部门编号</th><th>部门名称</th><th>部门负责人</th><th>操作</th></tr>)";
    
    for (auto& row : result) {
        html += R"(<tr><td>)" + row["dept_id"] + R"(</td><td>)" + row["dept_name"] + R"(</td><td>)" + row["dept_manager"] + R"(</td><td><div class="table-actions"><a href="/admin/edit_department?dept_id=)" + row["dept_id"] + R"(">编辑</a> | <a href="/admin/delete_department?dept_id=)" + row["dept_id"] + R"(">删除</a></div></td></tr>)";
    }
    
    html += R"(</table></div><a href="/admin/add_department" class="btn btn-primary" style="margin-top: 20px;">添加部门</a>)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_add_department(const httplib::Request& req, httplib::Response& res) {
    std::string html = get_admin_header();
    html += R"(
<div class="section-header">
<h2 class="section-title">添加部门 / Add Department</h2>
<span class="section-meta">NEW DEPARTMENT</span>
</div>
<form method="post" action="/admin/save_department">
<label>部门编号 / Department ID</label>
<input type="text" name="dept_id" required>
<label>部门名称 / Department Name</label>
<input type="text" name="dept_name" required>
<label>部门负责人 / Manager</label>
<input type="text" name="dept_manager">
<input type="submit" value="添加">
</form>
)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_save_department(const httplib::Request& req, httplib::Response& res) {
    auto params = parse_form_data(req.body);
    
    std::string sql = "INSERT INTO department (dept_id, dept_name, dept_manager) VALUES ('" + params["dept_id"] + "', '" + params["dept_name"] + "', '" + params["dept_manager"] + "')";
    
    if (db.execute(sql)) {
        std::string html = get_admin_header();
        html += R"(<div class="message message-success">部门添加成功 / Department added successfully</div><a href="/admin/department" class="btn btn-primary">返回列表</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    } else {
        std::string html = get_admin_header();
        html += R"(<div class="message message-error">添加失败: )" + db.getLastError() + R"(</div><a href="/admin/add_department" class="btn btn-primary">返回重试</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    }
}

void handle_admin_edit_department(const httplib::Request& req, httplib::Response& res) {
    std::string deptId = req.params.find("dept_id") != req.params.end() ? req.params.at("dept_id") : "";
    
    std::string sql = "SELECT * FROM department WHERE dept_id = '" + deptId + "'";
    auto result = db.queryResult(sql);
    
    if (result.empty()) {
        std::string html = get_admin_header();
        html += R"(<div class="message message-error">部门不存在 / Department not found</div>)";
        html += get_footer();
        res.set_content(html, "text/html");
        return;
    }
    
    auto& dept = result[0];
    std::string html = get_admin_header();
    html += R"(
<div class="section-header">
<h2 class="section-title">编辑部门 / Edit Department</h2>
<span class="section-meta">DEPARTMENT: )" + deptId + R"(</span>
</div>
<form method="post" action="/admin/update_department">
<input type="hidden" name="dept_id" value=")" + dept["dept_id"] + R"(">
<label>部门名称 / Department Name</label>
<input type="text" name="dept_name" value=")" + dept["dept_name"] + R"(" required>
<label>部门负责人 / Manager</label>
<input type="text" name="dept_manager" value=")" + dept["dept_manager"] + R"(">
<input type="submit" value="保存">
</form>
)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_update_department(const httplib::Request& req, httplib::Response& res) {
    auto params = parse_form_data(req.body);
    
    std::string sql = "UPDATE department SET dept_name = '" + params["dept_name"] + "', dept_manager = '" + params["dept_manager"] + "' WHERE dept_id = '" + params["dept_id"] + "'";
    
    if (db.execute(sql)) {
        std::string html = get_admin_header();
        html += R"(<div class="message message-success">部门信息更新成功 / Department updated successfully</div><a href="/admin/department" class="btn btn-primary">返回列表</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    } else {
        std::string html = get_admin_header();
        html += R"(<div class="message message-error">更新失败: )" + db.getLastError() + R"(</div><a href="/admin/department" class="btn btn-primary">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    }
}

void handle_admin_delete_department(const httplib::Request& req, httplib::Response& res) {
    std::string deptId = req.params.find("dept_id") != req.params.end() ? req.params.at("dept_id") : "";
    
    std::string sql = "DELETE FROM department WHERE dept_id = '" + deptId + "'";
    
    if (db.execute(sql)) {
        std::string html = get_admin_header();
        html += R"(<div class="message message-success">部门删除成功 / Department deleted</div><a href="/admin/department" class="btn btn-primary">返回列表</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    } else {
        std::string html = get_admin_header();
        html += R"(<div class="message message-error">删除失败: )" + db.getLastError() + R"(</div><a href="/admin/department" class="btn btn-primary">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    }
}

void handle_admin_application(const httplib::Request& req, httplib::Response& res) {
    std::string sql = "SELECT ta.*, e.emp_name, e.dept_id FROM trip_application ta JOIN employee e ON ta.emp_id = e.emp_id ORDER BY ta.app_submit_time DESC";
    auto result = db.queryResult(sql);
    
    std::string html = get_admin_header();
    html += R"(
<div class="section-header">
<h2 class="section-title">出差申请审批 / Approvals</h2>
<span class="section-meta">MANAGE APPLICATIONS</span>
</div>
<div class="table-container">
<table><tr><th>申请编号</th><th>申请人</th><th>部门</th><th>出差地点</th><th>开始时间</th><th>结束时间</th><th>申请理由</th><th>申请时间</th><th>状态</th><th>操作</th></tr>)";
    
    for (auto& row : result) {
        std::string statusColor = "";
        if (row["app_status"] == "待审批") statusColor = "color: var(--orange);";
        else if (row["app_status"] == "已批准") statusColor = "color: var(--green);";
        else if (row["app_status"] == "已驳回") statusColor = "color: #ff4757;";
        
        std::string actions = "";
        if (row["app_status"] == "待审批") {
            actions = R"(<form method="post" action="/admin/approve_application" style="margin: 0; display: inline;"><input type="hidden" name="app_id" value=")" + row["app_id"] + R"("><input type="hidden" name="action" value="approve"><input type="submit" value="批准" class="btn btn-success" style="padding: 4px 10px; font-size: 12px;"></form> <form method="post" action="/admin/approve_application" style="margin: 0; display: inline;"><input type="hidden" name="app_id" value=")" + row["app_id"] + R"("><input type="hidden" name="action" value="reject"><input type="submit" value="驳回" class="btn btn-danger" style="padding: 4px 10px; font-size: 12px;"></form>)";
        }
        
        html += R"(<tr><td>)" + row["app_id"] + R"(</td><td>)" + row["emp_name"] + R"(</td><td>)" + row["dept_id"] + R"(</td><td>)" + row["app_location"] + R"(</td><td>)" + row["app_start_time"] + R"(</td><td>)" + row["app_end_time"] + R"(</td><td>)" + row["app_reason"] + R"(</td><td>)" + row["app_submit_time"] + R"(</td><td style=")" + statusColor + R"(">)" + row["app_status"] + R"(</td><td><div class="table-actions">)" + actions + R"(</div></td></tr>)";
    }
    
    html += R"(</table></div>)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_approve_application(const httplib::Request& req, httplib::Response& res) {
    auto params = parse_form_data(req.body);
    std::string appId = params["app_id"];
    std::string action = params["action"];
    
    std::string status = (action == "approve") ? "已批准" : "已驳回";
    std::string sql = "UPDATE trip_application SET app_status = '" + status + "' WHERE app_id = '" + appId + "'";
    
    if (db.execute(sql)) {
        std::string html = get_admin_header();
        html += R"(<div class="message message-success">审批成功 / Approval processed</div><a href="/admin/application" class="btn btn-primary">返回列表</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    } else {
        std::string html = get_admin_header();
        html += R"(<div class="message message-error">审批失败: )" + db.getLastError() + R"(</div><a href="/admin/application" class="btn btn-primary">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    }
}

void handle_admin_trip(const httplib::Request& req, httplib::Response& res) {
    std::string sql = "SELECT bt.*, e.emp_name FROM business_trip bt JOIN employee e ON bt.emp_id = e.emp_id ORDER BY bt.trip_start_time DESC";
    auto result = db.queryResult(sql);
    
    std::string html = get_admin_header();
    html += R"(
<div class="section-header">
<h2 class="section-title">出差任务管理 / Trip Management</h2>
<span class="section-meta">MANAGE BUSINESS TRIPS</span>
</div>
<div class="table-container">
<table><tr><th>出差编号</th><th>员工姓名</th><th>出差地点</th><th>开始时间</th><th>结束时间</th><th>任务描述</th><th>状态</th><th>操作</th></tr>)";
    
    for (auto& row : result) {
        std::string statusColor = "";
        if (row["trip_status"] == "待确认") statusColor = "color: var(--orange);";
        else if (row["trip_status"] == "进行中") statusColor = "color: var(--blue);";
        else if (row["trip_status"] == "已完成") statusColor = "color: var(--green);";
        
        html += R"(<tr><td>)" + row["trip_id"] + R"(</td><td>)" + row["emp_name"] + R"(</td><td>)" + row["trip_location"] + R"(</td><td>)" + row["trip_start_time"] + R"(</td><td>)" + row["trip_end_time"] + R"(</td><td>)" + row["trip_description"] + R"(</td><td style=")" + statusColor + R"(">)" + row["trip_status"] + R"(</td><td><div class="table-actions"><a href="/admin/edit_trip?trip_id=)" + row["trip_id"] + R"(">编辑</a></div></td></tr>)";
    }
    
    html += R"(</table></div><a href="/admin/add_trip" class="btn btn-primary" style="margin-top: 20px;">添加出差任务</a>)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_add_trip(const httplib::Request& req, httplib::Response& res) {
    std::string html = get_admin_header();
    html += R"(
<div class="section-header">
<h2 class="section-title">添加出差任务 / Add Trip</h2>
<span class="section-meta">NEW BUSINESS TRIP</span>
</div>
<form method="post" action="/admin/save_trip">
<label>员工工号 / Employee ID</label>
<input type="text" name="emp_id" required>
<label>出差地点 / Location</label>
<input type="text" name="trip_location" required>
<label>开始时间 / Start Time</label>
<input type="datetime-local" name="trip_start_time" required>
<label>结束时间 / End Time</label>
<input type="datetime-local" name="trip_end_time" required>
<label>任务描述 / Description</label>
<textarea name="trip_description"></textarea>
<input type="submit" value="添加">
</form>
)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_save_trip(const httplib::Request& req, httplib::Response& res) {
    auto params = parse_form_data(req.body);
    std::string empId = params["emp_id"];
    std::string location = params["trip_location"];
    std::string startTime = params["trip_start_time"];
    std::string endTime = params["trip_end_time"];
    std::string description = params["trip_description"];
    
    std::string tripId = "TRIP_" + startTime.substr(0, 4) + startTime.substr(5, 2) + startTime.substr(8, 2) + "_" + empId;
    
    std::string sql = "INSERT INTO business_trip (trip_id, emp_id, trip_location, trip_start_time, trip_end_time, trip_description, trip_status) VALUES ('" + tripId + "', '" + empId + "', '" + location + "', '" + startTime + ":00', '" + endTime + ":00', '" + description + "', '待确认')";
    
    if (db.execute(sql)) {
        std::string html = get_admin_header();
        html += R"(<div class="message message-success">出差任务添加成功 / Trip added successfully</div><a href="/admin/trip" class="btn btn-primary">返回列表</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    } else {
        std::string html = get_admin_header();
        html += R"(<div class="message message-error">添加失败: )" + db.getLastError() + R"(</div><a href="/admin/add_trip" class="btn btn-primary">返回重试</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    }
}

void handle_admin_edit_trip(const httplib::Request& req, httplib::Response& res) {
    std::string tripId = req.params.find("trip_id") != req.params.end() ? req.params.at("trip_id") : "";
    
    std::string sql = "SELECT * FROM business_trip WHERE trip_id = '" + tripId + "'";
    auto result = db.queryResult(sql);
    
    if (result.empty()) {
        std::string html = get_admin_header();
        html += R"(<div class="message message-error">出差任务不存在 / Trip not found</div>)";
        html += get_footer();
        res.set_content(html, "text/html");
        return;
    }
    
    auto& trip = result[0];
    std::string startTime = trip["trip_start_time"].substr(0, 16);
    std::string endTime = trip["trip_end_time"].substr(0, 16);
    std::string html = get_admin_header();
    html += R"(
<div class="section-header">
<h2 class="section-title">编辑出差任务 / Edit Trip</h2>
<span class="section-meta">TRIP: )" + tripId + R"(</span>
</div>
<form method="post" action="/admin/update_trip">
<input type="hidden" name="trip_id" value=")" + trip["trip_id"] + R"(">
<label>员工工号 / Employee ID</label>
<input type="text" name="emp_id" value=")" + trip["emp_id"] + R"(" required>
<label>出差地点 / Location</label>
<input type="text" name="trip_location" value=")" + trip["trip_location"] + R"(" required>
<label>开始时间 / Start Time</label>
<input type="datetime-local" name="trip_start_time" value=")" + startTime + R"(" required>
<label>结束时间 / End Time</label>
<input type="datetime-local" name="trip_end_time" value=")" + endTime + R"(" required>
<label>任务描述 / Description</label>
<textarea name="trip_description">)" + trip["trip_description"] + R"(</textarea>
<label>状态 / Status</label>
<select name="trip_status">
<option value="待确认")" + (trip["trip_status"] == "待确认" ? " selected" : "") + R"(>待确认</option>
<option value="进行中")" + (trip["trip_status"] == "进行中" ? " selected" : "") + R"(>进行中</option>
<option value="已完成")" + (trip["trip_status"] == "已完成" ? " selected" : "") + R"(>已完成</option>
</select>
<input type="submit" value="保存">
</form>
)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_update_trip(const httplib::Request& req, httplib::Response& res) {
    auto params = parse_form_data(req.body);
    
    std::string sql = "UPDATE business_trip SET emp_id = '" + params["emp_id"] + "', trip_location = '" + params["trip_location"] + "', trip_start_time = '" + params["trip_start_time"] + ":00', trip_end_time = '" + params["trip_end_time"] + ":00', trip_description = '" + params["trip_description"] + "', trip_status = '" + params["trip_status"] + "' WHERE trip_id = '" + params["trip_id"] + "'";
    
    if (db.execute(sql)) {
        std::string html = get_admin_header();
        html += R"(<div class="message message-success">出差任务更新成功 / Trip updated successfully</div><a href="/admin/trip" class="btn btn-primary">返回列表</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    } else {
        std::string html = get_admin_header();
        html += R"(<div class="message message-error">更新失败: )" + db.getLastError() + R"(</div><a href="/admin/trip" class="btn btn-primary">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    }
}

void handle_admin_import(const httplib::Request& req, httplib::Response& res) {
    std::string html = get_admin_header();
    html += R"(
<div class="section-header">
<h2 class="section-title serif">员工批量导入 / Batch Import</h2>
<span class="section-meta mono">CSV DATA IMPORT</span>
</div>
<div class="card">
<form method="post" action="/admin/import">
<label>CSV数据 / CSV Data</label>
<textarea name="csv_data" rows="10" placeholder="请粘贴CSV格式的数据，每行一条记录。&#10;格式：工号,姓名,性别,部门编号,职位,身份证号,薪资账号,公务卡号,联系电话,邮箱&#10;&#10;示例：&#10;E006,赵八,男,D001,测试工程师,123456789012345678,6222021234567890123,6222021234567890124,13800138006,zhaoba@company.com&#10;E007,钱九,女,D002,财务主管,123456789012345679,6222021234567890125,6222021234567890126,13800138007,qianjiu@company.com"></textarea>
<p style="color: var(--text-sub); font-size: 0.9rem; margin-top: 10px;">CSV格式要求：工号,姓名,性别,部门编号,职位,身份证号,薪资账号,公务卡号,联系电话,邮箱</p>
<p style="color: var(--orange); font-size: 0.85rem; margin-top: 5px;">注意：部门编号必须已存在于部门表中（D001技术部, D002市场部, D003人事部）</p>
<input type="submit" value="导入数据">
</form>
</div>
)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_import_post(const httplib::Request& req, httplib::Response& res) {
    auto params = parse_form_data(req.body);
    std::string content = params["csv_data"];
    
    if (content.empty()) {
        std::string html = get_admin_header();
        html += R"(<div class="message message-error">请输入CSV数据 / Please enter CSV data</div><a href="/admin/import" class="btn btn-primary">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
        return;
    }
    
    int successCount = 0;
    int failCount = 0;
    std::stringstream ss(content);
    std::string line;
    
    while (std::getline(ss, line)) {
        if (line.empty()) continue;
        
        std::stringstream lineStream(line);
        std::vector<std::string> fields;
        std::string field;
        
        while (std::getline(lineStream, field, ',')) {
            if (!field.empty() && field.front() == '"' && field.back() == '"') {
                field = field.substr(1, field.size() - 2);
            }
            fields.push_back(field);
        }
        
        if (fields.size() >= 8) {
            std::string emp_id = fields[0];
            std::string emp_name = fields[1];
            std::string emp_gender = fields[2];
            std::string dept_id = fields[3];
            std::string emp_position = fields[4];
            std::string emp_id_card = (fields.size() > 5) ? fields[5] : "";
            std::string emp_salary_account = (fields.size() > 6) ? fields[6] : "";
            std::string emp_business_card = (fields.size() > 7) ? fields[7] : "";
            std::string emp_phone = (fields.size() > 8) ? fields[8] : "";
            std::string emp_email = (fields.size() > 9) ? fields[9] : "";
            
            std::string sql = "INSERT INTO employee (emp_id, emp_name, emp_gender, dept_id, emp_position, emp_id_card, emp_salary_account, emp_business_card, emp_phone, emp_email) VALUES ('" + emp_id + "', '" + emp_name + "', '" + emp_gender + "', '" + dept_id + "', '" + emp_position + "', '" + emp_id_card + "', '" + emp_salary_account + "', '" + emp_business_card + "', '" + emp_phone + "', '" + emp_email + "') ON DUPLICATE KEY UPDATE emp_name='" + emp_name + "', emp_gender='" + emp_gender + "', dept_id='" + dept_id + "', emp_position='" + emp_position + "'";
            
            if (db.execute(sql)) {
                successCount++;
            } else {
                failCount++;
            }
        } else {
            failCount++;
        }
    }
    
    std::string html = get_admin_header();
    html += R"(<div class="message message-success">导入完成！成功: )" + std::to_string(successCount) + R"(, 失败: )" + std::to_string(failCount) + R"(</div><a href="/admin/import" class="btn btn-primary">继续导入</a> <a href="/admin/employee" class="btn btn-secondary">查看员工列表</a>)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_query(const httplib::Request& req, httplib::Response& res) {
    std::string html = get_admin_header();
    html += R"(
<div class="section-header">
<h2 class="section-title serif">高级查询 / Advanced Query</h2>
<span class="section-meta mono">SEARCH & FILTER</span>
</div>
<div class="card">
<form method="get" action="/admin/query">
<div class="form-row">
<div class="form-group"><label>查询类型 / Query Type</label><select name="query_type"><option value="employee">员工信息</option><option value="trip">出差信息</option><option value="application">出差申请</option></select></div>
<div class="form-group"><label>查询条件 / Condition</label><select name="condition"><option value="equal">精确匹配</option><option value="like">模糊匹配</option></select></div>
</div>
<div class="form-row">
<div class="form-group"><label>字段 / Field</label><select name="field"><option value="emp_id">工号</option><option value="emp_name">姓名</option><option value="dept_id">部门</option><option value="emp_position">职位</option><option value="trip_location">出差地点</option></select></div>
<div class="form-group"><label>关键词 / Keyword</label><input type="text" name="keyword" placeholder="输入关键词"></div>
</div>
<input type="submit" value="查询">
</form>
</div>
)";
    
    if (req.params.count("keyword") > 0 && !req.params.at("keyword").empty()) {
        std::string query_type = req.params.at("query_type");
        std::string condition = req.params.at("condition");
        std::string field = req.params.at("field");
        std::string keyword = req.params.at("keyword");
        
        std::string sql;
        if (condition == "equal") {
            sql = "SELECT * FROM " + query_type + " WHERE " + field + " = '" + keyword + "'";
        } else {
            sql = "SELECT * FROM " + query_type + " WHERE " + field + " LIKE '%" + keyword + "%'";
        }
        
        auto result = db.queryResult(sql);
        
        if (query_type == "employee") {
            html += R"(<div class="table-container"><table><tr><th>工号</th><th>姓名</th><th>性别</th><th>部门</th><th>职位</th><th>身份证号</th><th>薪资账号</th><th>公务卡号</th><th>联系电话</th><th>邮箱</th></tr>)";
            for (auto& row : result) {
                html += R"(<tr><td>)" + row["emp_id"] + R"(</td><td>)" + row["emp_name"] + R"(</td><td>)" + row["emp_gender"] + R"(</td><td>)" + row["dept_id"] + R"(</td><td>)" + row["emp_position"] + R"(</td><td>)" + row["emp_id_card"] + R"(</td><td>)" + row["emp_salary_account"] + R"(</td><td>)" + row["emp_business_card"] + R"(</td><td>)" + row["emp_phone"] + R"(</td><td>)" + row["emp_email"] + R"(</td></tr>)";
            }
            html += R"(</table></div>)";
        } else if (query_type == "business_trip") {
            html += R"(<div class="table-container"><table><tr><th>出差编号</th><th>出差地点</th><th>开始时间</th><th>结束时间</th><th>员工工号</th><th>任务描述</th><th>状态</th></tr>)";
            for (auto& row : result) {
                html += R"(<tr><td>)" + row["trip_id"] + R"(</td><td>)" + row["trip_location"] + R"(</td><td>)" + row["trip_start_time"] + R"(</td><td>)" + row["trip_end_time"] + R"(</td><td>)" + row["emp_id"] + R"(</td><td>)" + row["trip_description"] + R"(</td><td>)" + row["trip_status"] + R"(</td></tr>)";
            }
            html += R"(</table></div>)";
        } else {
            html += R"(<div class="table-container"><table><tr><th>申请编号</th><th>申请人</th><th>地点</th><th>开始时间</th><th>结束时间</th><th>理由</th><th>状态</th></tr>)";
            for (auto& row : result) {
                html += R"(<tr><td>)" + row["app_id"] + R"(</td><td>)" + row["emp_id"] + R"(</td><td>)" + row["app_location"] + R"(</td><td>)" + row["app_start_time"] + R"(</td><td>)" + row["app_end_time"] + R"(</td><td>)" + row["app_reason"] + R"(</td><td>)" + row["app_status"] + R"(</td></tr>)";
            }
            html += R"(</table></div>)";
        }
    }
    
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_statistics(const httplib::Request& req, httplib::Response& res) {
    std::string html = get_admin_header();
    html += R"(
<div class="section-header">
<h2 class="section-title serif">统计分析 / Statistics</h2>
<span class="section-meta mono">DATA ANALYSIS</span>
</div>
)";
    
    auto empStats = db.queryResult("SELECT dept_id, COUNT(*) as count FROM employee GROUP BY dept_id");
    html += R"(<div class="card" style="margin-bottom: 30px;">
<h3 class="serif" style="margin-bottom: 20px;">各部门员工数量统计 / Employee Count by Department</h3>
<div class="stats-bars">)";
    for (auto& row : empStats) {
        html += R"(<div class="stat-bar"><div class="stat-label">)" + row["dept_id"] + R"(</div><div class="stat-bar-container"><div class="stat-bar-fill" style="width: )" + std::to_string(std::stoi(row["count"]) * 20) + R"(%; background: var(--blue);"></div></div><div class="stat-value">)" + row["count"] + R"(人</div></div>)";
    }
    html += R"(</div></div>)";
    
    auto tripStats = db.queryResult("SELECT emp_id, COUNT(*) as count FROM business_trip GROUP BY emp_id ORDER BY count DESC LIMIT 10");
    html += R"(<div class="card" style="margin-bottom: 30px;">
<h3 class="serif" style="margin-bottom: 20px;">员工出差次数统计 / Trip Count by Employee</h3>
<div class="stats-bars">)";
    int maxCount = 1;
    for (auto& row : tripStats) {
        int c = std::stoi(row["count"]);
        if (c > maxCount) maxCount = c;
    }
    for (auto& row : tripStats) {
        int width = (std::stoi(row["count"]) * 100) / maxCount;
        html += R"(<div class="stat-bar"><div class="stat-label">)" + row["emp_id"] + R"(</div><div class="stat-bar-container"><div class="stat-bar-fill" style="width: )" + std::to_string(width) + R"(%; background: var(--orange);"></div></div><div class="stat-value">)" + row["count"] + R"(次</div></div>)";
    }
    html += R"(</div></div>)";
    
    auto statusStats = db.queryResult("SELECT trip_status, COUNT(*) as count FROM business_trip GROUP BY trip_status");
    html += R"(<div class="card" style="margin-bottom: 30px;">
<h3 class="serif" style="margin-bottom: 20px;">出差任务状态统计 / Trip Status Statistics</h3>
<div class="stats-pie">)";
    int totalCount = 0;
    for (auto& row : statusStats) totalCount += std::stoi(row["count"]);
    int angle = 0;
    std::vector<std::string> colors = {"var(--blue)", "var(--orange)", "var(--green)"};
    int colorIdx = 0;
    for (auto& row : statusStats) {
        int percentage = (std::stoi(row["count"]) * 100) / totalCount;
        int nextAngle = angle + (percentage * 360) / 100;
        html += R"(<div class="pie-item" style="--start: )" + std::to_string(angle) + R"(deg; --end: )" + std::to_string(nextAngle) + R"(deg; --color: )" + colors[colorIdx % colors.size()] + R"(;"><div class="pie-label">)" + row["trip_status"] + R"(<span>)" + std::to_string(percentage) + R"(%</span></div></div>)";
        angle = nextAngle;
        colorIdx++;
    }
    html += R"(<div class="pie-center"><div class="pie-total">)" + std::to_string(totalCount) + R"(</div><div class="pie-label">总计</div></div></div></div>)";
    
    auto monthStats = db.queryResult("SELECT DATE_FORMAT(trip_start_time, '%Y-%m') as month, COUNT(*) as count FROM business_trip GROUP BY DATE_FORMAT(trip_start_time, '%Y-%m') ORDER BY month LIMIT 12");
    html += R"(<div class="card">
<h3 class="serif" style="margin-bottom: 20px;">月度出差趋势 / Monthly Trip Trend</h3>
<div class="stats-chart">)";
    int maxMonthCount = 1;
    for (auto& row : monthStats) {
        int c = std::stoi(row["count"]);
        if (c > maxMonthCount) maxMonthCount = c;
    }
    for (auto& row : monthStats) {
        int height = (std::stoi(row["count"]) * 100) / maxMonthCount;
        html += R"(<div class="chart-bar-container"><div class="chart-bar" style="height: )" + std::to_string(height) + R"(%; background: var(--green);"></div><div class="chart-label">)" + row["month"] + R"(</div></div>)";
    }
    html += R"(</div></div>)";
    
    html += get_footer();
    res.set_content(html, "text/html");
}
