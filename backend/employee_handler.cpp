#include "employee_handler.h"
#include <sstream>

std::string get_employee_header() {
    return R"(<!DOCTYPE html><html lang="zh-CN"><head>
<meta charset="UTF-8"><meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>员工端 - 员工出差管理系统</title>
<link rel="stylesheet" href="/css/style.css">
<script src="https://unpkg.com/lucide@latest"></script>
</head><body>
<div class="app-layout">
<aside class="sidebar">
<div class="sidebar-logo">TRIP MANAGER</div>
<nav class="sidebar-nav">
<div class="sidebar-section">员工导航</div>
<a href="/employee" class="sidebar-link active"><i data-lucide="layout-dashboard"></i><span>工作台</span></a>
<a href="/employee/profile" class="sidebar-link"><i data-lucide="id-card"></i><span>个人信息</span></a>
<a href="/employee/notifications" class="sidebar-link"><i data-lucide="bell"></i><span>出差通知</span></a>
<a href="/employee/apply" class="sidebar-link"><i data-lucide="file-text"></i><span>出差申请</span></a>
<a href="/employee/task_confirm" class="sidebar-link"><i data-lucide="check-square"></i><span>任务确认</span></a>
<div class="sidebar-section" style="margin-top: 16px;">导航</div>
<a href="/" class="sidebar-link"><i data-lucide="home"></i><span>返回首页</span></a>
<a href="/admin" class="sidebar-link"><i data-lucide="settings"></i><span>管理端</span></a>
</nav>
</aside>
<div class="main-content">
<header class="topbar">
<div class="topbar-title">员工工作台</div>
<div class="topbar-actions">
<a href="/"><i data-lucide="home"></i> 首页</a>
<a href="/employee"><i data-lucide="user"></i> 员工端</a>
<a href="/admin"><i data-lucide="shield"></i> 管理端</a>
</div>
</header>
<div class="page-content">)";
}

