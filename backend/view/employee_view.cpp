#include "employee_view.h"
#include "layout.h"
#include "../utils/security_utils.h"
#include <sstream>

/* ==========================================================
 * ① 工作台首页
 * ========================================================== */
std::string EmployeeView::renderIndex(int deptCount, int empCount,
                                       int tripCount, int pendCount) {
    std::string html = Layout::employeeHeader();
    html += R"(
<div class="page-header fade-up">
<h1>员工工作台</h1>
<p>管理个人信息、查看通知、提交出差申请、确认出差任务</p>
</div>
<div class="stats-row fade-up d1">
<div class="stat-item"><div class="stat-icon blue"><i data-lucide="grid"></i></div><div class="stat-content"><div class="num">4</div><div class="lbl">功能模块</div></div></div>
<div class="stat-item"><div class="stat-icon green"><i data-lucide="building"></i></div><div class="stat-content"><div class="num">)" + std::to_string(deptCount) + R"(</div><div class="lbl">部门数量</div></div></div>
<div class="stat-item"><div class="stat-icon orange"><i data-lucide="users"></i></div><div class="stat-content"><div class="num">)" + std::to_string(empCount) + R"(</div><div class="lbl">员工数量</div></div></div>
<div class="stat-item"><div class="stat-icon red"><i data-lucide="clock"></i></div><div class="stat-content"><div class="num">)" + std::to_string(pendCount) + R"(</div><div class="lbl">待审批</div></div></div>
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
<div class="overview-item">
<div class="overview-num" style="color: #3b82f6;">)" + std::to_string(tripCount) + R"(</div>
<div class="overview-label">出差任务总数</div>
</div>
<div class="overview-item">
<div class="overview-num" style="color: #22c55e;">)" + std::to_string(empCount) + R"(</div>
<div class="overview-label">在职员工</div>
</div>
<div class="overview-item">
<div class="overview-num" style="color: #f59e0b;">)" + std::to_string(pendCount) + R"(</div>
<div class="overview-label">待审批申请</div>
</div>
</div>
</div>
)";
    html += Layout::footer();
    return html;
}

/* ==========================================================
 * ② 个人信息页
 * ========================================================== */
std::string EmployeeView::renderProfileForm() {
    std::string html = Layout::employeeHeader();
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
    html += Layout::footer();
    return html;
}

