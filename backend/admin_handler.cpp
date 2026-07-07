#include "admin_handler.h"
#include <sstream>

std::string get_admin_header() {
    return R"(<!DOCTYPE html><html lang="zh-CN"><head>
<meta charset="UTF-8"><meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>管理员端 - 员工出差管理系统</title>
<link rel="stylesheet" href="/css/style.css">
<script src="https://unpkg.com/lucide@latest"></script>
</head><body>
<div class="app-layout">
<aside class="sidebar">
<div class="sidebar-logo">TRIP MANAGER</div>
<nav class="sidebar-nav">
<div class="sidebar-section">管理导航</div>
<a href="/admin" class="sidebar-link active"><i data-lucide="layout-dashboard"></i><span>控制台</span></a>
<a href="/admin/employee" class="sidebar-link"><i data-lucide="users"></i><span>员工管理</span></a>
<a href="/admin/department" class="sidebar-link"><i data-lucide="building"></i><span>部门管理</span></a>
<a href="/admin/application" class="sidebar-link"><i data-lucide="file-check"></i><span>申请审批</span></a>
<a href="/admin/trip" class="sidebar-link"><i data-lucide="plane"></i><span>任务管理</span></a>
<a href="/admin/import" class="sidebar-link"><i data-lucide="upload"></i><span>批量导入</span></a>
<a href="/admin/query" class="sidebar-link"><i data-lucide="search"></i><span>高级查询</span></a>
<a href="/admin/statistics" class="sidebar-link"><i data-lucide="bar-chart-2"></i><span>统计分析</span></a>
<div class="sidebar-section" style="margin-top: 16px;">导航</div>
<a href="/" class="sidebar-link"><i data-lucide="home"></i><span>返回首页</span></a>
<a href="/employee" class="sidebar-link"><i data-lucide="user"></i><span>员工端</span></a>
</nav>
</aside>
<div class="main-content">
<header class="topbar">
<div class="topbar-title">管理控制台</div>
<div class="topbar-actions">
<a href="/"><i data-lucide="home"></i> 首页</a>
<a href="/employee"><i data-lucide="user"></i> 员工端</a>
<a href="/admin"><i data-lucide="shield"></i> 管理端</a>
</div>
</header>
<div class="page-content">)";
}

void handle_admin_index(const httplib::Request& req, httplib::Response& res) {
    auto deptC = db.queryResult("SELECT COUNT(*) as c FROM department");
    auto empC = db.queryResult("SELECT COUNT(*) as c FROM employee");
    auto pendC = db.queryResult("SELECT COUNT(*) as c FROM trip_application WHERE app_status = '待审批'");
    auto tripC = db.queryResult("SELECT COUNT(*) as c FROM business_trip");
    std::string depts = deptC.empty() ? "0" : deptC[0]["c"];
    std::string emps = empC.empty() ? "0" : empC[0]["c"];
    std::string pend = pendC.empty() ? "0" : pendC[0]["c"];
    std::string trips = tripC.empty() ? "0" : tripC[0]["c"];
    
    std::string html = get_admin_header();
    html += R"(
<div class="page-header fade-up">
<h1>管理控制台</h1>
<p>员工管理 · 部门管理 · 申请审批 · 任务管理 · 数据导入 · 统计分析</p>
</div>
<div class="stats-row fade-up d1">
<div class="stat-item"><div class="stat-icon blue"><i data-lucide="grid"></i></div><div class="stat-content"><div class="num">7</div><div class="lbl">管理模块</div></div></div>
<div class="stat-item"><div class="stat-icon green"><i data-lucide="building"></i></div><div class="stat-content"><div class="num">)" + depts + R"(</div><div class="lbl">部门数量</div></div></div>
<div class="stat-item"><div class="stat-icon orange"><i data-lucide="users"></i></div><div class="stat-content"><div class="num">)" + emps + R"(</div><div class="lbl">员工数量</div></div></div>
<div class="stat-item"><div class="stat-icon red"><i data-lucide="clock"></i></div><div class="stat-content"><div class="num">)" + pend + R"(</div><div class="lbl">待审批</div></div></div>
</div>
<div class="card fade-up d2">
<div class="card-header"><h3><i data-lucide="grid"></i>功能模块</h3></div>
<div style="display: grid; grid-template-columns: repeat(4, 1fr); gap: 12px;">)";
    
    struct module { std::string icon, label, link, color; };
    std::vector<module> mods = {
        {"users","员工管理","/admin/employee","#1677ff"},
        {"building","部门管理","/admin/department","#52c41a"},
        {"file-check","申请审批","/admin/application","#fa8c16"},
        {"plane","任务管理","/admin/trip","#597ef7"},
        {"upload","批量导入","/admin/import","#7b61ff"},
        {"search","高级查询","/admin/query","#1677ff"},
        {"bar-chart-2","统计分析","/admin/statistics","#52c41a"},
        {"settings","系统设置","#","#9ca3af"},
    };
    for (auto& m : mods) {
        html += R"(<a href=")" + m.link + R"(" style="display: flex; flex-direction: column; align-items: center; gap: 8px; padding: 18px; border: 1px solid #e5e7eb; border-radius: 8px; text-decoration: none; color: #1f2937; transition: all 0.2s;" onmouseover="this.style.borderColor='#1677ff'; this.style.boxShadow='0 2px 8px rgba(22,119,255,0.1)'" onmouseout="this.style.borderColor='#e5e7eb'; this.style.boxShadow='none'">
<div style="width: 40px; height: 40px; border-radius: 8px; background: )" + m.color + R"(20; display: flex; align-items: center; justify-content: center;"><i data-lucide=")" + m.icon + R"(" style="width: 20px; height: 20px; color: )" + m.color + R"(;"></i></div>
<span style="font-size: 12px; font-weight: 500;">)" + m.label + R"(</span>
</a>)";
    }
    
    html += R"(</div></div>)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_employee(const httplib::Request& req, httplib::Response& res) {
    auto result = db.queryResult("SELECT e.*, d.dept_name FROM employee e LEFT JOIN department d ON e.dept_id = d.dept_id");
    
    std::string html = get_admin_header();
    html += R"(