void handle_employee_index(const httplib::Request& req, httplib::Response& res) {
    auto deptCount = db.queryResult("SELECT COUNT(*) as c FROM department");
    auto empCount = db.queryResult("SELECT COUNT(*) as c FROM employee");
    auto tripCount = db.queryResult("SELECT COUNT(*) as c FROM business_trip");
    auto pendCount = db.queryResult("SELECT COUNT(*) as c FROM trip_application WHERE app_status = '待审批'");
    std::string depts = deptCount.empty() ? "0" : deptCount[0]["c"];
    std::string emps = empCount.empty() ? "0" : empCount[0]["c"];
    std::string trips = tripCount.empty() ? "0" : tripCount[0]["c"];
    std::string pend = pendCount.empty() ? "0" : pendCount[0]["c"];
    
    std::string html = get_employee_header();
    html += R"(
<div class="page-header fade-up">
<h1>员工工作台</h1>
<p>管理个人信息、查看通知、提交出差申请、确认出差任务</p>
</div>
<div class="stats-row fade-up d1">
<div class="stat-item"><div class="stat-icon blue"><i data-lucide="grid"></i></div><div class="stat-content"><div class="num">4</div><div class="lbl">功能模块</div></div></div>
<div class="stat-item"><div class="stat-icon green"><i data-lucide="building"></i></div><div class="stat-content"><div class="num">)" + depts + R"(</div><div class="lbl">部门数量</div></div></div>
<div class="stat-item"><div class="stat-icon orange"><i data-lucide="users"></i></div><div class="stat-content"><div class="num">)" + emps + R"(</div><div class="lbl">员工数量</div></div></div>
<div class="stat-item"><div class="stat-icon red"><i data-lucide="clock"></i></div><div class="stat-content"><div class="num">)" + pend + R"(</div><div class="lbl">待审批</div></div></div>
</div>
<div class="card fade-up d2">
<div class="card-header"><h3><i data-lucide="zap"></i>快速操作</h3></div>
<div style="display: grid; grid-template-columns: repeat(4, 1fr); gap: 12px;">
<a href="/employee/profile" style="display: flex; flex-direction: column; align-items: center; gap: 8px; padding: 20px; border: 1px solid #e5e7eb; border-radius: 8px; text-decoration: none; color: #1f2937; transition: all 0.2s;" onmouseover="this.style.borderColor='#1677ff'; this.style.boxShadow='0 2px 8px rgba(22,119,255,0.1)'" onmouseout="this.style.borderColor='#e5e7eb'; this.style.boxShadow='none'">
<div style="width: 44px; height: 44px; border-radius: 10px; background: #e6f4ff; display: flex; align-items: center; justify-content: center;"><i data-lucide="user-circle" style="width: 22px; height: 22px; color: #1677ff;"></i></div>
<span style="font-size: 13px; font-weight: 500;">个人信息</span>
</a>
<a href="/employee/notifications" style="display: flex; flex-direction: column; align-items: center; gap: 8px; padding: 20px; border: 1px solid #e5e7eb; border-radius: 8px; text-decoration: none; color: #1f2937; transition: all 0.2s;" onmouseover="this.style.borderColor='#1677ff'; this.style.boxShadow='0 2px 8px rgba(22,119,255,0.1)'" onmouseout="this.style.borderColor='#e5e7eb'; this.style.boxShadow='none'">
<div style="width: 44px; height: 44px; border-radius: 10px; background: #f6ffed; display: flex; align-items: center; justify-content: center;"><i data-lucide="bell" style="width: 22px; height: 22px; color: #52c41a;"></i></div>
<span style="font-size: 13px; font-weight: 500;">出差通知</span>
</a>
<a href="/employee/apply" style="display: flex; flex-direction: column; align-items: center; gap: 8px; padding: 20px; border: 1px solid #e5e7eb; border-radius: 8px; text-decoration: none; color: #1f2937; transition: all 0.2s;" onmouseover="this.style.borderColor='#1677ff'; this.style.boxShadow='0 2px 8px rgba(22,119,255,0.1)'" onmouseout="this.style.borderColor='#e5e7eb'; this.style.boxShadow='none'">
<div style="width: 44px; height: 44px; border-radius: 10px; background: #fff7e6; display: flex; align-items: center; justify-content: center;"><i data-lucide="send" style="width: 22px; height: 22px; color: #fa8c16;"></i></div>
<span style="font-size: 13px; font-weight: 500;">出差申请</span>
</a>
<a href="/employee/task_confirm" style="display: flex; flex-direction: column; align-items: center; gap: 8px; padding: 20px; border: 1px solid #e5e7eb; border-radius: 8px; text-decoration: none; color: #1f2937; transition: all 0.2s;" onmouseover="this.style.borderColor='#1677ff'; this.style.boxShadow='0 2px 8px rgba(22,119,255,0.1)'" onmouseout="this.style.borderColor='#e5e7eb'; this.style.boxShadow='none'">
<div style="width: 44px; height: 44px; border-radius: 10px; background: #f0f5ff; display: flex; align-items: center; justify-content: center;"><i data-lucide="check-square" style="width: 22px; height: 22px; color: #597ef7;"></i></div>
<span style="font-size: 13px; font-weight: 500;">任务确认</span>
</a>
</div>
</div>
<div class="card fade-up d3">
<div class="card-header"><h3><i data-lucide="bar-chart-2"></i>系统数据概览</h3></div>
<div style="display: grid; grid-template-columns: repeat(3, 1fr); gap: 12px;">
<div style="padding: 14px; background: #f9fafb; border-radius: 6px; text-align: center;">
<div style="font-size: 22px; font-weight: 700; color: #1677ff;">)" + trips + R"(</div>
<div style="font-size: 12px; color: #6b7280;">出差任务总数</div>
</div>
<div style="padding: 14px; background: #f9fafb; border-radius: 6px; text-align: center;">
<div style="font-size: 22px; font-weight: 700; color: #52c41a;">)" + emps + R"(</div>
<div style="font-size: 12px; color: #6b7280;">在职员工</div>
</div>
<div style="padding: 14px; background: #f9fafb; border-radius: 6px; text-align: center;">
<div style="font-size: 22px; font-weight: 700; color: #fa8c16;">24/7</div>
<div style="font-size: 12px; color: #6b7280;">系统运行</div>
</div>
</div>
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
<div class="page-header fade-up">
<h1>个人信息</h1>
<p>输入工号查看个人资料</p>
</div>
<div class="card fade-up d1" style="max-width: 480px;">
<div class="card-header"><h3><i data-lucide="search"></i>查询工号</h3></div>
<div class="form-section" style="margin: 0; border: none; box-shadow: none; padding: 0;">
<div class="form-group"><label>工号</label><input type="text" name="emp_id" form="pf" required placeholder="例如 E001"></div>
<div class="form-row" style="margin-top: 12px;">
<form id="pf" method="get" action="/employee/profile" style="margin: 0;">
<button type="submit" class="btn btn-primary"><i data-lucide="search"></i> 查询</button>
</form>
</div>
</div>
</div>
)";
        html += get_footer();
        res.set_content(html, "text/html");
        return;
    }
    
    std::string sql = "SELECT * FROM employee WHERE emp_id = '" + empId + "'";
    auto result = db.queryResult(sql);
    
    if (result.empty()) {
        std::string html = get_employee_header();
        html += R"(<div class="alert alert-error fade-up"><i data-lucide="alert-circle"></i> 员工不存在</div><a href="/employee/profile" class="btn btn-default">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
        return;
    }
    
    auto& emp = result[0];
    auto ts = db.queryResult("SELECT COUNT(*) as t, SUM(CASE WHEN trip_status='已完成' THEN 1 ELSE 0 END) as d, SUM(CASE WHEN trip_status='进行中' THEN 1 ELSE 0 END) as o FROM business_trip WHERE emp_id = '" + empId + "'");
    std::string total = ts.empty()?"0":ts[0]["t"];
    std::string done = ts.empty()?"0":ts[0]["d"]; if(done=="NULL")done="0";
    std::string ong = ts.empty()?"0":ts[0]["o"]; if(ong=="NULL")ong="0";
    
    auto deptR = db.queryResult("SELECT dept_name FROM department WHERE dept_id = '" + emp["dept_id"] + "'");
    std::string dept = deptR.empty() ? emp["dept_id"] : deptR[0]["dept_name"];
    
    auto tripsR = db.queryResult("SELECT trip_location, trip_start_time, trip_end_time, trip_status FROM business_trip WHERE emp_id = '" + empId + "' ORDER BY trip_start_time DESC LIMIT 5");
    
    std::string html = get_employee_header();
    html += R"(