std::string EmployeeView::renderProfile(const EmployeeData& emp,
                                         const TripStats& stats,
                                         const std::string& deptName,
                                         const std::vector<TripData>& recentTrips) {
    std::string html = Layout::employeeHeader();
    html += R"(
<div class="page-header fade-up">
<h1>个人信息</h1>
</div>
<div class="stats-row fade-up d1">
<div class="stat-item"><div class="stat-icon blue"><i data-lucide="plane"></i></div><div class="stat-content"><div class="num">)" + std::to_string(stats.total) + R"(</div><div class="lbl">总出差</div></div></div>
<div class="stat-item"><div class="stat-icon orange"><i data-lucide="loader"></i></div><div class="stat-content"><div class="num">)" + std::to_string(stats.ongoing) + R"(</div><div class="lbl">进行中</div></div></div>
<div class="stat-item"><div class="stat-icon green"><i data-lucide="check-circle"></i></div><div class="stat-content"><div class="num">)" + std::to_string(stats.done) + R"(</div><div class="lbl">已完成</div></div></div>
</div>
<div class="profile-card fade-up d2">
<div class="profile-head">
<div class="profile-avatar">)" + SecurityUtils::escapeHTML(emp.emp_name.substr(0, 1)) + R"(</div>
<div><h2>)" + SecurityUtils::escapeHTML(emp.emp_name) + R"(</h2><div class="sub">)" + SecurityUtils::escapeHTML(emp.emp_position) + R"( · )" + SecurityUtils::escapeHTML(deptName) + R"(</div></div>
</div>
<div class="info-grid">
<div class="info-item"><label>工号</label><span class="mono">)" + SecurityUtils::escapeHTML(emp.emp_id) + R"(</span></div>
<div class="info-item"><label>姓名</label><span>)" + SecurityUtils::escapeHTML(emp.emp_name) + R"(</span></div>
<div class="info-item"><label>性别</label><span>)" + SecurityUtils::escapeHTML(emp.emp_gender) + R"(</span></div>
<div class="info-item"><label>部门</label><span>)" + SecurityUtils::escapeHTML(deptName) + R"(</span></div>
<div class="info-item"><label>职位</label><span>)" + SecurityUtils::escapeHTML(emp.emp_position) + R"(</span></div>
<div class="info-item"><label>身份证号</label><span class="mono">)" + SecurityUtils::escapeHTML(emp.emp_id_card) + R"(</span></div>
<div class="info-item"><label>薪资账号</label><span class="mono">)" + SecurityUtils::escapeHTML(emp.emp_salary_account) + R"(</span></div>
<div class="info-item"><label>公务卡号</label><span class="mono">)" + SecurityUtils::escapeHTML(emp.emp_business_card) + R"(</span></div>
</div>
</div>
<div class="split-row fade-up d3">
<div class="form-section" style="margin: 0;">
<h3>编辑联系方式</h3>
<form method="post" action="/employee/update_profile">
<input type="hidden" name="emp_id" value=")" + SecurityUtils::escapeHTML(emp.emp_id) + R"(">
<div class="form-group"><label>联系电话</label><input type="text" name="emp_phone" value=")" + SecurityUtils::escapeHTML(emp.emp_phone) + R"("></div>
<div class="form-group"><label>邮箱</label><input type="text" name="emp_email" value=")" + SecurityUtils::escapeHTML(emp.emp_email) + R"("></div>
<div class="form-group"><label>家庭住址</label><input type="text" name="emp_address" value=")" + SecurityUtils::escapeHTML(emp.emp_address) + R"("></div>
<button type="submit" class="btn btn-primary"><i data-lucide="save"></i> 保存</button>
</form>
</div>
<div class="card" style="margin: 0;">
<div class="card-header"><h3><i data-lucide="activity"></i>出差记录</h3></div>
)";
    if (recentTrips.empty()) {
        html += R"(<p style="color: #9ca3af; font-size: 13px;">暂无出差记录</p>)";
    } else {
        html += R"(<div class="activity-list">)";
        for (auto& t : recentTrips) {
            std::string c = t.trip_status == "已完成" ? "#52c41a"
                : (t.trip_status == "进行中" ? "#1677ff" : "#fa8c16");
            std::string tagC = t.trip_status == "已完成" ? "tag-success"
                : (t.trip_status == "进行中" ? "tag-info" : "tag-warning");
            html += R"(<div class="activity-item" style="border-left-color: )" + c + R"(;">
<div class="content"><div class="title">)" + SecurityUtils::escapeHTML(t.trip_location) + R"(</div><div class="time">)" + SecurityUtils::escapeHTML(t.trip_start_time) + R"( - )" + SecurityUtils::escapeHTML(t.trip_end_time) + R"(</div></div>
<span class="tag )" + tagC + R"(">)" + SecurityUtils::escapeHTML(t.trip_status) + R"(</span>
</div>)";
        }
        html += R"(</div>)";
    }
    html += R"(</div></div><a href="/employee/profile" class="btn btn-default">重新查询</a>)";
    html += Layout::footer();
    return html;
}

std::string EmployeeView::renderProfileNotFound() {
    std::string html = Layout::employeeHeader();
    html += R"(<div class="alert alert-error fade-up"><i data-lucide="alert-circle"></i> 员工不存在</div><a href="/employee/profile" class="btn btn-default">返回</a>)";
    html += Layout::footer();
    return html;
}

std::string EmployeeView::renderUpdateSuccess(const std::string& empId) {
    std::string html = Layout::employeeHeader();
    html += R"(<div class="alert alert-success fade-up"><i data-lucide="check-circle"></i> 信息修改成功</div><a href="/employee/profile?emp_id=)" + empId + R"(" class="btn btn-primary">返回</a>)";
    html += Layout::footer();
    return html;
}