<div class="page-header fade-up"><h1>员工管理</h1></div>
<div class="toolbar fade-up d1">
<div class="toolbar-left">
<a href="/admin/add_employee" class="btn btn-primary"><i data-lucide="plus"></i> 添加员工</a>
<a href="/admin/import" class="btn btn-default"><i data-lucide="upload"></i> 批量导入</a>
</div>
<div class="toolbar-right"><span style="font-size: 13px; color: #6b7280;">共 )" + std::to_string(result.size()) + R"( 条记录</span></div>
</div>
<div class="table-wrap fade-up d2"><table><tr><th>工号</th><th>姓名</th><th>性别</th><th>部门</th><th>职位</th><th>联系电话</th><th>操作</th></tr>)";
    
    for (auto& row : result) {
        std::string dn = row["dept_name"].empty() ? row["dept_id"] : row["dept_name"];
        html += R"(<tr><td class="mono-cell">)" + row["emp_id"] + R"(</td><td><strong>)" + row["emp_name"] + R"(</strong></td><td>)" + row["emp_gender"] + R"(</td><td>)" + dn + R"(</td><td>)" + row["emp_position"] + R"(</td><td>)" + row["emp_phone"] + R"(</td><td class="actions"><a href="/admin/edit_employee?emp_id=)" + row["emp_id"] + R"(" class="btn-link">编辑</a><a href="/admin/delete_employee?emp_id=)" + row["emp_id"] + R"(" class="btn-link danger">删除</a></td></tr>)";
    }
    
    html += R"(</table></div>)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_add_employee(const httplib::Request& req, httplib::Response& res) {
    auto deptList = db.queryResult("SELECT dept_id, dept_name FROM department");
    
    std::string html = get_admin_header();
    html += R"(<div class="page-header fade-up"><h1>添加员工</h1></div>
<div style="display: grid; grid-template-columns: 1fr 1fr; gap: 16px; margin-bottom: 16px;" class="fade-up d1">
<div class="form-section" style="margin: 0;">
<h3>员工信息</h3>
<form method="post" action="/admin/save_employee">
<div class="form-row">
<div class="form-group"><label>工号<span class="required">*</span></label><input type="text" name="emp_id" required placeholder="E006"></div>
<div class="form-group"><label>姓名<span class="required">*</span></label><input type="text" name="emp_name" required></div>
</div>
<div class="form-row">
<div class="form-group"><label>性别<span class="required">*</span></label><input type="text" name="emp_gender" required placeholder="男/女"></div>
<div class="form-group"><label>部门编号</label><select name="dept_id"><option value="">请选择</option>)";
    for (auto& d : deptList) html += R"(<option value=")" + d["dept_id"] + R"(">)" + d["dept_id"] + " - " + d["dept_name"] + R"(</option>)";
    html += R"(</select></div></div>
<div class="form-row">
<div class="form-group"><label>职位<span class="required">*</span></label><input type="text" name="emp_position" required></div>
<div class="form-group"><label>身份证号</label><input type="text" name="emp_id_card"></div>
</div>
<div class="form-row">
<div class="form-group"><label>薪资账号<span class="required">*</span></label><input type="text" name="emp_salary_account" required></div>
<div class="form-group"><label>公务卡号</label><input type="text" name="emp_business_card"></div>
</div>
<div class="form-row">
<div class="form-group"><label>联系电话</label><input type="text" name="emp_phone"></div>
<div class="form-group"><label>邮箱</label><input type="text" name="emp_email"></div>
</div>
<div class="form-group"><label>家庭住址</label><input type="text" name="emp_address"></div>
<div class="form-actions">
<button type="submit" class="btn btn-primary"><i data-lucide="save"></i> 添加</button>
<a href="/admin/employee" class="btn btn-default">取消</a>
</div>
</form>
</div>
<div class="card" style="margin: 0;">
<div class="card-header"><h3><i data-lucide="info"></i>已有部门</h3></div>
<div style="display: flex; flex-direction: column; gap: 4px;">)";
    for (auto& d : deptList) html += R"(<div style="padding: 6px 10px; font-size: 13px; background: #f9fafb; border-radius: 4px;"><span class="mono-cell" style="color: #1677ff;">)" + d["dept_id"] + R"(</span> )" + d["dept_name"] + R"(</div>)";
    html += R"(</div></div></div>)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_save_employee(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);
    std::string sql = "INSERT INTO employee (emp_id, emp_name, emp_gender, dept_id, emp_position, emp_id_card, emp_salary_account, emp_business_card, emp_phone, emp_address, emp_email) VALUES ('" + p["emp_id"] + "', '" + p["emp_name"] + "', '" + p["emp_gender"] + "', '" + p["dept_id"] + "', '" + p["emp_position"] + "', '" + p["emp_id_card"] + "', '" + p["emp_salary_account"] + "', '" + p["emp_business_card"] + "', '" + p["emp_phone"] + "', '" + p["emp_address"] + "', '" + p["emp_email"] + "')";
    if (db.execute(sql)) {
        std::string html = get_admin_header();
        html += R"(<div class="alert alert-success fade-up"><i data-lucide="check-circle"></i> 员工添加成功</div><a href="/admin/employee" class="btn btn-primary">返回列表</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    } else {
        std::string html = get_admin_header();
        html += R"(<div class="alert alert-error fade-up"><i data-lucide="alert-circle"></i> 添加失败</div><a href="/admin/add_employee" class="btn btn-default">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    }
}