<div class="page-header fade-up">
<h1>个人信息</h1>
</div>
<div class="stats-row fade-up d1">
<div class="stat-item"><div class="stat-icon blue"><i data-lucide="plane"></i></div><div class="stat-content"><div class="num">)" + total + R"(</div><div class="lbl">总出差</div></div></div>
<div class="stat-item"><div class="stat-icon orange"><i data-lucide="loader"></i></div><div class="stat-content"><div class="num">)" + ong + R"(</div><div class="lbl">进行中</div></div></div>
<div class="stat-item"><div class="stat-icon green"><i data-lucide="check-circle"></i></div><div class="stat-content"><div class="num">)" + done + R"(</div><div class="lbl">已完成</div></div></div>
</div>
<div class="profile-card fade-up d2">
<div class="profile-head">
<div class="profile-avatar">)" + emp["emp_name"].substr(0, 1) + R"(</div>
<div><h2>)" + emp["emp_name"] + R"(</h2><div class="sub">)" + emp["emp_position"] + R"( · )" + dept + R"(</div></div>
</div>
<div class="info-grid">
<div class="info-item"><label>工号</label><span class="mono">)" + emp["emp_id"] + R"(</span></div>
<div class="info-item"><label>姓名</label><span>)" + emp["emp_name"] + R"(</span></div>
<div class="info-item"><label>性别</label><span>)" + emp["emp_gender"] + R"(</span></div>
<div class="info-item"><label>部门</label><span>)" + dept + R"(</span></div>
<div class="info-item"><label>职位</label><span>)" + emp["emp_position"] + R"(</span></div>
<div class="info-item"><label>身份证号</label><span class="mono">)" + emp["emp_id_card"] + R"(</span></div>
<div class="info-item"><label>薪资账号</label><span class="mono">)" + emp["emp_salary_account"] + R"(</span></div>
<div class="info-item"><label>公务卡号</label><span class="mono">)" + emp["emp_business_card"] + R"(</span></div>
</div>
</div>
<div style="display: grid; grid-template-columns: 1fr 1fr; gap: 16px; margin-bottom: 16px;" class="fade-up d3">
<div class="form-section">
<h3>编辑联系方式</h3>
<form method="post" action="/employee/update_profile">
<input type="hidden" name="emp_id" value=")" + empId + R"(">
<div class="form-group"><label>联系电话</label><input type="text" name="emp_phone" value=")" + emp["emp_phone"] + R"("></div>
<div class="form-group"><label>邮箱</label><input type="text" name="emp_email" value=")" + emp["emp_email"] + R"("></div>
<div class="form-group"><label>家庭住址</label><input type="text" name="emp_address" value=")" + emp["emp_address"] + R"("></div>
<button type="submit" class="btn btn-primary"><i data-lucide="save"></i> 保存</button>
</form>
</div>
<div class="card" style="margin: 0;">
<div class="card-header"><h3><i data-lucide="activity"></i>出差记录</h3></div>
)";
    if (tripsR.empty()) {
        html += R"(<p style="color: #9ca3af; font-size: 13px;">暂无出差记录</p>)";
    } else {
        html += R"(<div class="activity-list">)";
        for (auto& t : tripsR) {
            std::string c = t["trip_status"]=="已完成"?"#52c41a":(t["trip_status"]=="进行中"?"#1677ff":"#fa8c16");
            std::string tagC = t["trip_status"]=="已完成"?"tag-success":(t["trip_status"]=="进行中"?"tag-info":"tag-warning");
            html += R"(<div class="activity-item" style="border-left-color: )" + c + R"(;">
<div class="content"><div class="title">)" + t["trip_location"] + R"(</div><div class="time">)" + t["trip_start_time"] + R"( - )" + t["trip_end_time"] + R"(</div></div>
<span class="tag )" + tagC + R"(">)" + t["trip_status"] + R"(</span>
</div>)";
        }
        html += R"(</div>)";
    }
    html += R"(</div></div><a href="/employee/profile" class="btn btn-default">重新查询</a>)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_employee_update_profile(const httplib::Request& req, httplib::Response& res) {
    auto params = parse_form_data(req.body);
    std::string empId = params["emp_id"];
    std::string sql = "UPDATE employee SET emp_phone = '" + params["emp_phone"] + "', emp_address = '" + params["emp_address"] + "', emp_email = '" + params["emp_email"] + "' WHERE emp_id = '" + empId + "'";
    if (db.execute(sql)) {
        std::string html = get_employee_header();
        html += R"(<div class="alert alert-success fade-up"><i data-lucide="check-circle"></i> 信息修改成功</div><a href="/employee/profile?emp_id=)" + empId + R"(" class="btn btn-primary">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    } else {
        std::string html = get_employee_header();
        html += R"(<div class="alert alert-error fade-up"><i data-lucide="alert-circle"></i> 修改失败</div><a href="/employee/profile?emp_id=)" + empId + R"(" class="btn btn-default">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    }
}

