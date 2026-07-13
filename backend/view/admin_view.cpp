#include "admin_view.h"
#include "layout.h"
#include "../utils/security_utils.h"

std::string AdminView::renderIndex(int deptCount, int empCount,
                                    int pendCount, int tripCount) {
    std::string html = Layout::adminHeader();
    html += R"(
<div class="page-header fade-up">
<h1>管理控制台</h1>
<p>员工管理 · 部门管理 · 申请审批 · 任务管理 · 数据导入 · 统计分析</p>
</div>
<div class="stats-row fade-up d1">
<div class="stat-item"><div class="stat-icon blue"><i data-lucide="grid"></i></div><div class="stat-content"><div class="num">8</div><div class="lbl">管理模块</div></div></div>
<div class="stat-item"><div class="stat-icon green"><i data-lucide="building"></i></div><div class="stat-content"><div class="num">)" + std::to_string(deptCount) + R"(</div><div class="lbl">部门数量</div></div></div>
<div class="stat-item"><div class="stat-icon orange"><i data-lucide="users"></i></div><div class="stat-content"><div class="num">)" + std::to_string(empCount) + R"(</div><div class="lbl">员工数量</div></div></div>
<div class="stat-item"><div class="stat-icon red"><i data-lucide="clock"></i></div><div class="stat-content"><div class="num">)" + std::to_string(pendCount) + R"(</div><div class="lbl">待审批</div></div></div>
</div>
<div class="card fade-up d2">
<div class="card-header"><h3><i data-lucide="grid"></i>功能模块</h3></div>
<div class="quick-grid">)";
    struct Mod { std::string icon, label, link, color; };
    Mod mods[] = {
        {"users","员工管理","/admin/employee","#3b82f6"},
        {"building","部门管理","/admin/department","#22c55e"},
        {"file-check","申请审批","/admin/application","#f59e0b"},
        {"plane","任务管理","/admin/trip","#7b61ff"},
        {"upload","批量导入","/admin/import","#ec4899"},
        {"search","高级查询","/admin/query","#06b6d4"},
        {"bar-chart-2","统计分析","/admin/statistics","#22c55e"},
    };
    for (auto& m : mods) {
        html += R"(<a href=")" + m.link + R"(" class="quick-item">
<div class="quick-icon" style="background: linear-gradient(135deg, )" + m.color + R"(18, )" + m.color + R"(08);"><i data-lucide=")" + m.icon + R"(" style="width: 20px; height: 20px; color: )" + m.color + R"(;"></i></div>
<span>)" + m.label + R"(</span>
</a>)";
    }
    html += R"(</div></div>)";
    html += Layout::footer();
    return html;
}

std::string AdminView::renderEmployeeList(const std::vector<EmployeeData>& emps) {
    std::string html = Layout::adminHeader();
    html += R"(<div class="page-header fade-up"><h1>员工管理</h1></div>
<div class="toolbar fade-up d1">
<div class="toolbar-left">
<a href="/admin/add_employee" class="btn btn-primary"><i data-lucide="plus"></i> 添加员工</a>
<a href="/admin/import" class="btn btn-default"><i data-lucide="upload"></i> 批量导入</a>
</div>
<div class="toolbar-right"><span style="font-size: 13px; color: #6b7280;">共 )" + std::to_string(emps.size()) + R"( 条记录</span></div>
</div>
<div class="table-wrap fade-up d2"><table><tr><th>工号</th><th>姓名</th><th>性别</th><th>部门</th><th>职位</th><th>联系电话</th><th>操作</th></tr>)";
    for (auto& e : emps) {
        auto deptR = db.queryResult("SELECT dept_name FROM department WHERE dept_id = '" + SecurityUtils::escapeSQL(e.dept_id) + "'");
        std::string dn = deptR.empty() ? SecurityUtils::escapeHTML(e.dept_id) : SecurityUtils::escapeHTML(deptR[0]["dept_name"]);
        html += R"(<tr><td class="mono-cell">)" + SecurityUtils::escapeHTML(e.emp_id) + R"(</td><td><strong>)" + SecurityUtils::escapeHTML(e.emp_name) + R"(</strong></td><td>)" + SecurityUtils::escapeHTML(e.emp_gender) + R"(</td><td>)" + dn + R"(</td><td>)" + SecurityUtils::escapeHTML(e.emp_position) + R"(</td><td>)" + SecurityUtils::escapeHTML(e.emp_phone) + R"(</td><td class="actions"><a href="/admin/edit_employee?emp_id=)" + SecurityUtils::escapeHTML(e.emp_id) + R"(" class="btn-link">编辑</a><a href="/admin/delete_employee?emp_id=)" + SecurityUtils::escapeHTML(e.emp_id) + R"(" class="btn-link danger">删除</a></td></tr>)";
    }
    html += R"(</table></div>)";
    html += Layout::footer();
    return html;
}

