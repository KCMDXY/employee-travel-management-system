#include "employee_handler.h"
#include <sstream>

std::string get_employee_header() {
    return R"(<!DOCTYPE html><html lang="zh-CN"><head>
<meta charset="UTF-8"><meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>员工端 - 员工出差管理系统</title>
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
<a href="/employee" class="nav-btn active"><i data-lucide="user"></i><span>员工端</span></a>
<a href="/admin" class="nav-btn"><i data-lucide="settings"></i><span>管理员端</span></a>
</nav>
</div>
</header>
<main><div class="container">)";
}

void handle_employee_index(const httplib::Request& req, httplib::Response& res) {
    std::string html = get_employee_header();
    html += R"(
<div class="section-header">
<h2 class="section-title serif">员工端 / Employee Portal</h2>
<span class="section-meta mono">WELCOME TO YOUR WORKSPACE</span>
</div>
<div class="data-grid">
<div class="data-card c-blue"><div class="data-num mono">4</div><div class="data-label serif">功能模块</div></div>
<div class="data-card c-orange"><div class="data-num mono">24/7</div><div class="data-label serif">随时访问</div></div>
<div class="data-card c-green"><div class="data-num mono">100%</div><div class="data-label serif">数据安全</div></div>
<div class="data-card c-pink"><div class="data-num mono">5</div><div class="data-label serif">测试员工</div></div>
</div>
<div class="menu-grid">
<a href="/employee/profile" class="menu-card menu-employee">
<div class="menu-card-icon"><i data-lucide="user-circle"></i></div>
<h3 class="serif">个人信息管理</h3>
<p class="sans">查看和修改个人信息</p>
</a>
<a href="/employee/notifications" class="menu-card menu-employee">
<div class="menu-card-icon"><i data-lucide="mail"></i></div>
<h3 class="serif">出差通知查询</h3>
<p class="sans">查看最新的出差通知</p>
</a>
<a href="/employee/apply" class="menu-card menu-employee">
<div class="menu-card-icon"><i data-lucide="plane"></i></div>
<h3 class="serif">出差申请</h3>
<p class="sans">提交出差申请单</p>
</a>
<a href="/employee/task_confirm" class="menu-card menu-employee">
<div class="menu-card-icon"><i data-lucide="check-circle"></i></div>
<h3 class="serif">出差任务确认</h3>
<p class="sans">确认和完成出差任务</p>
</a>
</div>
)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_employee_profile(const httplib::Request& req, httplib::Response& res) {
    std::string empId = req.params.find("emp_id") != req.params.end() ? req.params.at("emp_id") : "";
    
    if (empId.empty()) {
        std::string html = get_employee_header();
        html += R"(
<div class="section-header">
<h2 class="section-title">个人信息 / Profile</h2>
<span class="section-meta">MANAGE YOUR INFORMATION</span>
</div>
<form method="get" action="/employee/profile">
<label>工号 / Employee ID</label>
<input type="text" name="emp_id" required placeholder="请输入工号">
<input type="submit" value="查询信息">
</form>
)";
        html += get_footer();
        res.set_content(html, "text/html");
        return;
    }
    
    std::string sql = "SELECT * FROM employee WHERE emp_id = '" + empId + "'";
    auto result = db.queryResult(sql);
    
    if (result.empty()) {
        std::string html = get_employee_header();
        html += R"(<div class="message message-error">员工不存在 / Employee not found</div>)";
        html += get_footer();
        res.set_content(html, "text/html");
        return;
    }
    
    auto& emp = result[0];
    std::string avatarLetter = emp["emp_name"].substr(0, 1);
    std::string html = get_employee_header();
    html += R"(
