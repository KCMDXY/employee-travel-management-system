/*
 * employee_handler.cpp — 员工端业务处理器
 *
 * 职责：接收员工端HTTP请求 → 查询数据库 → 生成HTML → 返回响应
 * 所有页面采用服务端渲染（SSR）模式，C++后端直接拼接完整HTML字符串
 */

#include "employee_handler.h"
#include <sstream>

// ============================================================
// 公共模板函数
// ============================================================

/*
 * get_employee_header()
 * 生成员工端所有页面公用的 HTML 头部 + 侧边栏导航 + 顶部工具栏
 * 包含：Lucide 图标库 CDN、CSS 样式引用、双栏布局容器（sidebar + main-content）
 * 被每个页面处理器函数在生成 HTML 时首先调用
 */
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
<div class="sidebar-section">员工导航</div>
<div class="sidebar-nav">
<a href="/employee" class="sidebar-link active"><i data-lucide="layout-dashboard"></i><span>工作台</span></a>
<a href="/employee/profile" class="sidebar-link"><i data-lucide="id-card"></i><span>个人信息</span></a>
<a href="/employee/notifications" class="sidebar-link"><i data-lucide="bell"></i><span>出差通知</span></a>
<a href="/employee/apply" class="sidebar-link"><i data-lucide="file-text"></i><span>出差申请</span></a>
<a href="/employee/task_confirm" class="sidebar-link"><i data-lucide="check-square"></i><span>任务确认</span></a>
<div class="sidebar-section" style="margin-top: 16px;">导航</div>
<a href="/" class="sidebar-link"><i data-lucide="home"></i><span>返回首页</span></a>
<a href="/admin" class="sidebar-link"><i data-lucide="settings"></i><span>管理端</span></a>
</div>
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

// ============================================================
// ① 工作台首页（/employee）
// ============================================================

/*
 * 功能：员工端首页 / 工作台 Dashboard
 * 数据来源：
 *   - department 表统计部门数
 *   - employee 表统计员工数
 *   - business_trip 表统计出差任务总数
 *   - trip_application 表统计待审批申请数
 * 页面组成：统计行（4项指标）+ 快速操作（4个入口卡片）+ 系统数据概览
 */
void handle_employee_index(const httplib::Request& req, httplib::Response& res) {
    // 执行4条聚合SQL查询获取概览数据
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
<div class="quick-grid">
<a href="/employee/profile" class="quick-item">
<div class="quick-icon" style="background: linear-gradient(135deg, #dbeafe, #bfdbfe);"><i data-lucide="user-circle" style="width: 22px; height: 22px; color: #3b82f6;"></i></div>
<span>个人信息</span>
</a>
<a href="/employee/notifications" class="quick-item">
<div class="quick-icon" style="background: linear-gradient(135deg, #dcfce7, #bbf7d0);"><i data-lucide="bell" style="width: 22px; height: 22px; color: #22c55e;"></i></div>
<span>出差通知</span>
</a>
<a href="/employee/apply" class="quick-item">
<div class="quick-icon" style="background: linear-gradient(135deg, #fef3c7, #fde68a);"><i data-lucide="send" style="width: 22px; height: 22px; color: #f59e0b;"></i></div>
<span>出差申请</span>
</a>
<a href="/employee/task_confirm" class="quick-item">
<div class="quick-icon" style="background: linear-gradient(135deg, #ede9fe, #c4b5fd);"><i data-lucide="check-square" style="width: 22px; height: 22px; color: #7b61ff;"></i></div>
<span>任务确认</span>
</a>
</div>
</div>
<div class="card fade-up d3">
<div class="card-header"><h3><i data-lucide="bar-chart-2"></i>系统数据概览</h3></div>
<div class="overview-grid">
<a href="/employee/task_confirm" class="overview-item">
<div class="overview-num" style="color: #3b82f6;">)" + trips + R"(</div>
<div class="overview-label">出差任务总数</div>
</a>
<a href="/employee/notifications" class="overview-item">
<div class="overview-num" style="color: #22c55e;">)" + emps + R"(</div>
<div class="overview-label">在职员工</div>
</a>
<a href="/employee/apply" class="overview-item">
<div class="overview-num" style="color: #f59e0b;">)" + pend + R"(</div>
<div class="overview-label">待审批申请</div>
</a>
</div>
</div>
)";
    html += get_footer();
    res.set_content(html, "text/html");
}

// ============================================================
// ② 个人信息页（/employee/profile）
// ============================================================

/*
 * 功能：查询并展示员工个人完整档案
 * 工作流程：
 *   1. 无 emp_id 参数 → 渲染工号输入表单
 *   2. 有 emp_id 参数 → 查询 employee 表 → 显示个人信息 + 出差统计 + 编辑表单
 * 涉及的SQL：
 *   - SELECT * FROM employee WHERE emp_id = ?
 *   - 聚合查询出差统计（总次数/进行中/已完成）
 *   - JOIN department 获取部门名称
 *   - 查询最近5条出差记录
 */