std::string AdminView::renderAddEmployee(const std::vector<std::pair<std::string,std::string>>& depts) {
    std::string html = Layout::adminHeader();
    html += R"(<div class="page-header fade-up"><h1>添加员工</h1></div>
<div class="split-row fade-up d1">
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
    for (auto& d : depts) html += R"(<option value=")" + d.first + R"(">)" + d.first + " - " + d.second + R"(</option>)";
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
    for (auto& d : depts) html += R"(<div style="padding: 6px 10px; font-size: 13px; background: #f9fafb; border-radius: 4px;"><span class="mono-cell" style="color: #1677ff;">)" + d.first + R"(</span> )" + d.second + R"(</div>)";
    html += R"(</div></div></div>)";
    html += Layout::footer();
    return html;
}

std::string AdminView::renderEditEmployee(const EmployeeData& emp,
                                            const std::string& deptName,
                                            const std::vector<std::pair<std::string,std::string>>& depts,
                                            int tripCount) {
    std::string html = Layout::adminHeader();
    html += R"(<div class="page-header fade-up"><h1>编辑员工</h1></div>
<div class="profile-card fade-up d1" style="display: flex; align-items: center; gap: 16px; margin-bottom: 16px;">
<div class="profile-avatar">)" + SecurityUtils::escapeHTML(emp.emp_name.substr(0,1)) + R"(</div>
<div><h2 style="font-size: 16px;">)" + SecurityUtils::escapeHTML(emp.emp_name) + R"(</h2><div style="font-size: 13px; color: #6b7280;">)" + SecurityUtils::escapeHTML(emp.emp_position) + R"( · )" + SecurityUtils::escapeHTML(deptName) + R"( · 出差 )" + std::to_string(tripCount) + R"( 次</div></div>
</div>
<div class="split-row fade-up d2">
<div class="form-section" style="margin: 0;">
<h3>编辑信息</h3>
<form method="post" action="/admin/update_employee">
<input type="hidden" name="emp_id" value=")" + SecurityUtils::escapeHTML(emp.emp_id) + R"(">
<div class="form-row">
<div class="form-group"><label>姓名<span class="required">*</span></label><input type="text" name="emp_name" value=")" + SecurityUtils::escapeHTML(emp.emp_name) + R"(" required></div>
<div class="form-group"><label>性别<span class="required">*</span></label><input type="text" name="emp_gender" value=")" + SecurityUtils::escapeHTML(emp.emp_gender) + R"(" required></div>
</div>
<div class="form-row">
<div class="form-group"><label>部门</label><select name="dept_id"><option value="">请选择</option>)";
    for (auto& d : depts) {
        std::string sel = (d.first == emp.dept_id) ? " selected" : "";
        html += R"(<option value=")" + SecurityUtils::escapeHTML(d.first) + R"(")" + sel + R"(>)" + SecurityUtils::escapeHTML(d.first) + " - " + SecurityUtils::escapeHTML(d.second) + R"(</option>)";
    }
    html += R"(</select></div>
<div class="form-group"><label>职位<span class="required">*</span></label><input type="text" name="emp_position" value=")" + SecurityUtils::escapeHTML(emp.emp_position) + R"(" required></div>
</div>
<div class="form-row">
<div class="form-group"><label>身份证号</label><input type="text" name="emp_id_card" value=")" + SecurityUtils::escapeHTML(emp.emp_id_card) + R"("></div>
<div class="form-group"><label>薪资账号<span class="required">*</span></label><input type="text" name="emp_salary_account" value=")" + SecurityUtils::escapeHTML(emp.emp_salary_account) + R"(" required></div>
</div>
<div class="form-row">
<div class="form-group"><label>公务卡号</label><input type="text" name="emp_business_card" value=")" + SecurityUtils::escapeHTML(emp.emp_business_card) + R"("></div>
<div class="form-group"><label>联系电话</label><input type="text" name="emp_phone" value=")" + SecurityUtils::escapeHTML(emp.emp_phone) + R"("></div>
</div>
<div class="form-row">
<div class="form-group"><label>邮箱</label><input type="text" name="emp_email" value=")" + SecurityUtils::escapeHTML(emp.emp_email) + R"("></div>
<div class="form-group"><label>家庭住址</label><input type="text" name="emp_address" value=")" + SecurityUtils::escapeHTML(emp.emp_address) + R"("></div>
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
<div style="color: #9ca3af;">工号</div><div class="mono-cell" style="color: #1677ff;">)" + SecurityUtils::escapeHTML(emp.emp_id) + R"(</div>
<div style="color: #9ca3af;">姓名</div><div>)" + SecurityUtils::escapeHTML(emp.emp_name) + R"(</div>
<div style="color: #9ca3af;">部门</div><div>)" + SecurityUtils::escapeHTML(deptName) + R"(</div>
<div style="color: #9ca3af;">出差次数</div><div>)" + std::to_string(tripCount) + R"( 次</div>
</div>
</div>
</div>)";
    html += Layout::footer();
    return html;
}