void handle_admin_edit_employee(const httplib::Request& req, httplib::Response& res) {
    std::string empId = req.params.find("emp_id") != req.params.end() ? req.params.at("emp_id") : "";
    auto r = db.queryResult("SELECT e.*, d.dept_name FROM employee e LEFT JOIN department d ON e.dept_id = d.dept_id WHERE e.emp_id = '" + empId + "'");
    if (r.empty()) {
        std::string html = get_admin_header();
        html += R"(<div class="alert alert-error fade-up"><i data-lucide="alert-circle"></i> 员工不存在</div><a href="/admin/employee" class="btn btn-default">返回</a>)";
        html += get_footer(); res.set_content(html, "text/html"); return;
    }
    auto& emp = r[0];
    auto deptList = db.queryResult("SELECT dept_id, dept_name FROM department");
    auto tripC = db.queryResult("SELECT COUNT(*) as c FROM business_trip WHERE emp_id = '" + empId + "'");
    std::string trips = tripC.empty() ? "0" : tripC[0]["c"];
    
    std::string html = get_admin_header();
    html += R"(<div class="page-header fade-up"><h1>编辑员工</h1></div>
<div class="profile-card fade-up d1" style="display: flex; align-items: center; gap: 16px; margin-bottom: 16px;">
<div class="profile-avatar">)" + emp["emp_name"].substr(0, 1) + R"(</div>
<div><h2 style="font-size: 16px;">)" + emp["emp_name"] + R"(</h2><div style="font-size: 13px; color: #6b7280;">)" + emp["emp_position"] + R"( · )" + (emp["dept_name"].empty()?emp["dept_id"]:emp["dept_name"]) + R"( · 出差 )" + trips + R"( 次</div></div>
</div>
<div style="display: grid; grid-template-columns: 1fr 1fr; gap: 16px;" class="fade-up d2">
<div class="form-section" style="margin: 0;">
<h3>编辑信息</h3>
<form method="post" action="/admin/update_employee">
<input type="hidden" name="emp_id" value=")" + emp["emp_id"] + R"(">
<div class="form-row">
<div class="form-group"><label>姓名<span class="required">*</span></label><input type="text" name="emp_name" value=")" + emp["emp_name"] + R"(" required></div>
<div class="form-group"><label>性别<span class="required">*</span></label><input type="text" name="emp_gender" value=")" + emp["emp_gender"] + R"(" required></div>
</div>
<div class="form-row">
<div class="form-group"><label>部门</label><select name="dept_id"><option value="">请选择</option>)";
    for (auto& d : deptList) {
        std::string sel = (d["dept_id"] == emp["dept_id"]) ? " selected" : "";
        html += R"(<option value=")" + d["dept_id"] + R"(")" + sel + R"(>)" + d["dept_id"] + " - " + d["dept_name"] + R"(</option>)";
    }
    html += R"(</select></div>
<div class="form-group"><label>职位<span class="required">*</span></label><input type="text" name="emp_position" value=")" + emp["emp_position"] + R"(" required></div>
</div>
<div class="form-row">
<div class="form-group"><label>身份证号</label><input type="text" name="emp_id_card" value=")" + emp["emp_id_card"] + R"("></div>
<div class="form-group"><label>薪资账号<span class="required">*</span></label><input type="text" name="emp_salary_account" value=")" + emp["emp_salary_account"] + R"(" required></div>
</div>
<div class="form-row">
<div class="form-group"><label>公务卡号</label><input type="text" name="emp_business_card" value=")" + emp["emp_business_card"] + R"("></div>
<div class="form-group"><label>联系电话</label><input type="text" name="emp_phone" value=")" + emp["emp_phone"] + R"("></div>
</div>
<div class="form-row">
<div class="form-group"><label>邮箱</label><input type="text" name="emp_email" value=")" + emp["emp_email"] + R"("></div>
<div class="form-group"><label>家庭住址</label><input type="text" name="emp_address" value=")" + emp["emp_address"] + R"("></div>
</div>
<div class="form-actions">
<button type="submit" class="btn btn-primary"><i data-lucide="save"></i> 保存</button>
<a href="/admin/employee" class="btn btn-default">取消</a>
</div>
</form>
</div>
<div class="card" style="margin: 0;">
<div class="card-header"><h3><i data-lucide="info"></i>基本信息</h3></div>
<div style="display: grid; grid-template-columns: 1fr 1fr; gap: 8px; font-size: 13px;">
<div style="color: #9ca3af;">工号</div><div class="mono-cell" style="color: #1677ff;">)" + emp["emp_id"] + R"(</div>
<div style="color: #9ca3af;">姓名</div><div>)" + emp["emp_name"] + R"(</div>
<div style="color: #9ca3af;">部门</div><div>)" + (emp["dept_name"].empty()?emp["dept_id"]:emp["dept_name"]) + R"(</div>
<div style="color: #9ca3af;">出差次数</div><div>)" + trips + R"( 次</div>
</div>
</div>
</div>)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_update_employee(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);
    std::string sql = "UPDATE employee SET emp_name = '" + p["emp_name"] + "', emp_gender = '" + p["emp_gender"] + "', dept_id = '" + p["dept_id"] + "', emp_position = '" + p["emp_position"] + "', emp_id_card = '" + p["emp_id_card"] + "', emp_salary_account = '" + p["emp_salary_account"] + "', emp_business_card = '" + p["emp_business_card"] + "', emp_phone = '" + p["emp_phone"] + "', emp_address = '" + p["emp_address"] + "', emp_email = '" + p["emp_email"] + "' WHERE emp_id = '" + p["emp_id"] + "'";
    if (db.execute(sql)) {
        std::string html = get_admin_header();
        html += R"(<div class="alert alert-success fade-up"><i data-lucide="check-circle"></i> 员工信息已更新</div><a href="/admin/employee" class="btn btn-primary">返回列表</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    } else {
        std::string html = get_admin_header();
        html += R"(<div class="alert alert-error fade-up"><i data-lucide="alert-circle"></i> 更新失败</div><a href="/admin/employee" class="btn btn-default">返回</a>)";
        html += get_footer();
        res.set_content(html, "text/html");
    }
}

void handle_admin_delete_employee(const httplib::Request& req, httplib::Response& res) {
    std::string empId = req.params.find("emp_id") != req.params.end() ? req.params.at("emp_id") : "";
    if (db.execute("DELETE FROM employee WHERE emp_id = '" + empId + "'")) {
        std::string html = get_admin_header();
        html += R"(<div class="alert alert-success fade-up"><i data-lucide="check-circle"></i> 员工已删除</div><a href="/admin/employee" class="btn btn-primary">返回列表</a>)";
        html += get_footer(); res.set_content(html, "text/html");
    } else {
        std::string html = get_admin_header();
        html += R"(<div class="alert alert-error fade-up"><i data-lucide="alert-circle"></i> 删除失败</div><a href="/admin/employee" class="btn btn-default">返回</a>)";
        html += get_footer(); res.set_content(html, "text/html");
    }
}