std::string EmployeeView::renderUpdateFail(const std::string& empId) {
    std::string html = Layout::employeeHeader();
    html += R"(<div class="alert alert-error fade-up"><i data-lucide="alert-circle"></i> 修改失败</div><a href="/employee/profile?emp_id=)" + empId + R"(" class="btn btn-default">返回</a>)";
    html += Layout::footer();
    return html;
}

/* ==========================================================
 * ③ 出差通知页
 * ========================================================== */
std::string EmployeeView::renderNotifForm() {
    std::string html = Layout::employeeHeader();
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
    html += Layout::footer();
    return html;
}

std::string EmployeeView::renderNotifList(const std::vector<NotificationData>& notifs) {
    std::string html = Layout::employeeHeader();
    html += R"(<style>
.toast-n{position:fixed;top:20px;right:20px;z-index:9999;padding:14px 20px;border-radius:10px;font-size:14px;font-weight:500;box-shadow:0 8px 30px rgba(0,0,0,0.15);transform:translateX(120%);transition:transform 0.4s cubic-bezier(0.4,0,0.2,1);max-width:360px;display:flex;align-items:center;gap:10px}
.toast-n.show{transform:translateX(0)}
.toast-n.success{background:#f0fdf4;color:#166534;border:1px solid #bbf7d0}
.toast-n.error{background:#fef2f2;color:#991b1b;border:1px solid #fecaca}
.toast-n svg{width:20px;height:20px;flex-shrink:0}
</style>
<div id="toast-n" class="toast-n"></div>
<script>
function notifToast(msg, type){
    var t=document.getElementById('toast-n');t.className='toast-n '+type;
    t.innerHTML=(type==='success'?'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M22 11.08V12a10 10 0 1 1-5.93-9.14"/><polyline points="22 4 12 14.01 9 11.01"/></svg>':'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><circle cx="12" cy="12" r="10"/><line x1="15" y1="9" x2="9" y2="15"/><line x1="9" y1="9" x2="15" y2="15"/></svg>')+msg;
    t.classList.add('show');setTimeout(function(){t.classList.remove('show')},2500);
}
function markRead(notifyId, btn){
    btn.disabled=true;var x=new XMLHttpRequest();
    x.open('POST','/employee/mark_read',true);x.setRequestHeader('Content-Type','application/x-www-form-urlencoded');
    x.onload=function(){if(x.status===200){var r=JSON.parse(x.responseText);if(r.success){notifToast(r.message,'success');btn.innerHTML='<span class=\"tag tag-success\">已读</span>'}else{notifToast(r.message,'error');btn.disabled=false}}else{notifToast('网络错误','error');btn.disabled=false}};
    x.onerror=function(){notifToast('网络错误','error');btn.disabled=false};
    x.send('notify_id='+encodeURIComponent(notifyId));
}
</script>)";
    html += R"(<div class="page-header fade-up"><h1>出差通知</h1></div>)";

    if (notifs.empty()) {
        html += R"(<div class="empty fade-up d1"><svg xmlns="http://www.w3.org/2000/svg" width="40" height="40" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M22 12h-6l-2 3H10l-2-3H2"></path><path d="M5.45 5.11L2 12v6a2 2 0 0 0 2 2h16a2 2 0 0 0 2-2v-6l-3.45-6.89A2 2 0 0 0 16.76 4H7.24a2 2 0 0 0-1.79 1.11z"></path></svg><h4>暂无通知</h4><p>没有与您相关的出差通知</p></div>)";
    } else {
        int unread = 0;
        for (auto& n : notifs) if (n.notify_read_status == "0") unread++;

        html += R"(<div class="stats-row fade-up d1">
<div class="stat-item"><div class="stat-icon blue"><i data-lucide="bell"></i></div><div class="stat-content"><div class="num">)" + std::to_string(notifs.size()) + R"(</div><div class="lbl">总通知</div></div></div>
<div class="stat-item"><div class="stat-icon orange"><i data-lucide="circle"></i></div><div class="stat-content"><div class="num">)" + std::to_string(unread) + R"(</div><div class="lbl">未读</div></div></div>
<div class="stat-item"><div class="stat-icon green"><i data-lucide="check"></i></div><div class="stat-content"><div class="num">)" + std::to_string((int)notifs.size() - unread) + R"(</div><div class="lbl">已读</div></div></div>
</div>
<div class="table-wrap fade-up d2"><table><tr><th>出差地点</th><th>时间</th><th>通知内容</th><th>发送时间</th><th>状态</th><th>操作</th></tr>)";
        for (auto& row : notifs) {
            std::string b = (row.notify_read_status == "1")
                ? R"(<span class="tag tag-success">已读</span>)"
                : R"(<span class="tag tag-warning">未读</span>)";
            std::string nid = SecurityUtils::escapeHTML(row.notify_id);
            std::string action = (row.notify_read_status == "0")
                ? "<button class=\"btn btn-default btn-sm\" onclick=\"markRead('" + nid + "',this)\">标为已读</button>"
                : "";
            html += R"(<tr><td>)" + SecurityUtils::escapeHTML(row.trip_location) + R"(</td><td class="mono-cell">)" + SecurityUtils::escapeHTML(row.trip_start_time) + R"(</td><td class="text-cell">)" + SecurityUtils::escapeHTML(row.notify_content) + R"(</td><td class="mono-cell">)" + SecurityUtils::escapeHTML(row.notify_send_time) + R"(</td><td>)" + b + R"(</td><td class="actions">)" + action + R"(</td></tr>)";
        }
        html += R"(</table></div>)";
    }
    html += R"(<a href="/employee/notifications" class="btn btn-default"><i data-lucide="search"></i> 重新查询</a>)";
    html += Layout::footer();
    return html;
}