// Department views
std::string AdminView::renderDepartmentList(const std::vector<std::map<std::string,std::string>>& depts) {
    std::string html = Layout::adminHeader();
    html += R"(<div class="page-header fade-up"><h1>部门管理</h1></div>
<div class="toolbar fade-up d1"><a href="/admin/add_department" class="btn btn-primary"><i data-lucide="plus"></i> 添加部门</a></div>
<div class="table-wrap fade-up d2"><table><tr><th>编号</th><th>名称</th><th>负责人</th><th>操作</th></tr>)";
    for (auto& row : depts) {
        std::string mgr = row.count("emp_name") && !row.at("emp_name").empty()
            ? SecurityUtils::escapeHTML(row.at("dept_manager")) + " " + SecurityUtils::escapeHTML(row.at("emp_name"))
            : (row.at("dept_manager").empty() ? "-" : SecurityUtils::escapeHTML(row.at("dept_manager")));
        html += R"(<tr><td class="mono-cell">)" + SecurityUtils::escapeHTML(row.at("dept_id")) + R"(</td><td><strong>)" + SecurityUtils::escapeHTML(row.at("dept_name")) + R"(</strong></td><td>)" + mgr + R"(</td><td class="actions"><a href="/admin/edit_department?dept_id=)" + SecurityUtils::escapeHTML(row.at("dept_id")) + R"(" class="btn-link">编辑</a><a href="/admin/delete_department?dept_id=)" + SecurityUtils::escapeHTML(row.at("dept_id")) + R"(" class="btn-link danger">删除</a></td></tr>)";
    }
    html += R"(</table></div>)";
    html += Layout::footer();
    return html;
}

std::string AdminView::renderAddDepartment(const std::vector<std::pair<std::string,std::string>>& emps) {
    std::string html = Layout::adminHeader();
    html += R"(<div class="page-header fade-up"><h1>添加部门</h1></div>
<div class="form-section fade-up d1" style="max-width: 600px;">
<h3>部门信息</h3>
<form method="post" action="/admin/save_department">
<div class="form-row">
<div class="form-group"><label>部门编号<span class="required">*</span></label><input type="text" name="dept_id" required placeholder="D004"></div>
<div class="form-group"><label>部门名称<span class="required">*</span></label><input type="text" name="dept_name" required></div>
</div>
<div class="form-group"><label>部门负责人</label><select name="dept_manager"><option value="">暂不指定</option>)";
    for (auto& e : emps) html += R"(<option value=")" + e.first + R"(">)" + e.first + " - " + e.second + R"(</option>)";
    html += R"(</select></div>
<div class="form-actions"><button type="submit" class="btn btn-primary"><i data-lucide="save"></i> 添加</button><a href="/admin/department" class="btn btn-default">取消</a></div></form></div>)";
    html += Layout::footer();
    return html;
}

std::string AdminView::renderEditDepartment(const std::map<std::string,std::string>& dept,
                                              const std::vector<std::pair<std::string,std::string>>& emps) {
    std::string html = Layout::adminHeader();
    html += R"(<div class="page-header fade-up"><h1>编辑部门</h1></div>
<div class="form-section fade-up d1" style="max-width: 600px;"><h3>编辑 )" + dept.at("dept_id") + R"(</h3>
<form method="post" action="/admin/update_department"><input type="hidden" name="dept_id" value=")" + dept.at("dept_id") + R"(">
<div class="form-row">
<div class="form-group"><label>部门名称<span class="required">*</span></label><input type="text" name="dept_name" value=")" + dept.at("dept_name") + R"(" required></div>
<div class="form-group"><label>负责人</label><select name="dept_manager"><option value="">暂不指定</option>)";
    for (auto& e : emps) {
        std::string sel = (e.first == dept.at("dept_manager")) ? " selected" : "";
        html += R"(<option value=")" + e.first + R"(")" + sel + R"(>)" + e.first + " - " + e.second + R"(</option>)";
    }
    html += R"(</select></div></div>
<div class="form-actions"><button type="submit" class="btn btn-primary"><i data-lucide="save"></i> 保存</button><a href="/admin/department" class="btn btn-default">取消</a></div></form></div>)";
    html += Layout::footer();
    return html;
}