<div class="section-header">
<h2 class="section-title">个人信息 / Profile</h2>
<span class="section-meta">EMPLOYEE: )" + empId + R"(</span>
</div>
<div class="profile-section">
<div class="card">
<div class="profile-avatar">)" + avatarLetter + R"(</div>
<h3 style="font-family: 'Playfair Display', serif; font-size: 1.5rem; margin-bottom: 10px;">)" + emp["emp_name"] + R"(</h3>
<div style="color: var(--text-sub); margin-bottom: 20px;">)" + emp["emp_position"] + R"(</div>
<a href="/employee/profile" class="btn btn-primary" style="width: 100%;">返回查询</a>
</div>
<div class="card">
<form method="post" action="/employee/update_profile">
<input type="hidden" name="emp_id" value=")" + empId + R"(">
<div class="profile-info">
<div class="profile-item"><label>工号</label><span>)" + emp["emp_id"] + R"(</span></div>
<div class="profile-item"><label>姓名</label><span>)" + emp["emp_name"] + R"(</span></div>
<div class="profile-item"><label>性别</label><span>)" + emp["emp_gender"] + R"(</span></div>
<div class="profile-item"><label>部门</label><span>)" + emp["dept_id"] + R"(</span></div>
<div class="profile-item"><label>职位</label><span>)" + emp["emp_position"] + R"(</span></div>
<div class="profile-item"><label>身份证号</label><span>)" + emp["emp_id_card"] + R"(</span></div>
</div>
<label>联系电话 / Phone</label>
<input type="text" name="emp_phone" value=")" + emp["emp_phone"] + R"(">
<label>家庭住址 / Address</label>
<input type="text" name="emp_address" value=")" + emp["emp_address"] + R"(">
<label>邮箱 / Email</label>
<input type="text" name="emp_email" value=")" + emp["emp_email"] + R"(">
<input type="submit" value="修改信息">
</form>
</div>
</div>
)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_employee_update_profile(const httplib::Request& req, httplib::Response& res) {
    auto params = parse_form_data(req.body);
    std::string empId = params["emp_id"];
    std::string phone = params["emp_phone"];
    std::string address = params["emp_address"];
    std::string email = params["emp_email"];
    
    std::string sql = "UPDATE employee SET emp_phone = '" + phone + "', emp_address = '" + address + "', emp_email = '" + email + "' WHERE emp_id = '" + empId + "'";
    
    if (db.execute(sql)) {
        std::string html = get_employee_header();
        html += R"(<div class="message message-success">信息修改成功 / Profile updated successfully</div><a href="/employee/profile" class="btn btn-primary">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    } else {
        std::string html = get_employee_header();
        html += R"(<div class="message message-error">修改失败: )" + db.getLastError() + R"(</div><a href="/employee/profile" class="btn btn-primary">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    }
}

void handle_employee_notifications(const httplib::Request& req, httplib::Response& res) {
    std::string empId = req.params.find("emp_id") != req.params.end() ? req.params.at("emp_id") : "";
    
    if (empId.empty()) {
        std::string html = get_employee_header();
        html += R"(
<div class="section-header">
<h2 class="section-title">出差通知 / Notifications</h2>
<span class="section-meta">CHECK YOUR MESSAGES</span>
</div>
<form method="get" action="/employee/notifications">
<label>工号 / Employee ID</label>
<input type="text" name="emp_id" required placeholder="请输入工号">
<input type="submit" value="查询通知">
</form>
)";
        html += get_footer();
        res.set_content(html, "text/html");
        return;
    }
    
    std::string sql = "SELECT tn.*, bt.trip_location, bt.trip_start_time, bt.trip_end_time FROM trip_notification tn JOIN business_trip bt ON tn.trip_id = bt.trip_id WHERE bt.emp_id = '" + empId + "' ORDER BY tn.notify_send_time DESC";
    auto result = db.queryResult(sql);
    
    std::string html = get_employee_header();
    html += R"(
<div class="section-header">
<h2 class="section-title">出差通知 / Notifications</h2>
<span class="section-meta">EMPLOYEE: )" + empId + R"(</span>
</div>
)";
    
    if (result.empty()) {
        html += R"(<div class="card" style="text-align: center; padding: 40px;"><div style="font-size: 3rem; margin-bottom: 15px;">📭</div><p style="color: var(--text-sub);">暂无出差通知 / No notifications</p></div>)";
    } else {
        html += R"(<div class="table-container"><table><tr><th>通知编号</th><th>出差地点</th><th>出差时间</th><th>通知内容</th><th>发送时间</th><th>状态</th></tr>)";
        for (auto& row : result) {
            std::string status = (row["notify_read_status"] == "1") ? R"(<span style="color: var(--green);">已阅读 / Read</span>)" : R"(<span style="color: var(--orange);">未阅读 / Unread</span>)";
            html += R"(<tr><td>)" + row["notify_id"] + R"(</td><td>)" + row["trip_location"] + R"(</td><td>)" + row["trip_start_time"] + R"(</td><td>)" + row["notify_content"] + R"(</td><td>)" + row["notify_send_time"] + R"(</td><td>)" + status + R"(</td></tr>)";
        }
        html += R"(</table></div>)";
    }
    
    html += R"(<a href="/employee/notifications" class="btn btn-primary" style="margin-top: 20px;">返回查询</a>)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_employee_apply(const httplib::Request& req, httplib::Response& res) {
    std::string html = get_employee_header();
    html += R"(