void handle_admin_department(const httplib::Request& req, httplib::Response& res) {
    auto result = db.queryResult("SELECT d.*, e.emp_name FROM department d LEFT JOIN employee e ON d.dept_manager = e.emp_id");
    std::string html = get_admin_header();
    html += R"(<div class="page-header fade-up"><h1>部门管理</h1></div>
<div class="toolbar fade-up d1"><a href="/admin/add_department" class="btn btn-primary"><i data-lucide="plus"></i> 添加部门</a></div>
<div class="table-wrap fade-up d2"><table><tr><th>编号</th><th>名称</th><th>负责人</th><th>操作</th></tr>)";
    for (auto& row : result) {
        std::string mgr = row["emp_name"].empty() ? (row["dept_manager"].empty() ? "-" : row["dept_manager"]) : row["dept_manager"] + " " + row["emp_name"];
        html += R"(<tr><td class="mono-cell">)" + row["dept_id"] + R"(</td><td><strong>)" + row["dept_name"] + R"(</strong></td><td>)" + mgr + R"(</td><td class="actions"><a href="/admin/edit_department?dept_id=)" + row["dept_id"] + R"(" class="btn-link">编辑</a><a href="/admin/delete_department?dept_id=)" + row["dept_id"] + R"(" class="btn-link danger">删除</a></td></tr>)";
    }
    html += R"(</table></div>)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_add_department(const httplib::Request& req, httplib::Response& res) {
    auto empList = db.queryResult("SELECT emp_id, emp_name FROM employee");
    std::string html = get_admin_header();
    html += R"(<div class="page-header fade-up"><h1>添加部门</h1></div>
<div class="form-section fade-up d1" style="max-width: 600px;">
<h3>部门信息</h3>
<form method="post" action="/admin/save_department">
<div class="form-row">
<div class="form-group"><label>部门编号<span class="required">*</span></label><input type="text" name="dept_id" required placeholder="D004"></div>
<div class="form-group"><label>部门名称<span class="required">*</span></label><input type="text" name="dept_name" required></div>
</div>
<div class="form-group"><label>部门负责人</label><select name="dept_manager"><option value="">暂不指定</option>)";
    for (auto& e : empList) html += R"(<option value=")" + e["emp_id"] + R"(">)" + e["emp_id"] + " - " + e["emp_name"] + R"(</option>)";
    html += R"(</select></div>
<div class="form-actions"><button type="submit" class="btn btn-primary"><i data-lucide="save"></i> 添加</button><a href="/admin/department" class="btn btn-default">取消</a></div></form></div>)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_save_department(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);
    if (db.execute("INSERT INTO department (dept_id, dept_name, dept_manager) VALUES ('" + p["dept_id"] + "', '" + p["dept_name"] + "', '" + p["dept_manager"] + "')")) {
        std::string html = get_admin_header();
        html += R"(<div class="alert alert-success fade-up"><i data-lucide="check-circle"></i> 部门添加成功</div><a href="/admin/department" class="btn btn-primary">返回列表</a>)";
        html += get_footer(); res.set_content(html, "text/html");
    } else {
        std::string html = get_admin_header();
        html += R"(<div class="alert alert-error fade-up"><i data-lucide="alert-circle"></i> 添加失败</div><a href="/admin/add_department" class="btn btn-default">返回</a>)";
        html += get_footer(); res.set_content(html, "text/html");
    }
}

void handle_admin_edit_department(const httplib::Request& req, httplib::Response& res) {
    std::string deptId = req.params.find("dept_id") != req.params.end() ? req.params.at("dept_id") : "";
    auto r = db.queryResult("SELECT * FROM department WHERE dept_id = '" + deptId + "'");
    if (r.empty()) { std::string html = get_admin_header(); html += R"(<div class="alert alert-error fade-up">部门不存在</div>)"; html += get_footer(); res.set_content(html, "text/html"); return; }
    auto& dept = r[0];
    auto empList = db.queryResult("SELECT emp_id, emp_name FROM employee");
    std::string html = get_admin_header();
    html += R"(<div class="page-header fade-up"><h1>编辑部门</h1></div>
<div class="form-section fade-up d1" style="max-width: 600px;"><h3>编辑 )" + deptId + R"(</h3>
<form method="post" action="/admin/update_department"><input type="hidden" name="dept_id" value=")" + dept["dept_id"] + R"(">
<div class="form-row">
<div class="form-group"><label>部门名称<span class="required">*</span></label><input type="text" name="dept_name" value=")" + dept["dept_name"] + R"(" required></div>
<div class="form-group"><label>负责人</label><select name="dept_manager"><option value="">暂不指定</option>)";
    for (auto& e : empList) {
        std::string sel = (e["emp_id"] == dept["dept_manager"]) ? " selected" : "";
        html += R"(<option value=")" + e["emp_id"] + R"(")" + sel + R"(>)" + e["emp_id"] + " - " + e["emp_name"] + R"(</option>)";
    }
    html += R"(</select></div></div>
<div class="form-actions"><button type="submit" class="btn btn-primary"><i data-lucide="save"></i> 保存</button><a href="/admin/department" class="btn btn-default">取消</a></div></form></div>)";
    html += get_footer(); res.set_content(html, "text/html");
}

void handle_admin_update_department(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);
    if (db.execute("UPDATE department SET dept_name = '" + p["dept_name"] + "', dept_manager = '" + p["dept_manager"] + "' WHERE dept_id = '" + p["dept_id"] + "'")) {
        std::string html = get_admin_header();
        html += R"(<div class="alert alert-success fade-up"><i data-lucide="check-circle"></i> 部门已更新</div><a href="/admin/department" class="btn btn-primary">返回</a>)";
        html += get_footer(); res.set_content(html, "text/html");
    } else {
        std::string html = get_admin_header();
        html += R"(<div class="alert alert-error fade-up"><i data-lucide="alert-circle"></i> 更新失败</div><a href="/admin/department" class="btn btn-default">返回</a>)";
        html += get_footer(); res.set_content(html, "text/html");
    }
}

void handle_admin_delete_department(const httplib::Request& req, httplib::Response& res) {
    std::string deptId = req.params.find("dept_id") != req.params.end() ? req.params.at("dept_id") : "";
    if (db.execute("DELETE FROM department WHERE dept_id = '" + deptId + "'")) {
        std::string html = get_admin_header();
        html += R"(<div class="alert alert-success fade-up"><i data-lucide="check-circle"></i> 部门已删除</div><a href="/admin/department" class="btn btn-primary">返回</a>)";
        html += get_footer(); res.set_content(html, "text/html");
    } else {
        std::string html = get_admin_header();
        html += R"(<div class="alert alert-error fade-up"><i data-lucide="alert-circle"></i> 删除失败</div><a href="/admin/department" class="btn btn-default">返回</a>)";
        html += get_footer(); res.set_content(html, "text/html");
    }
}