// Application list
std::string AdminView::renderAppList(const std::vector<ApplicationData>& apps) {
    std::string html = Layout::adminHeader();
    int pc = 0; for (auto& a : apps) if (a.app_status == "待审批") pc++;
    html += R"(<div class="page-header fade-up"><h1>申请审批</h1></div>
<div class="stats-row fade-up d1">
<div class="stat-item"><div class="stat-icon blue"><i data-lucide="file-text"></i></div><div class="stat-content"><div class="num">)" + std::to_string(apps.size()) + R"(</div><div class="lbl">总申请</div></div></div>
<div class="stat-item"><div class="stat-icon orange"><i data-lucide="clock"></i></div><div class="stat-content"><div class="num">)" + std::to_string(pc) + R"(</div><div class="lbl">待审批</div></div></div>
</div>
<div class="table-wrap fade-up d2"><table><tr><th>申请人</th><th>部门</th><th>地点</th><th>时间</th><th>理由</th><th>提交时间</th><th>状态</th><th>操作</th></tr>)";
    for (auto& row : apps) {
        std::string badge;
        if (row.app_status == "待审批") badge = R"(<span class="tag tag-warning">待审批</span>)";
        else if (row.app_status == "已批准") badge = R"(<span class="tag tag-success">已批准</span>)";
        else badge = R"(<span class="tag tag-danger">已驳回</span>)";
        std::string actions;
        if (row.app_status == "待审批") {
            actions = R"(<form method="post" action="/admin/approve_application" style="display:inline"><input type="hidden" name="app_id" value=")" + SecurityUtils::escapeHTML(row.app_id) + R"("><input type="hidden" name="action" value="approve"><button class="btn btn-success btn-sm"><i data-lucide="check"></i></button></form> <form method="post" action="/admin/approve_application" style="display:inline"><input type="hidden" name="app_id" value=")" + SecurityUtils::escapeHTML(row.app_id) + R"("><input type="hidden" name="action" value="reject"><button class="btn btn-danger btn-sm"><i data-lucide="x"></i></button></form>)";
        }
        html += R"(<tr><td><strong>)" + SecurityUtils::escapeHTML(row.emp_name) + R"(</strong></td><td>)" + SecurityUtils::escapeHTML(row.dept_id) + R"(</td><td>)" + SecurityUtils::escapeHTML(row.app_location) + R"(</td><td class="mono-cell">)" + SecurityUtils::escapeHTML(row.app_start_time) + R"(</td><td class="text-cell">)" + SecurityUtils::escapeHTML(row.app_reason) + R"(</td><td class="mono-cell">)" + SecurityUtils::escapeHTML(row.app_submit_time) + R"(</td><td>)" + badge + R"(</td><td class="actions">)" + actions + R"(</td></tr>)";
    }
    html += R"(</table></div>)";
    html += Layout::footer();
    return html;
}

// Trip list
std::string AdminView::renderTripList(const std::vector<TripData>& trips) {
    std::string html = Layout::adminHeader();
    html += R"(<div class="page-header fade-up"><h1>任务管理</h1></div>
<div class="toolbar fade-up d1"><a href="/admin/add_trip" class="btn btn-primary"><i data-lucide="plus"></i> 添加任务</a></div>
<div class="table-wrap fade-up d2"><table><tr><th>编号</th><th>员工</th><th>地点</th><th>开始</th><th>结束</th><th>描述</th><th>状态</th><th>操作</th></tr>)";
    for (auto& row : trips) {
        std::string badge;
        if (row.trip_status == "待确认") badge = R"(<span class="tag tag-warning">待确认</span>)";
        else if (row.trip_status == "进行中") badge = R"(<span class="tag tag-info">进行中</span>)";
        else badge = R"(<span class="tag tag-success">已完成</span>)";
        html += R"(<tr><td class="mono-cell">)" + SecurityUtils::escapeHTML(row.trip_id) + R"(</td><td><strong>)" + SecurityUtils::escapeHTML(row.emp_name) + R"(</strong></td><td>)" + SecurityUtils::escapeHTML(row.trip_location) + R"(</td><td class="mono-cell">)" + SecurityUtils::escapeHTML(row.trip_start_time) + R"(</td><td class="mono-cell">)" + SecurityUtils::escapeHTML(row.trip_end_time) + R"(</td><td class="text-cell">)" + SecurityUtils::escapeHTML(row.trip_description) + R"(</td><td>)" + badge + R"(</td><td class="actions"><a href="/admin/edit_trip?trip_id=)" + SecurityUtils::escapeHTML(row.trip_id) + R"(" class="btn-link">编辑</a></td></tr>)";
    }
    html += R"(</table></div>)";
    html += Layout::footer();
    return html;
}

std::string AdminView::renderAddTrip(const std::vector<std::pair<std::string,std::string>>& emps) {
    std::string html = Layout::adminHeader();
    html += R"(<div class="page-header fade-up"><h1>添加任务</h1></div>
<div class="split-row fade-up d1">
<div class="form-section" style="margin: 0;"><h3>任务信息</h3>
<form method="post" action="/admin/save_trip">
<div class="form-row">
<div class="form-group"><label>员工<span class="required">*</span></label><select name="emp_id" required><option value="">请选择</option>)";
    for (auto& e : emps) html += R"(<option value=")" + e.first + R"(">)" + e.first + " - " + e.second + R"(</option>)";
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
    html += Layout::footer();
    return html;
}