void handle_employee_notifications(const httplib::Request& req, httplib::Response& res) {
    std::string empId = req.params.find("emp_id") != req.params.end() ? req.params.at("emp_id") : "";
    
    if (empId.empty()) {
        std::string html = get_employee_header();
        html += R"(
<div class="page-header fade-up"><h1>出差通知</h1><p>输入工号查询出差通知</p></div>
<div class="card fade-up d1" style="max-width: 480px;">
<div class="card-header"><h3><i data-lucide="search"></i>查询工号</h3></div>
<div class="form-section" style="margin: 0; border: none; box-shadow: none; padding: 0;">
<div class="form-group"><label>工号</label><input type="text" name="emp_id" form="nf" required placeholder="例如 E001"></div>
<form id="nf" method="get" action="/employee/notifications" style="margin-top: 8px;">
<button type="submit" class="btn btn-primary"><i data-lucide="search"></i> 查询</button>
</form>
</div>
</div>
)";
        html += get_footer();
        res.set_content(html, "text/html");
        return;
    }
    
    auto result = db.queryResult("SELECT tn.*, bt.trip_location, bt.trip_start_time FROM trip_notification tn JOIN business_trip bt ON tn.trip_id = bt.trip_id WHERE bt.emp_id = '" + empId + "' ORDER BY tn.notify_send_time DESC");
    
    std::string html = get_employee_header();
    html += R"(