void handle_admin_application(const httplib::Request& req, httplib::Response& res) {
    auto result = db.queryResult("SELECT ta.*, e.emp_name, e.dept_id FROM trip_application ta JOIN employee e ON ta.emp_id = e.emp_id ORDER BY ta.app_submit_time DESC");
    int pc = 0; for (auto& r : result) if (r["app_status"] == "待审批") pc++;
    
    std::string html = get_admin_header();
    html += R"(<div class="page-header fade-up"><h1>申请审批</h1></div>
<div class="stats-row fade-up d1">
<div class="stat-item"><div class="stat-icon blue"><i data-lucide="file-text"></i></div><div class="stat-content"><div class="num">)" + std::to_string(result.size()) + R"(</div><div class="lbl">总申请</div></div></div>
<div class="stat-item"><div class="stat-icon orange"><i data-lucide="clock"></i></div><div class="stat-content"><div class="num">)" + std::to_string(pc) + R"(</div><div class="lbl">待审批</div></div></div>
</div>
<div class="table-wrap fade-up d2"><table><tr><th>申请人</th><th>部门</th><th>地点</th><th>时间</th><th>理由</th><th>提交时间</th><th>状态</th><th>操作</th></tr>)";
    for (auto& row : result) {
        std::string badge;
        if (row["app_status"] == "待审批") badge = R"(<span class="tag tag-warning">待审批</span>)";
        else if (row["app_status"] == "已批准") badge = R"(<span class="tag tag-success">已批准</span>)";
        else badge = R"(<span class="tag tag-danger">已驳回</span>)";
        std::string actions = "";
        if (row["app_status"] == "待审批") {
            actions = R"(<form method="post" action="/admin/approve_application" style="display:inline"><input type="hidden" name="app_id" value=")" + row["app_id"] + R"("><input type="hidden" name="action" value="approve"><button class="btn btn-success btn-sm"><i data-lucide="check"></i></button></form> <form method="post" action="/admin/approve_application" style="display:inline"><input type="hidden" name="app_id" value=")" + row["app_id"] + R"("><input type="hidden" name="action" value="reject"><button class="btn btn-danger btn-sm"><i data-lucide="x"></i></button></form>)";
        }
        html += R"(<tr><td><strong>)" + row["emp_name"] + R"(</strong></td><td>)" + row["dept_id"] + R"(</td><td>)" + row["app_location"] + R"(</td><td class="mono-cell">)" + row["app_start_time"] + R"(</td><td class="text-cell">)" + row["app_reason"] + R"(</td><td class="mono-cell">)" + row["app_submit_time"] + R"(</td><td>)" + badge + R"(</td><td class="actions">)" + actions + R"(</td></tr>)";
    }
    html += R"(</table></div>)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_approve_application(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);
    std::string status = (p["action"] == "approve") ? "已批准" : "已驳回";
    if (db.execute("UPDATE trip_application SET app_status = '" + status + "' WHERE app_id = '" + p["app_id"] + "'")) {
        std::string html = get_admin_header();
        html += R"(<div class="alert alert-success fade-up"><i data-lucide="check-circle"></i> 审批完成</div><a href="/admin/application" class="btn btn-primary">返回</a>)";
        html += get_footer(); res.set_content(html, "text/html");
    } else {
        std::string html = get_admin_header();
        html += R"(<div class="alert alert-error fade-up"><i data-lucide="alert-circle"></i> 审批失败</div><a href="/admin/application" class="btn btn-default">返回</a>)";
        html += get_footer(); res.set_content(html, "text/html");
    }
}

void handle_admin_trip(const httplib::Request& req, httplib::Response& res) {
    auto result = db.queryResult("SELECT bt.*, e.emp_name FROM business_trip bt JOIN employee e ON bt.emp_id = e.emp_id ORDER BY bt.trip_start_time DESC");
    std::string html = get_admin_header();
    html += R"(<div class="page-header fade-up"><h1>任务管理</h1></div>
<div class="toolbar fade-up d1"><a href="/admin/add_trip" class="btn btn-primary"><i data-lucide="plus"></i> 添加任务</a></div>
<div class="table-wrap fade-up d2"><table><tr><th>编号</th><th>员工</th><th>地点</th><th>开始</th><th>结束</th><th>描述</th><th>状态</th><th>操作</th></tr>)";
    for (auto& row : result) {
        std::string badge;
        if (row["trip_status"] == "待确认") badge = R"(<span class="tag tag-warning">待确认</span>)";
        else if (row["trip_status"] == "进行中") badge = R"(<span class="tag tag-info">进行中</span>)";
        else badge = R"(<span class="tag tag-success">已完成</span>)";
        html += R"(<tr><td class="mono-cell">)" + row["trip_id"] + R"(</td><td><strong>)" + row["emp_name"] + R"(</strong></td><td>)" + row["trip_location"] + R"(</td><td class="mono-cell">)" + row["trip_start_time"] + R"(</td><td class="mono-cell">)" + row["trip_end_time"] + R"(</td><td class="text-cell">)" + row["trip_description"] + R"(</td><td>)" + badge + R"(</td><td class="actions"><a href="/admin/edit_trip?trip_id=)" + row["trip_id"] + R"(" class="btn-link">编辑</a></td></tr>)";
    }
    html += R"(</table></div>)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_add_trip(const httplib::Request& req, httplib::Response& res) {
    auto empList = db.queryResult("SELECT emp_id, emp_name FROM employee");
    std::string html = get_admin_header();
    html += R"(<div class="page-header fade-up"><h1>添加任务</h1></div>