<div class="section-header">
<h2 class="section-title">出差申请 / Apply</h2>
<span class="section-meta">SUBMIT YOUR REQUEST</span>
</div>
<form method="post" action="/employee/submit_apply">
<label>工号 / Employee ID</label>
<input type="text" name="emp_id" required placeholder="请输入工号">
<label>出差地点 / Location</label>
<input type="text" name="app_location" required placeholder="请输入出差地点">
<label>开始时间 / Start Time</label>
<input type="datetime-local" name="app_start_time" required>
<label>结束时间 / End Time</label>
<input type="datetime-local" name="app_end_time" required>
<label>申请理由 / Reason</label>
<textarea name="app_reason" required placeholder="请输入出差理由"></textarea>
<input type="submit" value="提交申请">
</form>
)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_employee_submit_apply(const httplib::Request& req, httplib::Response& res) {
    auto params = parse_form_data(req.body);
    std::string empId = params["emp_id"];
    std::string location = params["app_location"];
    std::string startTime = params["app_start_time"];
    std::string endTime = params["app_end_time"];
    std::string reason = params["app_reason"];
    
    std::string appId = "APP_" + startTime.substr(0, 4) + startTime.substr(5, 2) + startTime.substr(8, 2) + startTime.substr(11, 2) + startTime.substr(14, 2) + "_" + empId;
    
    std::string sql = "INSERT INTO trip_application (app_id, emp_id, app_location, app_start_time, app_end_time, app_reason, app_status, app_submit_time) VALUES ('" + appId + "', '" + empId + "', '" + location + "', '" + startTime + ":00', '" + endTime + ":00', '" + reason + "', '待审批', NOW())";
    
    if (db.execute(sql)) {
        std::string html = get_employee_header();
        html += R"(<div class="message message-success">申请提交成功 / Application submitted successfully</div><a href="/employee/apply" class="btn btn-primary">继续申请</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    } else {
        std::string html = get_employee_header();
        html += R"(<div class="message message-error">提交失败: )" + db.getLastError() + R"(</div><a href="/employee/apply" class="btn btn-primary">返回重试</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    }
}

void handle_employee_task_confirm(const httplib::Request& req, httplib::Response& res) {
    std::string empId = req.params.find("emp_id") != req.params.end() ? req.params.at("emp_id") : "";
    
    if (empId.empty()) {
        std::string html = get_employee_header();
        html += R"(
<div class="section-header">
<h2 class="section-title">出差任务确认 / Task Confirmation</h2>
<span class="section-meta">MANAGE YOUR TRIPS</span>
</div>
<form method="get" action="/employee/task_confirm">
<label>工号 / Employee ID</label>
<input type="text" name="emp_id" required placeholder="请输入工号">
<input type="submit" value="查询任务">
</form>
)";
        html += get_footer();
        res.set_content(html, "text/html");
        return;
    }
    
    std::string sql = "SELECT * FROM business_trip WHERE emp_id = '" + empId + "' ORDER BY trip_start_time DESC";
    auto result = db.queryResult(sql);
    
    std::string html = get_employee_header();
    html += R"(
<div class="section-header">
<h2 class="section-title">出差任务确认 / Task Confirmation</h2>
<span class="section-meta">EMPLOYEE: )" + empId + R"(</span>
</div>
)";
    
    if (result.empty()) {
        html += R"(<div class="card" style="text-align: center; padding: 40px;"><div style="font-size: 3rem; margin-bottom: 15px;">✈️</div><p style="color: var(--text-sub);">暂无出差任务 / No trip tasks</p></div>)";
    } else {
        html += R"(<div class="table-container"><table><tr><th>出差编号</th><th>出差地点</th><th>开始时间</th><th>结束时间</th><th>任务描述</th><th>状态</th><th>操作</th></tr>)";
        for (auto& row : result) {
            std::string statusColor = "";
            if (row["trip_status"] == "待确认") statusColor = "color: var(--orange);";
            else if (row["trip_status"] == "进行中") statusColor = "color: var(--blue);";
            else if (row["trip_status"] == "已完成") statusColor = "color: var(--green);";
            
            std::string actions = "";
            if (row["trip_status"] == "待确认") {
                actions = R"(<div class="table-actions"><form method="post" action="/employee/confirm_task" style="margin: 0;"><input type="hidden" name="trip_id" value=")" + row["trip_id"] + R"("><input type="hidden" name="emp_id" value=")" + empId + R"("><input type="submit" value="确认任务" class="btn btn-success" style="padding: 6px 12px; font-size: 12px;"></form></div>)";
            } else if (row["trip_status"] == "进行中") {
                actions = R"(<div class="table-actions"><form method="post" action="/employee/complete_task" style="margin: 0;"><input type="hidden" name="trip_id" value=")" + row["trip_id"] + R"("><input type="hidden" name="emp_id" value=")" + empId + R"("><input type="submit" value="完成任务" class="btn btn-primary" style="padding: 6px 12px; font-size: 12px;"></form></div>)";
            }
            
            html += R"(<tr><td>)" + row["trip_id"] + R"(</td><td>)" + row["trip_location"] + R"(</td><td>)" + row["trip_start_time"] + R"(</td><td>)" + row["trip_end_time"] + R"(</td><td>)" + row["trip_description"] + R"(</td><td style=")" + statusColor + R"(">)" + row["trip_status"] + R"(</td><td>)" + actions + R"(</td></tr>)";
        }
        html += R"(</table></div>)";
    }
    
    html += R"(<a href="/employee/task_confirm" class="btn btn-primary" style="margin-top: 20px;">返回查询</a>)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_employee_confirm_task(const httplib::Request& req, httplib::Response& res) {
    auto params = parse_form_data(req.body);
    std::string tripId = params["trip_id"];
    
    std::string sql = "UPDATE business_trip SET trip_status = '进行中' WHERE trip_id = '" + tripId + "'";
    
    if (db.execute(sql)) {
        std::string html = get_employee_header();
        html += R"(<div class="message message-success">任务确认成功 / Task confirmed</div><a href="/employee/task_confirm" class="btn btn-primary">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    } else {
        std::string html = get_employee_header();
        html += R"(<div class="message message-error">确认失败: )" + db.getLastError() + R"(</div><a href="/employee/task_confirm" class="btn btn-primary">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    }
}

void handle_employee_complete_task(const httplib::Request& req, httplib::Response& res) {
    auto params = parse_form_data(req.body);
    std::string tripId = params["trip_id"];
    
    std::string sql = "UPDATE business_trip SET trip_status = '已完成' WHERE trip_id = '" + tripId + "'";
    
    if (db.execute(sql)) {
        std::string html = get_employee_header();
        html += R"(<div class="message message-success">任务完成成功 / Task completed</div><a href="/employee/task_confirm" class="btn btn-primary">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    } else {
        std::string html = get_employee_header();
        html += R"(<div class="message message-error">操作失败: )" + db.getLastError() + R"(</div><a href="/employee/task_confirm" class="btn btn-primary">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    }
}