<div class="page-header fade-up"><h1>出差通知</h1></div>
)";
    
    if (result.empty()) {
        html += R"(<div class="empty fade-up d1"><svg xmlns="http://www.w3.org/2000/svg" width="40" height="40" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M22 12h-6l-2 3H10l-2-3H2"></path><path d="M5.45 5.11L2 12v6a2 2 0 0 0 2 2h16a2 2 0 0 0 2-2v-6l-3.45-6.89A2 2 0 0 0 16.76 4H7.24a2 2 0 0 0-1.79 1.11z"></path></svg><h4>暂无通知</h4><p>没有与您相关的出差通知</p></div>)";
    } else {
        int unread = 0;
        for (auto& r : result) if (r["notify_read_status"] == "0") unread++;
        
        html += R"(<div class="stats-row fade-up d1">
<div class="stat-item"><div class="stat-icon blue"><i data-lucide="bell"></i></div><div class="stat-content"><div class="num">)" + std::to_string(result.size()) + R"(</div><div class="lbl">总通知</div></div></div>
<div class="stat-item"><div class="stat-icon orange"><i data-lucide="circle"></i></div><div class="stat-content"><div class="num">)" + std::to_string(unread) + R"(</div><div class="lbl">未读</div></div></div>
<div class="stat-item"><div class="stat-icon green"><i data-lucide="check"></i></div><div class="stat-content"><div class="num">)" + std::to_string((int)result.size()-unread) + R"(</div><div class="lbl">已读</div></div></div>
</div>
<div class="table-wrap fade-up d2"><table><tr><th>出差地点</th><th>时间</th><th>通知内容</th><th>发送时间</th><th>状态</th></tr>)";
        for (auto& row : result) {
            std::string b = (row["notify_read_status"] == "1")
                ? R"(<span class="tag tag-success">已读</span>)"
                : R"(<span class="tag tag-warning">未读</span>)";
            html += R"(<tr><td>)" + row["trip_location"] + R"(</td><td class="mono-cell">)" + row["trip_start_time"] + R"(</td><td class="text-cell">)" + row["notify_content"] + R"(</td><td class="mono-cell">)" + row["notify_send_time"] + R"(</td><td>)" + b + R"(</td></tr>)";
        }
        html += R"(</table></div>)";
    }
    html += R"(<a href="/employee/notifications" class="btn btn-default"><i data-lucide="search"></i> 重新查询</a>)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_employee_apply(const httplib::Request& req, httplib::Response& res) {
    auto pend = db.queryResult("SELECT COUNT(*) as c FROM trip_application WHERE app_status = '待审批'");
    auto totalA = db.queryResult("SELECT COUNT(*) as c FROM trip_application");
    std::string pc = pend.empty()?"0":pend[0]["c"];
    std::string tc = totalA.empty()?"0":totalA[0]["c"];
    
    std::string html = get_employee_header();
    html += R"(