std::string AdminView::renderEditTrip(const TripData& trip) {
    std::string html = Layout::adminHeader();
    html += R"(<div class="page-header fade-up"><h1>编辑任务</h1></div>
<div class="form-section fade-up d1" style="max-width: 700px;"><h3>编辑 )" + SecurityUtils::escapeHTML(trip.trip_id) + R"(</h3>
<form method="post" action="/admin/update_trip"><input type="hidden" name="trip_id" value=")" + SecurityUtils::escapeHTML(trip.trip_id) + R"(">
<div class="form-row">
<div class="form-group"><label>员工<span class="required">*</span></label><input type="text" name="emp_id" value=")" + SecurityUtils::escapeHTML(trip.emp_id) + R"(" required></div>
<div class="form-group"><label>地点<span class="required">*</span></label><input type="text" name="trip_location" value=")" + SecurityUtils::escapeHTML(trip.trip_location) + R"(" required></div>
</div>
<div class="form-row">
<div class="form-group"><label>开始</label><input type="datetime-local" name="trip_start_time" value=")" + SecurityUtils::escapeHTML(trip.trip_start_time.substr(0,16)) + R"(" required></div>
<div class="form-group"><label>结束</label><input type="datetime-local" name="trip_end_time" value=")" + SecurityUtils::escapeHTML(trip.trip_end_time.substr(0,16)) + R"(" required></div>
</div>
<div class="form-group"><label>描述</label><textarea name="trip_description">)" + SecurityUtils::escapeHTML(trip.trip_description) + R"(</textarea></div>
<div class="form-row">
<div class="form-group"><label>状态</label><select name="trip_status">
<option value="待确认")" + (trip.trip_status=="待确认"?" selected":"") + R"(>待确认</option>
<option value="进行中")" + (trip.trip_status=="进行中"?" selected":"") + R"(>进行中</option>
<option value="已完成")" + (trip.trip_status=="已完成"?" selected":"") + R"(>已完成</option>
</select></div>
</div>
<div class="form-actions"><button type="submit" class="btn btn-primary"><i data-lucide="save"></i> 保存</button><a href="/admin/trip" class="btn btn-default">取消</a></div></form></div>)";
    html += Layout::footer();
    return html;
}

// Messages
std::string AdminView::renderSuccess(const std::string& msg, const std::string& link) {
    std::string html = Layout::adminHeader();
    html += R"(<div class="alert alert-success fade-up"><i data-lucide="check-circle"></i> )" + msg + R"(</div><a href=")" + link + R"(" class="btn btn-primary">返回</a>)";
    html += Layout::footer();
    return html;
}

std::string AdminView::renderError(const std::string& msg, const std::string& link) {
    std::string html = Layout::adminHeader();
    html += R"(<div class="alert alert-error fade-up"><i data-lucide="alert-circle"></i> )" + msg + R"(</div><a href=")" + link + R"(" class="btn btn-default">返回</a>)";
    html += Layout::footer();
    return html;
}