/* ==========================================================
 * ④ 出差申请页
 * ========================================================== */
std::string EmployeeView::renderApplyForm(int totalApps, int pendingApps) {
    std::string html = Layout::employeeHeader();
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
<div style="padding: 14px; background: linear-gradient(135deg, #eff6ff, #dbeafe); border-radius: 8px; text-align: center;"><div style="font-size: 22px; font-weight: 800; color: #3b82f6;">)" + std::to_string(totalApps) + R"(</div><div style="font-size: 12px; color: #64748b; margin-top: 2px;">总申请数</div></div>
<div style="padding: 14px; background: linear-gradient(135deg, #fffbeb, #fef3c7); border-radius: 8px; text-align: center;"><div style="font-size: 22px; font-weight: 800; color: #f59e0b;">)" + std::to_string(pendingApps) + R"(</div><div style="font-size: 12px; color: #64748b; margin-top: 2px;">待审批</div></div>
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
    html += Layout::footer();
    return html;
}

std::string EmployeeView::renderApplySuccess(const std::string& empId) {
    std::string html = Layout::employeeHeader();
    html += R"(<div class="alert alert-success fade-up"><i data-lucide="check-circle"></i> 申请已提交，等候审批</div><a href="/employee/apply" class="btn btn-primary">继续申请</a> <a href="/employee/task_confirm?emp_id=)" + empId + R"(" class="btn btn-default">查看任务</a>)";
    html += Layout::footer();
    return html;
}

std::string EmployeeView::renderApplyFail(const std::string& message) {
    std::string html = Layout::employeeHeader();
    std::string msg = message.empty() ? "提交失败" : SecurityUtils::escapeHTML(message);
    html += R"(<div class="alert alert-error fade-up"><i data-lucide="alert-circle"></i> )" + msg + R"(</div><a href="/employee/apply" class="btn btn-default">返回</a>)";
    html += Layout::footer();
    return html;
}

/* ==========================================================
 * ⑤ 任务确认页
 * ========================================================== */