<div style="display: grid; grid-template-columns: 1fr 1fr; gap: 16px;" class="fade-up d1">
<div class="form-section" style="margin: 0;"><h3>任务信息</h3>
<form method="post" action="/admin/save_trip">
<div class="form-row">
<div class="form-group"><label>员工<span class="required">*</span></label><select name="emp_id" required><option value="">请选择</option>)";
    for (auto& e : empList) html += R"(<option value=")" + e["emp_id"] + R"(">)" + e["emp_id"] + " - " + e["emp_name"] + R"(</option>)";
    html += R"(</select></div>
<div class="form-group"><label>地点<span class="required">*</span></label><input type="text" name="trip_location" required placeholder="上海"></div>
</div>
<div class="form-row">
<div class="form-group"><label>开始<span class="required">*</span></label><input type="datetime-local" name="trip_start_time" required></div>
<div class="form-group"><label>结束<span class="required">*</span></label><input type="datetime-local" name="trip_end_time" required></div>
</div>
<div class="form-group"><label>描述</label><textarea name="trip_description" placeholder="出差任务具体内容"></textarea></div>
<div class="form-actions"><button type="submit" class="btn btn-primary"><i data-lucide="save"></i> 添加</button><a href="/admin/trip" class="btn btn-default">取消</a></div>
</form></div>
<div class="card" style="margin: 0;"><div class="card-header"><h3><i data-lucide="info"></i>说明</h3></div>
<div style="font-size: 13px; color: #6b7280; line-height: 1.8;">
<p>创建后自动：</p>
<p style="padding-left: 16px;">• 向员工发送出差通知<br>• 任务状态设为"待确认"<br>• 员工确认后变更为"进行中"</p>
</div></div></div>)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_save_trip(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);
    std::string tripId = "TRIP_" + p["trip_start_time"].substr(0, 4) + p["trip_start_time"].substr(5, 2) + p["trip_start_time"].substr(8, 2) + "_" + p["emp_id"];
    if (db.execute("INSERT INTO business_trip (trip_id, emp_id, trip_location, trip_start_time, trip_end_time, trip_description, trip_status) VALUES ('" + tripId + "', '" + p["emp_id"] + "', '" + p["trip_location"] + "', '" + p["trip_start_time"] + ":00', '" + p["trip_end_time"] + ":00', '" + p["trip_description"] + "', '待确认')")) {
        std::string html = get_admin_header();
        html += R"(<div class="alert alert-success fade-up"><i data-lucide="check-circle"></i> 任务添加成功</div><a href="/admin/trip" class="btn btn-primary">返回</a>)";
        html += get_footer(); res.set_content(html, "text/html");
    } else {
        std::string html = get_admin_header();
        html += R"(<div class="alert alert-error fade-up"><i data-lucide="alert-circle"></i> 添加失败</div><a href="/admin/add_trip" class="btn btn-default">返回</a>)";
        html += get_footer(); res.set_content(html, "text/html");
    }
}

void handle_admin_edit_trip(const httplib::Request& req, httplib::Response& res) {
    std::string tripId = req.params.find("trip_id") != req.params.end() ? req.params.at("trip_id") : "";
    auto r = db.queryResult("SELECT * FROM business_trip WHERE trip_id = '" + tripId + "'");
    if (r.empty()) { std::string html = get_admin_header(); html += R"(<div class="alert alert-error fade-up">任务不存在</div>)"; html += get_footer(); res.set_content(html, "text/html"); return; }
    auto& trip = r[0];
    std::string html = get_admin_header();
    html += R"(<div class="page-header fade-up"><h1>编辑任务</h1></div>
<div class="form-section fade-up d1" style="max-width: 700px;"><h3>编辑 )" + tripId + R"(</h3>
<form method="post" action="/admin/update_trip"><input type="hidden" name="trip_id" value=")" + trip["trip_id"] + R"(">
<div class="form-row">
<div class="form-group"><label>员工<span class="required">*</span></label><input type="text" name="emp_id" value=")" + trip["emp_id"] + R"(" required></div>
<div class="form-group"><label>地点<span class="required">*</span></label><input type="text" name="trip_location" value=")" + trip["trip_location"] + R"(" required></div>
</div>
<div class="form-row">
<div class="form-group"><label>开始</label><input type="datetime-local" name="trip_start_time" value=")" + trip["trip_start_time"].substr(0, 16) + R"(" required></div>
<div class="form-group"><label>结束</label><input type="datetime-local" name="trip_end_time" value=")" + trip["trip_end_time"].substr(0, 16) + R"(" required></div>
</div>
<div class="form-group"><label>描述</label><textarea name="trip_description">)" + trip["trip_description"] + R"(</textarea></div>
<div class="form-row">
<div class="form-group"><label>状态</label><select name="trip_status">
<option value="待确认")" + (trip["trip_status"]=="待确认"?" selected":"") + R"(>待确认</option>
<option value="进行中")" + (trip["trip_status"]=="进行中"?" selected":"") + R"(>进行中</option>
<option value="已完成")" + (trip["trip_status"]=="已完成"?" selected":"") + R"(>已完成</option>
</select></div>
</div>
<div class="form-actions"><button type="submit" class="btn btn-primary"><i data-lucide="save"></i> 保存</button><a href="/admin/trip" class="btn btn-default">取消</a></div></form></div>)";
    html += get_footer(); res.set_content(html, "text/html");
}

void handle_admin_update_trip(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);
    if (db.execute("UPDATE business_trip SET emp_id = '" + p["emp_id"] + "', trip_location = '" + p["trip_location"] + "', trip_start_time = '" + p["trip_start_time"] + ":00', trip_end_time = '" + p["trip_end_time"] + ":00', trip_description = '" + p["trip_description"] + "', trip_status = '" + p["trip_status"] + "' WHERE trip_id = '" + p["trip_id"] + "'")) {
        std::string html = get_admin_header();
        html += R"(<div class="alert alert-success fade-up"><i data-lucide="check-circle"></i> 任务已更新</div><a href="/admin/trip" class="btn btn-primary">返回</a>)";
        html += get_footer(); res.set_content(html, "text/html");
    } else {
        std::string html = get_admin_header();
        html += R"(<div class="alert alert-error fade-up"><i data-lucide="alert-circle"></i> 更新失败</div><a href="/admin/trip" class="btn btn-default">返回</a>)";
        html += get_footer(); res.set_content(html, "text/html");
    }
}