<div class="page-header fade-up"><h1>出差申请</h1><p>提交出差申请，等待管理员审批</p></div>
<div style="display: grid; grid-template-columns: 1fr 1fr; gap: 16px; margin-bottom: 16px;" class="fade-up d1">
<div class="form-section" style="margin: 0;">
<h3>出差申请表</h3>
<form method="post" action="/employee/submit_apply">
<div class="form-row">
<div class="form-group"><label>工号<span class="required">*</span></label><input type="text" name="emp_id" required placeholder="E001"></div>
<div class="form-group"><label>出差地点<span class="required">*</span></label><input type="text" name="app_location" required placeholder="上海"></div>
</div>
<div class="form-row">
<div class="form-group"><label>开始时间<span class="required">*</span></label><input type="datetime-local" name="app_start_time" required></div>
<div class="form-group"><label>结束时间<span class="required">*</span></label><input type="datetime-local" name="app_end_time" required></div>
</div>
<div class="form-group"><label>申请理由<span class="required">*</span></label><textarea name="app_reason" required placeholder="请说明出差目的和具体事项"></textarea></div>
<div class="form-actions">
<button type="submit" class="btn btn-primary"><i data-lucide="send"></i> 提交申请</button>
<button type="reset" class="btn btn-default">重置</button>
</div>
</form>
</div>
<div style="display: flex; flex-direction: column; gap: 16px;">
<div class="card" style="margin: 0;">
<div class="card-header"><h3><i data-lucide="bar-chart-2"></i>申请概况</h3></div>
<div style="display: grid; grid-template-columns: 1fr 1fr; gap: 12px;">
<div style="padding: 14px; background: #f9fafb; border-radius: 6px; text-align: center;"><div style="font-size: 20px; font-weight: 700; color: #1677ff;">)" + tc + R"(</div><div style="font-size: 12px; color: #6b7280;">总申请数</div></div>
<div style="padding: 14px; background: #f9fafb; border-radius: 6px; text-align: center;"><div style="font-size: 20px; font-weight: 700; color: #fa8c16;">)" + pc + R"(</div><div style="font-size: 12px; color: #6b7280;">待审批</div></div>
</div>
</div>
<div class="card" style="margin: 0;">
<div class="card-header"><h3><i data-lucide="info"></i>提示</h3></div>
<div style="display: flex; flex-direction: column; gap: 10px; font-size: 13px; color: #6b7280;">
<div style="display: flex; align-items: center; gap: 8px;"><span class="tag tag-warning">待审批</span> 等待处理</div>
<div style="display: flex; align-items: center; gap: 8px;"><span class="tag tag-success">已批准</span> 生成任务</div>
<div style="display: flex; align-items: center; gap: 8px;"><span class="tag tag-danger">已驳回</span> 可重提</div>
</div>
</div>
</div>
</div>
)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_employee_submit_apply(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);
    std::string appId = "APP_" + p["app_start_time"].substr(0, 4) + p["app_start_time"].substr(5, 2) + p["app_start_time"].substr(8, 2) + p["app_start_time"].substr(11, 2) + p["app_start_time"].substr(14, 2) + "_" + p["emp_id"];
    std::string sql = "INSERT INTO trip_application (app_id, emp_id, app_location, app_start_time, app_end_time, app_reason, app_status, app_submit_time) VALUES ('" + appId + "', '" + p["emp_id"] + "', '" + p["app_location"] + "', '" + p["app_start_time"] + ":00', '" + p["app_end_time"] + ":00', '" + p["app_reason"] + "', '待审批', NOW())";
    if (db.execute(sql)) {
        std::string html = get_employee_header();
        html += R"(<div class="alert alert-success fade-up"><i data-lucide="check-circle"></i> 申请已提交，等候审批</div><a href="/employee/apply" class="btn btn-primary">继续申请</a> <a href="/employee/task_confirm?emp_id=)" + p["emp_id"] + R"(" class="btn btn-default">查看任务</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    } else {
        std::string html = get_employee_header();
        html += R"(<div class="alert alert-error fade-up"><i data-lucide="alert-circle"></i> 提交失败</div><a href="/employee/apply" class="btn btn-default">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    }
}