std::string EmployeeView::renderTaskQueryForm(int totalTrips, int pendingTrips) {
    std::string html = Layout::employeeHeader();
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
<div style="padding: 16px; background: linear-gradient(135deg, #eff6ff, #dbeafe); border-radius: 8px; text-align: center;"><div style="font-size: 22px; font-weight: 800; color: #3b82f6;">)" + std::to_string(totalTrips) + R"(</div><div style="font-size: 12px; color: #64748b; margin-top: 2px;">总任务</div></div>
<div style="padding: 16px; background: linear-gradient(135deg, #fffbeb, #fef3c7); border-radius: 8px; text-align: center;"><div style="font-size: 22px; font-weight: 800; color: #f59e0b;">)" + std::to_string(pendingTrips) + R"(</div><div style="font-size: 12px; color: #64748b; margin-top: 2px;">待确认</div></div>
</div>
<div class="activity-list" style="margin-top: 14px;">
<div class="activity-item" style="border-left-color: #f59e0b;"><div class="content"><div class="title">待确认</div></div><span class="tag tag-warning">需确认</span></div>
<div class="activity-item" style="border-left-color: #3b82f6;"><div class="content"><div class="title">进行中</div></div><span class="tag tag-info">执行中</span></div>
<div class="activity-item" style="border-left-color: #22c55e;"><div class="content"><div class="title">已完成</div></div><span class="tag tag-success">已结束</span></div>
</div>
</div>
</div>
)";
    html += Layout::footer();
    return html;
}