std::string AdminView::renderImport() {
    std::string html = Layout::adminHeader();
    html += R"html(<div class="page-header fade-up"><h1>批量导入</h1><p>上传 Excel 文件批量导入员工信息</p></div>
<style>
.upload-zone { border: 2px dashed #334155; border-radius: 12px; padding: 40px 20px; text-align: center; cursor: pointer; transition: all 0.3s; background: rgba(255,255,255,0.02); }
.upload-zone:hover, .upload-zone.dragover { border-color: #3b82f6; background: rgba(59,130,246,0.05); }
.upload-zone svg { width: 40px; height: 40px; color: #64748b; margin-bottom: 12px; }
.upload-zone p { color: #94a3b8; font-size: 14px; margin: 0; }
.upload-zone .filename { color: #3b82f6; font-weight: 600; font-size: 15px; margin-top: 8px; display: none; }
.upload-zone .format-hint { color: #64748b; font-size: 12px; margin-top: 8px; }
.preview-wrap { display: none; margin-top: 20px; }
.preview-wrap.show { display: block; }
.preview-stats { display: flex; gap: 16px; margin-bottom: 12px; flex-wrap: wrap; }
.preview-stat { background: rgba(255,255,255,0.03); border: 1px solid #1e293b; border-radius: 8px; padding: 8px 16px; font-size: 13px; color: #94a3b8; }
.preview-stat strong { color: #f1f5f9; }
.preview-table-wrap { max-height: 320px; overflow-y: auto; border: 1px solid #1e293b; border-radius: 8px; }
.preview-table-wrap table { margin: 0; }
.preview-table-wrap th { position: sticky; top: 0; background: #1e293b; z-index: 1; }
</style>
<script src="https://cdn.sheetjs.com/xlsx-0.20.3/package/dist/xlsx.full.min.js"></script>
<script>
function handleFile(file) {
    if (!file) return;
    var reader = new FileReader();
    reader.onload = function(e) {
        try {
            var wb = XLSX.read(new Uint8Array(e.target.result), {type:'array'});
            var ws = wb.Sheets[wb.SheetNames[0]];
            var rows = XLSX.utils.sheet_to_json(ws, {header:1, defval:''});
            if (rows.length < 2) { alert('数据不足，至少需要标题行+1条数据'); return; }
            var headers = rows[0];
            var dataRows = rows.slice(1);
            var csv = '';
            var preview = '<div class="preview-stats">';
            preview += '<span class="preview-stat">共 <strong>' + dataRows.length + '</strong> 条员工记录</span>';
            preview += '<span class="preview-stat">字段 <strong>' + headers.length + '</strong> 列</span>';
            preview += '</div><div class="preview-table-wrap"><table><thead><tr>';
            for (var j = 0; j < headers.length; j++) {
                preview += '<th>' + (headers[j] || '') + '</th>';
            }
            preview += '</tr></thead><tbody>';
            var previewCount = Math.min(dataRows.length, 20);
            for (var i = 0; i < dataRows.length; i++) {
                if (i < previewCount) {
                    preview += '<tr>';
                    for (var j = 0; j < dataRows[i].length; j++) {
                        preview += '<td>' + (dataRows[i][j] != null ? dataRows[i][j] : '') + '</td>';
                    }
                    for (var j = dataRows[i].length; j < headers.length; j++) {
                        preview += '<td></td>';
                    }
                    preview += '</tr>';
                }
                var vals = [];
                for (var j = 0; j < dataRows[i].length; j++) {
                    var v = String(dataRows[i][j] != null ? dataRows[i][j] : '');
                    if (v.indexOf(',') >= 0 || v.indexOf('"') >= 0 || v.indexOf('\n') >= 0) {
                        v = '"' + v.replace(/"/g, '""') + '"';
                    }
                    vals.push(v);
                }
                csv += vals.join(',') + '\n';
            }
            if (dataRows.length > 20) {
                preview += '<tr><td colspan="' + headers.length + '" style="text-align:center;color:#64748b;">... 还有 ' + (dataRows.length - 20) + ' 条未显示</td></tr>';
            }
            preview += '</tbody></table></div>';
            document.getElementById('preview').innerHTML = preview;
            document.getElementById('preview').classList.add('show');
            document.getElementById('csvData').value = csv;
            document.getElementById('importBtn').disabled = false;
            document.querySelector('.filename').textContent = file.name + ' (' + (file.size / 1024).toFixed(1) + ' KB)';
            document.querySelector('.filename').style.display = 'block';
            document.querySelector('.upload-placeholder').style.display = 'none';
        } catch(err) {
            alert('解析 Excel 文件失败：' + err.message);
        }
    };
    reader.readAsArrayBuffer(file);
}
document.addEventListener('DOMContentLoaded', function() {
    var zone = document.querySelector('.upload-zone');
    var inp = document.getElementById('fileInput');
    if (!zone || !inp) return;
    zone.addEventListener('click', function() { inp.click(); });
    zone.addEventListener('dragover', function(e) { e.preventDefault(); zone.classList.add('dragover'); });
    zone.addEventListener('dragleave', function() { zone.classList.remove('dragover'); });
    zone.addEventListener('drop', function(e) {
        e.preventDefault(); zone.classList.remove('dragover');
        if (e.dataTransfer.files.length) { inp.files = e.dataTransfer.files; handleFile(inp.files[0]); }
    });
    inp.addEventListener('change', function() { if (this.files.length) handleFile(this.files[0]); });
});
</script>
<div class="form-section fade-up d1" style="max-width: 780px;">
<h3><i data-lucide="file-spreadsheet"></i> Excel 员工数据导入</h3>
<div class="upload-zone">
<i data-lucide="upload" class="upload-placeholder"></i>
<p class="upload-placeholder">点击或拖拽 Excel 文件到此处</p>
<div class="filename"></div>
<div class="format-hint">支持 .xlsx / .xls 格式</div>
</div>
<input type="file" id="fileInput" accept=".xlsx,.xls" style="display:none">
<input type="hidden" id="csvData">
<div id="preview" class="preview-wrap"></div>
<div class="import-hint" style="margin-top: 12px;">
Excel 列顺序：<strong>工号, 姓名, 性别, 部门编号, 职位, 身份证号, 薪资账号, 公务卡号, 联系电话, 邮箱</strong><br>
第一行为列标题（名称不限），部门编号必须已存在（D001技术部, D002市场部, D003人事部），重复工号自动更新
</div>
<button type="button" class="btn btn-primary" id="importBtn" disabled style="margin-top: 16px;" onclick="doImport()">
<i data-lucide="upload"></i> 导入数据
</button>
</div>
<script>
function doImport() {
    var csv = document.getElementById('csvData').value;
    if (!csv) { alert('请先选择 Excel 文件'); return; }
    var btn = document.getElementById('importBtn');
    btn.disabled = true;
    btn.innerHTML = '<i data-lucide="loader"></i> 导入中...';
    lucide.createIcons();
    var xhr = new XMLHttpRequest();
    xhr.open('POST', '/admin/import', true);
    xhr.setRequestHeader('Content-Type', 'text/plain; charset=UTF-8');
    xhr.onload = function() {
        document.open();
        document.write(xhr.responseText);
        document.close();
    };
    xhr.onerror = function() {
        alert('网络请求失败');
        btn.disabled = false;
        btn.innerHTML = '<i data-lucide="upload"></i> 导入数据';
        lucide.createIcons();
    };
    xhr.send(csv);
}
</script>)html";
    html += Layout::footer();
    return html;
}

std::string AdminView::renderImportResult(int success, int failed) {
    std::string html = Layout::adminHeader();
    html += R"(<div class="alert alert-success fade-up"><i data-lucide="check-circle"></i> 导入完成 — 成功 )" + std::to_string(success) + R"( 条，失败 )" + std::to_string(failed) + R"( 条</div><a href="/admin/employee" class="btn btn-primary">查看员工</a> <a href="/admin/import" class="btn btn-default">继续导入</a>)";
    html += Layout::footer();
    return html;
}

std::string AdminView::renderQuery() {
    std::string html = Layout::adminHeader();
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
    html += Layout::footer();
    return html;
}

std::string AdminView::renderQueryResult(const std::string& type,
                                          const std::vector<std::map<std::string,std::string>>& result) {
    std::string html = Layout::adminHeader();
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
    if (!result.empty()) {
        html += R"(<div class="table-wrap fade-up"><table>)";
        if (type == "employee") {
            html += R"(<tr><th>工号</th><th>姓名</th><th>性别</th><th>部门</th><th>职位</th><th>电话</th></tr>)";
            for (auto& row : result)
                html += R"(<tr><td class="mono-cell">)" + SecurityUtils::escapeHTML(row.at("emp_id")) + R"(</td><td><strong>)" + SecurityUtils::escapeHTML(row.at("emp_name")) + R"(</strong></td><td>)" + SecurityUtils::escapeHTML(row.at("emp_gender")) + R"(</td><td>)" + SecurityUtils::escapeHTML(row.at("dept_id")) + R"(</td><td>)" + SecurityUtils::escapeHTML(row.at("emp_position")) + R"(</td><td>)" + SecurityUtils::escapeHTML(row.at("emp_phone")) + R"(</td></tr>)";
        } else if (type == "trip") {
            html += R"(<tr><th>编号</th><th>地点</th><th>时间</th><th>员工</th><th>状态</th></tr>)";
            for (auto& row : result) {
                std::string badge;
                if (row.at("trip_status") == "待确认") badge = R"(<span class="tag tag-warning">待确认</span>)";
                else if (row.at("trip_status") == "进行中") badge = R"(<span class="tag tag-info">进行中</span>)";
                else badge = R"(<span class="tag tag-success">已完成</span>)";
                html += R"(<tr><td class="mono-cell">)" + SecurityUtils::escapeHTML(row.at("trip_id")) + R"(</td><td>)" + SecurityUtils::escapeHTML(row.at("trip_location")) + R"(</td><td class="mono-cell">)" + SecurityUtils::escapeHTML(row.at("trip_start_time")) + R"(</td><td class="mono-cell">)" + SecurityUtils::escapeHTML(row.at("emp_id")) + R"(</td><td>)" + badge + R"(</td></tr>)";
            }
        } else {
            html += R"(<tr><th>编号</th><th>申请人</th><th>地点</th><th>时间</th><th>状态</th></tr>)";
            for (auto& row : result) {
                std::string badge;
                if (row.at("app_status") == "待审批") badge = R"(<span class="tag tag-warning">待审批</span>)";
                else if (row.at("app_status") == "已批准") badge = R"(<span class="tag tag-success">已批准</span>)";
                else badge = R"(<span class="tag tag-danger">已驳回</span>)";
                html += R"(<tr><td class="mono-cell">)" + SecurityUtils::escapeHTML(row.at("app_id")) + R"(</td><td class="mono-cell">)" + SecurityUtils::escapeHTML(row.at("emp_id")) + R"(</td><td>)" + SecurityUtils::escapeHTML(row.at("app_location")) + R"(</td><td class="mono-cell">)" + SecurityUtils::escapeHTML(row.at("app_start_time")) + R"(</td><td>)" + badge + R"(</td></tr>)";
            }
        }
        html += R"(</table></div>)";
    }
    html += Layout::footer();
    return html;
}

std::string AdminView::renderStatistics(
    const std::vector<std::map<std::string,std::string>>& empStats,
    const std::vector<std::map<std::string,std::string>>& tripStats,
    const std::vector<std::map<std::string,std::string>>& statusStats,
    const std::vector<std::map<std::string,std::string>>& monthStats) {
    std::string html = Layout::adminHeader();
    html += R"(<div class="page-header fade-up"><h1>统计分析</h1><p>数据可视化</p></div>)";

    html += R"(<div class="chart-section fade-up d1"><h3><i data-lucide="users"></i>各部门员工数量</h3>)";
    for (auto& row : empStats)
        html += R"(<div class="bar-row"><div class="bar-label">)" + SecurityUtils::escapeHTML(row.at("dept_id")) + R"(</div><div class="bar-track"><div class="bar-fill" style="width: )" + std::to_string(std::stoi(row.at("c"))*20) + R"(%;"></div></div><div class="bar-value">)" + SecurityUtils::escapeHTML(row.at("c")) + R"(人</div></div>)";
    html += R"(</div>)";

    html += R"(<div class="chart-section fade-up d2"><h3><i data-lucide="bar-chart-2"></i>员工出差次数</h3>)";
    int mx = 1; for (auto& row : tripStats) { int c = std::stoi(row.at("c")); if (c > mx) mx = c; }
    for (auto& row : tripStats)
        html += R"(<div class="bar-row"><div class="bar-label">)" + SecurityUtils::escapeHTML(row.at("emp_id")) + R"(</div><div class="bar-track"><div class="bar-fill" style="width: )" + std::to_string((std::stoi(row.at("c"))*100)/mx) + R"(%;"></div></div><div class="bar-value">)" + SecurityUtils::escapeHTML(row.at("c")) + R"(次</div></div>)";
    html += R"(</div>)";

    // Pie chart
    html += R"(<div class="chart-section fade-up d3"><h3><i data-lucide="pie-chart"></i>任务状态分布</h3>
<div style="display: flex; gap: 30px; align-items: center; flex-wrap: wrap;">)";
    int total = 0; for (auto& row : statusStats) total += std::stoi(row.at("c"));
    int angle = 0, ci = 0;
    std::string cs;
    std::vector<std::string> clrs = {"#1677ff", "#fa8c16", "#52c41a"};
    for (auto& row : statusStats) {
        int pct = total > 0 ? (std::stoi(row.at("c")) * 100) / total : 0;
        int na = angle + (pct * 360) / 100;
        if (ci > 0) cs += ", ";
        cs += clrs[ci%3] + " " + std::to_string(angle) + "deg " + std::to_string(na) + "deg";
        angle = na; ci++;
    }
    html += R"(<div style="width: 160px; height: 160px; border-radius: 50%; background: conic-gradient()" + cs + R"(; flex-shrink: 0; display: flex; align-items: center; justify-content: center;">
<div style="width: 56px; height: 56px; border-radius: 50%; background: #fff; display: flex; flex-direction: column; align-items: center; justify-content: center; box-shadow: 0 2px 8px rgba(0,0,0,0.06);"><div style="font-weight: 800; font-size: 18px; color: #1e293b;">)" + std::to_string(total) + R"(</div><div style="font-size: 10px; color: #94a3b8; font-weight: 600;">总计</div></div>
</div>
<div class="pie-legend">)";
    ci = 0;
    for (auto& row : statusStats) {
        int pct = total > 0 ? (std::stoi(row.at("c")) * 100) / total : 0;
        html += R"(<div class="legend-item"><div class="legend-dot" style="background: )" + clrs[ci%3] + R"(;"></div><span class="legend-label">)" + SecurityUtils::escapeHTML(row.at("trip_status")) + R"(</span><span class="legend-value">)" + std::to_string(pct) + R"(%</span></div>)";
        ci++;
    }
    html += R"(</div></div></div>)";

    // Month chart
    html += R"(<div class="chart-section fade-up d3"><h3><i data-lucide="trending-up"></i>月度趋势</h3>
<div class="month-chart">)";
    int mmx = 1; for (auto& row : monthStats) { int c = std::stoi(row.at("c")); if (c > mmx) mmx = c; }
    for (auto& row : monthStats) {
        int h = mmx > 0 ? (std::stoi(row.at("c")) * 100) / mmx : 0;
        html += R"(<div class="month-col"><div class="month-bar-wrap"><div class="month-bar" style="height: )" + std::to_string(std::max(h, 5)) + R"(%;"><div class="month-bar-val">)" + SecurityUtils::escapeHTML(row.at("c")) + R"(</div></div></div><div class="month-bar-label">)" + SecurityUtils::escapeHTML(row.at("m")) + R"(</div></div>)";
    }
    html += R"(</div></div>)";
    html += Layout::footer();
    return html;
}