void handle_admin_import(const httplib::Request& req, httplib::Response& res) {
    std::string html = get_admin_header();
    html += R"(<div class="page-header fade-up"><h1>批量导入</h1><p>粘贴CSV格式数据批量导入员工</p></div>
<div class="form-section fade-up d1" style="max-width: 700px;"><h3>CSV数据导入</h3>
<form method="post" action="/admin/import">
<div class="form-group"><label>CSV数据</label><textarea name="csv_data" rows="8" placeholder="每行一条记录，格式：&#10;工号,姓名,性别,部门编号,职位,身份证号,薪资账号,公务卡号,联系电话,邮箱&#10;&#10;示例：&#10;E006,赵八,男,D001,测试工程师,123456789012345678,6222021234567890123,6222021234567890124,13800138006,zhaoba@company.com"></textarea></div>
<div style="background: #fff7e6; border: 1px solid #ffd591; border-radius: 6px; padding: 12px; margin-bottom: 12px; font-size: 12px; color: #ad6800;">
格式：<strong>工号,姓名,性别,部门编号,职位,身份证号,薪资账号,公务卡号,联系电话,邮箱</strong><br>
部门编号必须存在（D001技术部, D002市场部, D003人事部），重复工号自动更新
</div>
<button type="submit" class="btn btn-primary"><i data-lucide="upload"></i> 导入数据</button>
</form></div>)";
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_import_post(const httplib::Request& req, httplib::Response& res) {
    auto params = parse_form_data(req.body);
    std::string content = params["csv_data"];
    if (content.empty()) {
        std::string html = get_admin_header();
        html += R"(<div class="alert alert-error fade-up">请输入数据</div><a href="/admin/import" class="btn btn-default">返回</a>)";
        html += get_footer(); res.set_content(html, "text/html"); return;
    }
    int s = 0, f = 0; std::stringstream ss(content); std::string line;
    while (std::getline(ss, line)) {
        if (line.empty()) continue;
        std::stringstream ls(line); std::vector<std::string> fd; std::string fl;
        while (std::getline(ls, fl, ',')) { if (!fl.empty() && fl.front()=='"' && fl.back()=='"') fl = fl.substr(1, fl.size()-2); fd.push_back(fl); }
        if (fd.size() >= 8) {
            std::string v1=fd[0], v2=fd[1], v3=fd[2], v4=fd[3], v5=fd[4], v6=fd.size()>5?fd[5]:"", v7=fd.size()>6?fd[6]:"", v8=fd.size()>7?fd[7]:"", v9=fd.size()>8?fd[8]:"", v10=fd.size()>9?fd[9]:"";
            if (db.execute("INSERT INTO employee (emp_id, emp_name, emp_gender, dept_id, emp_position, emp_id_card, emp_salary_account, emp_business_card, emp_phone, emp_email) VALUES ('"+v1+"','"+v2+"','"+v3+"','"+v4+"','"+v5+"','"+v6+"','"+v7+"','"+v8+"','"+v9+"','"+v10+"') ON DUPLICATE KEY UPDATE emp_name='"+v2+"', emp_gender='"+v3+"', dept_id='"+v4+"', emp_position='"+v5+"'")) s++; else f++;
        } else f++;
    }
    std::string html = get_admin_header();
    html += R"(<div class="alert alert-success fade-up"><i data-lucide="check-circle"></i> 导入完成 — 成功 )" + std::to_string(s) + R"( 条，失败 )" + std::to_string(f) + R"( 条</div><a href="/admin/employee" class="btn btn-primary">查看员工</a> <a href="/admin/import" class="btn btn-default">继续导入</a>)";
    html += get_footer(); res.set_content(html, "text/html");
}

void handle_admin_query(const httplib::Request& req, httplib::Response& res) {
    std::string html = get_admin_header();
    html += R"(<div class="page-header fade-up"><h1>高级查询</h1><p>精确/模糊查询员工、出差、申请信息</p></div>
<div class="form-section fade-up d1" style="max-width: 700px;"><h3>查询条件</h3>
<form method="get" action="/admin/query">
<div class="form-row">
<div class="form-group"><label>类型</label><select name="query_type"><option value="employee">员工</option><option value="trip">出差</option><option value="application">申请</option></select></div>
<div class="form-group"><label>条件</label><select name="condition"><option value="equal">精确</option><option value="like">模糊</option></select></div>
</div>
<div class="form-row">
<div class="form-group"><label>字段</label><select name="field"><option value="emp_id">工号</option><option value="emp_name">姓名</option><option value="dept_id">部门</option><option value="emp_position">职位</option><option value="trip_location">地点</option></select></div>
<div class="form-group"><label>关键词</label><input type="text" name="keyword" placeholder="输入关键词"></div>
</div>
<button type="submit" class="btn btn-primary"><i data-lucide="search"></i> 查询</button>
</form></div>)";
    
    if (req.params.count("keyword") > 0 && !req.params.at("keyword").empty()) {
        std::string qt = req.params.at("query_type");
        std::string cd = req.params.at("condition");
        std::string fd = req.params.at("field");
        std::string kw = req.params.at("keyword");
        std::string sql = cd=="equal" ? ("SELECT * FROM " + qt + " WHERE " + fd + " = '" + kw + "'") : ("SELECT * FROM " + qt + " WHERE " + fd + " LIKE '%" + kw + "%'");
        auto result = db.queryResult(sql);
        html += R"(<div class="table-wrap fade-up"><table>)";
        if (qt == "employee") {
            html += R"(<tr><th>工号</th><th>姓名</th><th>性别</th><th>部门</th><th>职位</th><th>电话</th></tr>)";
            for (auto& row : result) html += R"(<tr><td class="mono-cell">)" + row["emp_id"] + R"(</td><td><strong>)" + row["emp_name"] + R"(</strong></td><td>)" + row["emp_gender"] + R"(</td><td>)" + row["dept_id"] + R"(</td><td>)" + row["emp_position"] + R"(</td><td>)" + row["emp_phone"] + R"(</td></tr>)";
        } else if (qt == "trip") {
            html += R"(<tr><th>编号</th><th>地点</th><th>时间</th><th>员工</th><th>状态</th></tr>)";
            for (auto& row : result) {
                std::string badge;
                if (row["trip_status"] == "待确认") badge = R"(<span class="tag tag-warning">待确认</span>)";
                else if (row["trip_status"] == "进行中") badge = R"(<span class="tag tag-info">进行中</span>)";
                else badge = R"(<span class="tag tag-success">已完成</span>)";
                html += R"(<tr><td class="mono-cell">)" + row["trip_id"] + R"(</td><td>)" + row["trip_location"] + R"(</td><td class="mono-cell">)" + row["trip_start_time"] + R"(</td><td class="mono-cell">)" + row["emp_id"] + R"(</td><td>)" + badge + R"(</td></tr>)";
            }
        } else {
            html += R"(<tr><th>编号</th><th>申请人</th><th>地点</th><th>时间</th><th>状态</th></tr>)";
            for (auto& row : result) {
                std::string badge;
                if (row["app_status"] == "待审批") badge = R"(<span class="tag tag-warning">待审批</span>)";
                else if (row["app_status"] == "已批准") badge = R"(<span class="tag tag-success">已批准</span>)";
                else badge = R"(<span class="tag tag-danger">已驳回</span>)";
                html += R"(<tr><td class="mono-cell">)" + row["app_id"] + R"(</td><td class="mono-cell">)" + row["emp_id"] + R"(</td><td>)" + row["app_location"] + R"(</td><td class="mono-cell">)" + row["app_start_time"] + R"(</td><td>)" + badge + R"(</td></tr>)";
            }
        }
        html += R"(</table></div>)";
    }
    html += get_footer();
    res.set_content(html, "text/html");
}