std::string EmployeeView::renderTaskList(const std::vector<TripData>& trips,
                                          const std::string& empId) {
    std::string html = Layout::employeeHeader();
    html += R"(<style>
.toast{position:fixed;top:20px;right:20px;z-index:9999;padding:14px 20px;border-radius:10px;font-size:14px;font-weight:500;box-shadow:0 8px 30px rgba(0,0,0,0.15);transform:translateX(120%);transition:transform 0.4s cubic-bezier(0.4,0,0.2,1);max-width:360px;display:flex;align-items:center;gap:10px}
.toast.show{transform:translateX(0)}
.toast-success{background:#f0fdf4;color:#166534;border:1px solid #bbf7d0}
.toast-error{background:#fef2f2;color:#991b1b;border:1px solid #fecaca}
.toast svg{width:20px;height:20px;flex-shrink:0}
</style>
<div id="toast" class="toast"></div>
<script>
function showToast(msg, type){
    var t=document.getElementById('toast');t.className='toast toast-'+type;t.innerHTML=(type==='success'?'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M22 11.08V12a10 10 0 1 1-5.93-9.14"/><polyline points="22 4 12 14.01 9 11.01"/></svg>':'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><circle cx="12" cy="12" r="10"/><line x1="15" y1="9" x2="9" y2="15"/><line x1="9" y1="9" x2="15" y2="15"/></svg>')+msg;t.classList.add('show');setTimeout(function(){t.classList.remove('show')},2500);
}
function doOp(url, tripId, empId, btn){
    btn.disabled=true;var x=new XMLHttpRequest();
    x.open('POST',url,true);x.setRequestHeader('Content-Type','application/x-www-form-urlencoded');
    x.onload=function(){if(x.status===200){var r=JSON.parse(x.responseText);if(r.success){showToast(r.message,'success');btn.closest('td').previousElementSibling.innerHTML=btn.closest('td').innerHTML='';btn.closest('td').innerHTML='<span class="tag tag-success">已完成</span>'}else{showToast(r.message,'error');btn.disabled=false}}else{showToast('网络错误','error');btn.disabled=false}};
    x.onerror=function(){showToast('网络错误','error');btn.disabled=false};
    x.send('trip_id='+encodeURIComponent(tripId)+'&emp_id='+encodeURIComponent(empId));
}
</script>)";
    html += R"(<div class="page-header fade-up"><h1>出差任务确认</h1></div>)";

    if (trips.empty()) {
        html += R"(<div class="empty fade-up d1"><svg xmlns="http://www.w3.org/2000/svg" width="40" height="40" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M22 12h-6l-2 3H10l-2-3H2"></path></svg><h4>暂无任务</h4><p>没有与您相关的出差任务</p></div>)";
    } else {
        int pe = 0, og = 0, dn = 0;
        for (auto& r : trips) {
            if (r.trip_status == "待确认") pe++;
            else if (r.trip_status == "进行中") og++;
            else dn++;
        }
        html += R"(<div class="stats-row fade-up d1">
<div class="stat-item"><div class="stat-icon orange"><i data-lucide="clock"></i></div><div class="stat-content"><div class="num">)" + std::to_string(pe) + R"(</div><div class="lbl">待确认</div></div></div>
<div class="stat-item"><div class="stat-icon blue"><i data-lucide="loader"></i></div><div class="stat-content"><div class="num">)" + std::to_string(og) + R"(</div><div class="lbl">进行中</div></div></div>
<div class="stat-item"><div class="stat-icon green"><i data-lucide="check-circle"></i></div><div class="stat-content"><div class="num">)" + std::to_string(dn) + R"(</div><div class="lbl">已完成</div></div></div>
</div>
<div class="table-wrap fade-up d2"><table><tr><th>编号</th><th>地点</th><th>开始时间</th><th>结束时间</th><th>描述</th><th>状态</th><th>操作</th></tr>)";
        for (auto& row : trips) {
            std::string badge;
            if (row.trip_status == "待确认") badge = R"(<span class="tag tag-warning">待确认</span>)";
            else if (row.trip_status == "进行中") badge = R"(<span class="tag tag-info">进行中</span>)";
            else badge = R"(<span class="tag tag-success">已完成</span>)";

            std::string actions;
            std::string tid = SecurityUtils::escapeHTML(row.trip_id);
            std::string eid = SecurityUtils::escapeHTML(empId);
            if (row.trip_status == "待确认")
                actions = "<button class=\"btn btn-success btn-sm\" onclick=\"doOp('/employee/confirm_task','" + tid + "','" + eid + "',this)\"><i data-lucide=\"check\"></i>确认</button>";
            else if (row.trip_status == "进行中")
                actions = "<button class=\"btn btn-primary btn-sm\" onclick=\"doOp('/employee/complete_task','" + tid + "','" + eid + "',this)\"><i data-lucide=\"check-circle\"></i>完成</button>";

            html += R"(<tr><td class="mono-cell">)" + tid + R"(</td><td>)" + SecurityUtils::escapeHTML(row.trip_location) + R"(</td><td class="mono-cell">)" + SecurityUtils::escapeHTML(row.trip_start_time) + R"(</td><td class="mono-cell">)" + SecurityUtils::escapeHTML(row.trip_end_time) + R"(</td><td class="text-cell">)" + SecurityUtils::escapeHTML(row.trip_description) + R"(</td><td>)" + badge + R"(</td><td class="actions">)" + actions + R"(</td></tr>)";
        }
        html += R"(</table></div>)";
    }
    html += R"(<a href="/employee/task_confirm" class="btn btn-default"><i data-lucide="search"></i> 重新查询</a>)";
    html += Layout::footer();
    return html;
}

std::string EmployeeView::renderTaskOpSuccess(const std::string& empId,
                                               const std::string& msg) {
    std::string html = Layout::employeeHeader();
    html += R"(<div class="alert alert-success fade-up"><i data-lucide="check-circle"></i> )" + msg + R"(</div><a href="/employee/task_confirm?emp_id=)" + empId + R"(" class="btn btn-primary">返回</a>)";
    html += Layout::footer();
    return html;
}

std::string EmployeeView::renderTaskOpFail(const std::string& empId) {
    std::string html = Layout::employeeHeader();
    html += R"(<div class="alert alert-error fade-up"><i data-lucide="alert-circle"></i> 操作失败</div><a href="/employee/task_confirm?emp_id=)" + empId + R"(" class="btn btn-default">返回</a>)";
    html += Layout::footer();
    return html;
}