void handle_employee_profile(const httplib::Request& req, httplib::Response& res) {
    std::string empId = req.params.find("emp_id") != req.params.end() ? req.params.at("emp_id") : "";
    
    // ---------- 无工号：显示查询输入表单 ----------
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
<div class="split-row fade-up d3">
<div class="form-section" style="margin: 0;">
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

// ============================================================
// ③ 修改联系方式（POST /employee/update_profile）
// ============================================================

/*
 * 功能：接收表单POST请求，更新 employee 表的电话/邮箱/住址字段
 * 输入：emp_id（隐藏字段）, emp_phone, emp_email, emp_address
 * 输出：成功/失败提示条（alert-success / alert-error）
 * 注意：仅允许修改联系方式类字段，不允许修改工号/姓名等核心身份信息
 */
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

// ============================================================
// ④ 出差通知页（/employee/notifications）
// ============================================================

/*
 * 功能：根据工号查询该员工的所有出差通知
 * 核心SQL：trip_notification JOIN business_trip 通过 trip_id 关联
 * 页面元素：
 *   - 统计行：总通知数 / 未读数(橙色) / 已读数(绿色)
 *   - 数据表格：地点 | 时间 | 内容 | 发送时间 | 已读/未读状态
 * 通知来源：由数据库触发器 trg_trip_create_notification 自动生成
 */
void handle_employee_notifications(const httplib::Request& req, httplib::Response& res) {
    std::string empId = req.params.find("emp_id") != req.params.end() ? req.params.at("emp_id") : "";
    
    // 无工号 → 显示查询输入表单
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

// ============================================================
// ⑤ 出差申请页（/employee/apply）
// ============================================================

/*
 * 功能：渲染出差申请表单 + 显示申请概况统计数据
 * 页面分区：
 *   - 左列：申请表（工号/地点/起止时间/理由）+ 提交/重置按钮
 *   - 右列上：申请概况（总申请数、待审批数）
 *   - 右列下：状态说明活动列表（待审批→橙色 / 已批准→绿色 / 已驳回→红色）
 */
void handle_employee_apply(const httplib::Request& req, httplib::Response& res) {
    // 查询申请统计概览数据
    auto pend = db.queryResult("SELECT COUNT(*) as c FROM trip_application WHERE app_status = '待审批'");
    auto totalA = db.queryResult("SELECT COUNT(*) as c FROM trip_application");
    std::string pc = pend.empty()?"0":pend[0]["c"];
    std::string tc = totalA.empty()?"0":totalA[0]["c"];
    
    std::string html = get_employee_header();
    html += R"(
<div class="page-header fade-up"><h1>出差申请</h1><p>提交出差申请，等待管理员审批</p></div>
<div class="split-row fade-up d1">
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
<div class="split-right">
<div class="card">
<div class="card-header"><h3><i data-lucide="bar-chart-2"></i>申请概况</h3></div>
<div style="display: grid; grid-template-columns: 1fr 1fr; gap: 12px;">
<div style="padding: 14px; background: linear-gradient(135deg, #eff6ff, #dbeafe); border-radius: 8px; text-align: center;"><div style="font-size: 22px; font-weight: 800; color: #3b82f6;">)" + tc + R"(</div><div style="font-size: 12px; color: #64748b; margin-top: 2px;">总申请数</div></div>
<div style="padding: 14px; background: linear-gradient(135deg, #fffbeb, #fef3c7); border-radius: 8px; text-align: center;"><div style="font-size: 22px; font-weight: 800; color: #f59e0b;">)" + pc + R"(</div><div style="font-size: 12px; color: #64748b; margin-top: 2px;">待审批</div></div>
</div>
</div>
<div class="card">
<div class="card-header"><h3><i data-lucide="info"></i>申请状态说明</h3></div>
<div class="activity-list">
<div class="activity-item" style="border-left-color: #f59e0b;"><div class="content"><div class="title">待审批</div><div class="time">申请已提交，等待管理员审核</div></div><span class="tag tag-warning">等待中</span></div>
<div class="activity-item" style="border-left-color: #22c55e;"><div class="content"><div class="title">已批准</div><div class="time">审批通过，自动生成出差任务</div></div><span class="tag tag-success">通过</span></div>
<div class="activity-item" style="border-left-color: #ef4444;"><div class="content"><div class="title">已驳回</div><div class="time">审批未通过，可修改后重新提交</div></div><span class="tag tag-danger">驳回</span></div>
</div>
</div>
</div>
</div>
)";
    html += get_footer();
    res.set_content(html, "text/html");
}

// ============================================================
// ⑥ 提交出差申请（POST /employee/submit_apply）
// ============================================================

/*
 * 功能：处理出差申请表单提交
 * 申请编号生成规则：APP_YYYYMMDDHHMM_工号
 *   - 例：2026年7月10日14:00提交，工号E001 → APP_202607101400_E001
 * SQL：INSERT INTO trip_application（状态默认"待审批"）
 * 后续流程：管理员审批通过 → 触发器自动创建 business_trip → 自动发送通知
 */
void handle_employee_submit_apply(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);
    // 从开始时间中提取年月日时分拼接为申请编号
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

// ============================================================
// ⑦ 出差任务确认页（/employee/task_confirm）
// ============================================================

/*
 * 功能：查询并管理个人出差任务
 * 状态机（三态流转）：
 *   待确认 ──[确认]──▶ 进行中 ──[完成]──▶ 已完成
 *   (橙色标签)      (蓝色标签)        (绿色标签)
 *
 * 操作按钮动态渲染逻辑：
 *   - 待确认 → 显示绿色"确认"按钮（确认后变为"进行中"）
 *   - 进行中 → 显示蓝色"完成"按钮（完成后变为"已完成"）
 *   - 已完成 → 不显示任何按钮（已结束，不可逆）
 */
void handle_employee_task_confirm(const httplib::Request& req, httplib::Response& res) {
    std::string empId = req.params.find("emp_id") != req.params.end() ? req.params.at("emp_id") : "";
    
    // 无工号 → 显示查询表单 + 平台级总览统计
    if (empId.empty()) {
        auto all = db.queryResult("SELECT COUNT(*) as c FROM business_trip");
        auto pend = db.queryResult("SELECT COUNT(*) as c FROM business_trip WHERE trip_status = '待确认'");
        std::string ac = all.empty()?"0":all[0]["c"];
        std::string pc = pend.empty()?"0":pend[0]["c"];
        
        std::string html = get_employee_header();
        html += R"(
<div class="page-header fade-up"><h1>出差任务确认</h1><p>查看和管理自己的出差任务</p></div>
<div class="split-row fade-up d1">
<div class="card" style="margin: 0;">
<div class="card-header"><h3><i data-lucide="search"></i>查询任务</h3></div>
<div class="form-group"><label>工号</label><input type="text" name="emp_id" form="tf" required placeholder="例如 E001"></div>
<form id="tf" method="get" action="/employee/task_confirm" style="margin-top: 8px;">
<button type="submit" class="btn btn-primary"><i data-lucide="search"></i> 查询</button>
</form>
</div>
<div class="card" style="margin: 0;">
<div class="card-header"><h3><i data-lucide="bar-chart-2"></i>平台任务概览</h3></div>
<div style="display: grid; grid-template-columns: 1fr 1fr; gap: 12px;">
<div style="padding: 16px; background: linear-gradient(135deg, #eff6ff, #dbeafe); border-radius: 8px; text-align: center;"><div style="font-size: 22px; font-weight: 800; color: #3b82f6;">)" + ac + R"(</div><div style="font-size: 12px; color: #64748b; margin-top: 2px;">总任务</div></div>
<div style="padding: 16px; background: linear-gradient(135deg, #fffbeb, #fef3c7); border-radius: 8px; text-align: center;"><div style="font-size: 22px; font-weight: 800; color: #f59e0b;">)" + pc + R"(</div><div style="font-size: 12px; color: #64748b; margin-top: 2px;">待确认</div></div>
</div>
<div class="activity-list" style="margin-top: 14px;">
<div class="activity-item" style="border-left-color: #f59e0b;"><div class="content"><div class="title">待确认</div></div><span class="tag tag-warning">需确认</span></div>
<div class="activity-item" style="border-left-color: #3b82f6;"><div class="content"><div class="title">进行中</div></div><span class="tag tag-info">执行中</span></div>
<div class="activity-item" style="border-left-color: #22c55e;"><div class="content"><div class="title">已完成</div></div><span class="tag tag-success">已结束</span></div>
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

// ============================================================
// ⑧ 确认任务（POST /employee/confirm_task）
// ============================================================

/*
 * 功能：员工确认接受出差任务
 * SQL：将 trip_status 从"待确认"更新为"进行中"
 * 员工确认后意味着已知悉任务详情并开始执行
 */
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

// ============================================================
// ⑨ 完成任务（POST /employee/complete_task）
// ============================================================

/*
 * 功能：员工标记出差任务为已完成
 * SQL：将 trip_status 从"进行中"更新为"已完成"
 * 注意：已完成状态不可撤销，状态流转是单向的（待确认→进行中→已完成）
 */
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