void handle_admin_statistics(const httplib::Request& req, httplib::Response& res) {
    std::string html = get_admin_header();
    html += R"(<div class="page-header fade-up"><h1>统计分析</h1><p>数据可视化</p></div>)";
    
    auto empStats = db.queryResult("SELECT dept_id, COUNT(*) as c FROM employee GROUP BY dept_id");
    html += R"(<div class="chart-section fade-up d1"><h3><i data-lucide="users"></i>各部门员工数量</h3>)";
    for (auto& row : empStats)
        html += R"(<div class="bar-row"><div class="bar-label">)" + row["dept_id"] + R"(</div><div class="bar-track"><div class="bar-fill" style="width: )" + std::to_string(std::stoi(row["c"])*20) + R"(%; background: #1677ff;"></div></div><div class="bar-value">)" + row["c"] + R"(人</div></div>)";
    html += R"(</div>)";
    
    auto tripStats = db.queryResult("SELECT emp_id, COUNT(*) as c FROM business_trip GROUP BY emp_id ORDER BY c DESC LIMIT 10");
    html += R"(<div class="chart-section fade-up d2"><h3><i data-lucide="bar-chart-2"></i>员工出差次数</h3>)";
    int mx = 1; for (auto& row : tripStats) { int c = std::stoi(row["c"]); if (c > mx) mx = c; }
    for (auto& row : tripStats)
        html += R"(<div class="bar-row"><div class="bar-label">)" + row["emp_id"] + R"(</div><div class="bar-track"><div class="bar-fill" style="width: )" + std::to_string((std::stoi(row["c"])*100)/mx) + R"(%; background: #fa8c16;"></div></div><div class="bar-value">)" + row["c"] + R"(次</div></div>)";
    html += R"(</div>)";
    
    auto statusStats = db.queryResult("SELECT trip_status, COUNT(*) as c FROM business_trip GROUP BY trip_status");
    html += R"(<div class="chart-section fade-up d3"><h3><i data-lucide="pie-chart"></i>任务状态分布</h3>
<div style="display: flex; gap: 30px; align-items: center; flex-wrap: wrap;">
<div style="width: 160px; height: 160px; border-radius: 50%; background: conic-gradient()";
    int total = 0, angle = 0; for (auto& row : statusStats) total += std::stoi(row["c"]);
    std::vector<std::string> clrs = {"#1677ff", "#fa8c16", "#52c41a"}; int ci = 0; std::string cs;
    for (auto& row : statusStats) {
        int pct = total > 0 ? (std::stoi(row["c"]) * 100) / total : 0;
        int na = angle + (pct * 360) / 100;
        if (ci > 0) cs += ", ";
        cs += clrs[ci%3] + " " + std::to_string(angle) + "deg " + std::to_string(na) + "deg";
        angle = na; ci++;
    }
    html += std::string(R"pie(<div style="width: 160px; height: 160px; border-radius: 50%; background: conic-gradient()pie") + cs + R"pie(; display: flex; align-items: center; justify-content: center; flex-shrink: 0;\">)pie"
+ R"pie(<div style="width: 55px; height: 55px; border-radius: 50%; background: #fff; display: flex; flex-direction: column; align-items: center; justify-content: center;"><div style="font-weight: 700; font-size: 18px;">)pie" + std::to_string(total) + R"pie(</div><div style="font-size: 10px; color: #9ca3af;">总计</div></div>)pie"
+ R"pie(</div>)pie"
+ R"pie(<div style="display: flex; flex-direction: column; gap: 8px;">)pie";
    ci = 0;
    for (auto& row : statusStats) {
        int pct = total > 0 ? (std::stoi(row["c"]) * 100) / total : 0;
        html += R"(<div style="display: flex; align-items: center; gap: 8px;"><div style="width: 10px; height: 10px; border-radius: 2px; background: )" + clrs[ci%3] + R"(;"></div><span style="font-size: 13px;">)" + row["trip_status"] + R"(</span><span style="font-weight: 600; font-size: 13px;">)" + std::to_string(pct) + R"(%</span></div>)";
        ci++;
    }
    html += R"(</div></div></div>)";
    
    auto monthStats = db.queryResult("SELECT DATE_FORMAT(trip_start_time, '%Y-%m') as m, COUNT(*) as c FROM business_trip GROUP BY DATE_FORMAT(trip_start_time, '%Y-%m') ORDER BY m LIMIT 12");
    html += R"(<div class="chart-section fade-up d3"><h3><i data-lucide="trending-up"></i>月度趋势</h3>
<div style="display: flex; align-items: flex-end; justify-content: space-around; height: 150px; gap: 6px;">)";
    int mmx = 1; for (auto& row : monthStats) { int c = std::stoi(row["c"]); if (c > mmx) mmx = c; }
    for (auto& row : monthStats) {
        int h = mmx > 0 ? (std::stoi(row["c"]) * 100) / mmx : 0;
        html += R"(<div style="flex: 1; display: flex; flex-direction: column; align-items: center; height: 100%; gap: 4px;"><div style="width: 100%; max-width: 30px; flex: 1; border-radius: 4px 4px 0 0; background: linear-gradient(180deg, rgba(22,119,255,0.3), #1677ff); height: )" + std::to_string(h) + R"(%; position: relative;"><div style="position: absolute; top: -18px; left: 50%; transform: translateX(-50%); font-size: 11px; font-weight: 600;">)" + row["c"] + R"(</div></div><div style="font-size: 10px; color: #9ca3af; writing-mode: vertical-lr;">)" + row["m"] + R"(</div></div>)";
    }
    html += R"(</div></div>)";
    
    html += get_footer();
    res.set_content(html, "text/html");
}