void handle_employee_task_confirm(const httplib::Request& req, httplib::Response& res) {
    std::string empId = req.params.find("emp_id") != req.params.end() ? req.params.at("emp_id") : "";
    
    if (empId.empty()) {
        auto all = db.queryResult("SELECT COUNT(*) as c FROM business_trip");
        auto pend = db.queryResult("SELECT COUNT(*) as c FROM business_trip WHERE trip_status = '待确认'");
        std::string ac = all.empty()?"0":all[0]["c"];
        std::string pc = pend.empty()?"0":pend[0]["c"];
        
        std::string html = get_employee_header();
        html += R"(
<div class="page-header fade-up"><h1>出差任务确认</h1><p>查看和管理自己的出差任务</p></div>
<div style="display: grid; grid-template-columns: 1fr 1fr; gap: 16px;" class="fade-up d1">
<div class="card" style="margin: 0;">
<div class="card-header"><h3><i data-lucide="search"></i>查询任务</h3></div>
<div style="padding: 0;">
<div class="form-group"><label>工号</label><input type="text" name="emp_id" form="tf" required placeholder="例如 E001"></div>
<form id="tf" method="get" action="/employee/task_confirm" style="margin-top: 8px;">
<button type="submit" class="btn btn-primary"><i data-lucide="search"></i> 查询</button>
</form>
</div>
</div>
<div class="card" style="margin: 0;">
<div class="card-header"><h3><i data-lucide="bar-chart-2"></i>平台任务概览</h3></div>
<div style="display: grid; grid-template-columns: 1fr 1fr; gap: 12px;">
<div style="padding: 14px; background: #f9fafb; border-radius: 6px; text-align: center;"><div style="font-size: 20px; font-weight: 700; color: #1677ff;">)" + ac + R"(</div><div style="font-size: 12px; color: #6b7280;">总任务</div></div>
<div style="padding: 14px; background: #f9fafb; border-radius: 6px; text-align: center;"><div style="font-size: 20px; font-weight: 700; color: #fa8c16;">)" + pc + R"(</div><div style="font-size: 12px; color: #6b7280;">待确认</div></div>
</div>
<div style="display: flex; flex-direction: column; gap: 6px; margin-top: 12px; font-size: 13px; color: #6b7280;">
<div style="display: flex; align-items: center; gap: 6px;"><span class="tag tag-warning">待确认</span> 需确认</div>
<div style="display: flex; align-items: center; gap: 6px;"><span class="tag tag-info">进行中</span> 执行中</div>
<div style="display: flex; align-items: center; gap: 6px;"><span class="tag tag-success">已完成</span> 结束</div>
</div>
</div>
</div>
)";
        html += get_footer();
        res.set_content(html, "text/html");
        return;
    }
    
    auto result = db.queryResult("SELECT * FROM business_trip WHERE emp_id = '" + empId + "' ORDER BY trip_start_time DESC");
    
    std::string html = get_employee_header();
    html += R"(<div class="page-header fade-up"><h1>出差任务确认</h1></div>)";
    
    if (result.empty()) {
        html += R"(<div class="empty fade-up d1"><svg xmlns="http://www.w3.org/2000/svg" width="40" height="40" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M22 12h-6l-2 3H10l-2-3H2"></path></svg><h4>暂无任务</h4><p>没有与您相关的出差任务</p></div>)";
    } else {
        int pe=0, og=0, dn=0;
        for (auto& r : result) {
            if (r["trip_status"] == "待确认") pe++; else if (r["trip_status"] == "进行中") og++; else dn++;
        }
        html += R"(<div class="stats-row fade-up d1">
<div class="stat-item"><div class="stat-icon orange"><i data-lucide="clock"></i></div><div class="stat-content"><div class="num">)" + std::to_string(pe) + R"(</div><div class="lbl">待确认</div></div></div>
<div class="stat-item"><div class="stat-icon blue"><i data-lucide="loader"></i></div><div class="stat-content"><div class="num">)" + std::to_string(og) + R"(</div><div class="lbl">进行中</div></div></div>
<div class="stat-item"><div class="stat-icon green"><i data-lucide="check-circle"></i></div><div class="stat-content"><div class="num">)" + std::to_string(dn) + R"(</div><div class="lbl">已完成</div></div></div>
</div>
<div class="table-wrap fade-up d2"><table><tr><th>编号</th><th>地点</th><th>开始时间</th><th>结束时间</th><th>描述</th><th>状态</th><th>操作</th></tr>)";
        for (auto& row : result) {
            std::string badge;
            if (row["trip_status"] == "待确认") badge = R"(<span class="tag tag-warning">待确认</span>)";
            else if (row["trip_status"] == "进行中") badge = R"(<span class="tag tag-info">进行中</span>)";
            else badge = R"(<span class="tag tag-success">已完成</span>)";
            
            std::string actions = "";
            if (row["trip_status"] == "待确认")
                actions = R"(<form method="post" action="/employee/confirm_task" style="display:inline"><input type="hidden" name="trip_id" value=")" + row["trip_id"] + R"("><input type="hidden" name="emp_id" value=")" + empId + R"("><button class="btn btn-success btn-sm"><i data-lucide="check"></i>确认</button></form>)";
            else if (row["trip_status"] == "进行中")
                actions = R"(<form method="post" action="/employee/complete_task" style="display:inline"><input type="hidden" name="trip_id" value=")" + row["trip_id"] + R"("><input type="hidden" name="emp_id" value=")" + empId + R"("><button class="btn btn-primary btn-sm"><i data-lucide="check-circle"></i>完成</button></form>)";
            
            html += R"(<tr><td class="mono-cell">)" + row["trip_id"] + R"(</td><td>)" + row["trip_location"] + R"(</td><td class="mono-cell">)" + row["trip_start_time"] + R"(</td><td class="mono-cell">)" + row["trip_end_time"] + R"(</td><td class="text-cell">)" + row["trip_description"] + R"(</td><td>)" + badge + R"(</td><td class="actions">)" + actions + R"(</td></tr>)";
        }
        html += R"(</table></div>)";
    }
    html += R"(<a href="/employee/task_confirm" class="btn btn-default"><i data-lucide="search"></i> 重新查询</a>)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_employee_confirm_task(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);
    if (db.execute("UPDATE business_trip SET trip_status = '进行中' WHERE trip_id = '" + p["trip_id"] + "'")) {
        std::string html = get_employee_header();
        html += R"(<div class="alert alert-success fade-up"><i data-lucide="check-circle"></i> 任务已确认</div><a href="/employee/task_confirm?emp_id=)" + p["emp_id"] + R"(" class="btn btn-primary">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    } else {
        std::string html = get_employee_header();
        html += R"(<div class="alert alert-error fade-up"><i data-lucide="alert-circle"></i> 操作失败</div><a href="/employee/task_confirm?emp_id=)" + p["emp_id"] + R"(" class="btn btn-default">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    }
}

void handle_employee_complete_task(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);
    if (db.execute("UPDATE business_trip SET trip_status = '已完成' WHERE trip_id = '" + p["trip_id"] + "'")) {
        std::string html = get_employee_header();
        html += R"(<div class="alert alert-success fade-up"><i data-lucide="check-circle"></i> 任务已完成</div><a href="/employee/task_confirm?emp_id=)" + p["emp_id"] + R"(" class="btn btn-primary">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    } else {
        std::string html = get_employee_header();
        html += R"(<div class="alert alert-error fade-up"><i data-lucide="alert-circle"></i> 操作失败</div><a href="/employee/task_confirm?emp_id=)" + p["emp_id"] + R"(" class="btn btn-default">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    }
}
