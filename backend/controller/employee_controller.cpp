#include "employee_controller.h"
#include "../view/employee_view.h"
#include "../view/layout.h"

/* ============================================================
 * EmployeeController 实现
 *
 * 每个方法对应一个HTTP路由，职责：
 *   ① 解析请求参数
 *   ② 调用 Model 层（数据操作）
 *   ③ 调用 View 层（HTML 生成）
 *   ④ 设置 HTTP 响应
 * ============================================================ */

// ============================================================
// ① 工作台首页
// ============================================================
void EmployeeController::index(const httplib::Request& req, httplib::Response& res) {
    int deptCount = std::stoi(
        db.queryResult("SELECT COUNT(*) as c FROM department")[0]["c"]);
    int empCount = std::stoi(
        db.queryResult("SELECT COUNT(*) as c FROM employee")[0]["c"]);
    int tripCount = tripModel.getTripCount();
    int pendCount = tripModel.getPendingAppCount();

    std::string html = EmployeeView::renderIndex(
        deptCount, empCount, tripCount, pendCount);
    res.set_content(html, "text/html");
}

// ============================================================
// ② 个人信息
// ============================================================
void EmployeeController::profile(const httplib::Request& req, httplib::Response& res) {
    std::string empId = req.params.find("emp_id") != req.params.end()
        ? req.params.at("emp_id") : "";

    // 无工号 → 显示查询表单
    if (empId.empty()) {
        res.set_content(EmployeeView::renderProfileForm(), "text/html");
        return;
    }

    // 员工不存在 → 错误提示
    if (!empModel.exists(empId)) {
        res.set_content(EmployeeView::renderProfileNotFound(), "text/html");
        return;
    }

    // 查询员工档案 + 出差统计 + 部门名称
    EmployeeData emp = empModel.getById(empId);
    TripStats stats = empModel.getTripStats(empId);
    std::string deptName = empModel.getDeptName(emp.dept_id);

    // 查询最近5条出差记录
    auto allTrips = tripModel.getTripsByEmpId(empId);
    std::vector<TripData> recentTrips;
    for (size_t i = 0; i < allTrips.size() && i < 5; i++) {
        recentTrips.push_back(allTrips[i]);
    }

    std::string html = EmployeeView::renderProfile(
        emp, stats, deptName, recentTrips);
    res.set_content(html, "text/html");
}

// ============================================================
// ③ 修改联系方式
// ============================================================
void EmployeeController::updateProfile(const httplib::Request& req, httplib::Response& res) {
    auto params = parse_form_data(req.body);
    std::string empId = params["emp_id"];

    bool ok = empModel.updateContact(
        empId,
        params["emp_phone"],
        params["emp_email"],
        params["emp_address"]
    );

    if (ok) {
        res.set_content(EmployeeView::renderUpdateSuccess(empId), "text/html");
    } else {
        res.set_content(EmployeeView::renderUpdateFail(empId), "text/html");
    }
}

// ============================================================
// ④ 出差通知
// ============================================================
void EmployeeController::notifications(const httplib::Request& req, httplib::Response& res) {
    std::string empId = req.params.find("emp_id") != req.params.end()
        ? req.params.at("emp_id") : "";

    if (empId.empty()) {
        res.set_content(EmployeeView::renderNotifForm(), "text/html");
        return;
    }

    auto notifs = tripModel.getNotificationsByEmpId(empId);
    res.set_content(EmployeeView::renderNotifList(notifs), "text/html");
}

// ============================================================
// ⑤ 出差申请
// ============================================================
void EmployeeController::apply(const httplib::Request& req, httplib::Response& res) {
    int totalApps = tripModel.getTotalAppCount();
    int pendApps = tripModel.getPendingAppCount();
    res.set_content(
        EmployeeView::renderApplyForm(totalApps, pendApps), "text/html");
}

// ============================================================
// ⑥ 提交出差申请
// ============================================================
void EmployeeController::submitApply(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);

    bool ok = tripModel.submitApplication(
        p["emp_id"],
        p["app_location"],
        p["app_start_time"],
        p["app_end_time"],
        p["app_reason"]
    );

    if (ok) {
        res.set_content(EmployeeView::renderApplySuccess(p["emp_id"]), "text/html");
    } else {
        res.set_content(EmployeeView::renderApplyFail(), "text/html");
    }
}

// ============================================================
// ⑦ 出差任务确认
// ============================================================
void EmployeeController::taskConfirm(const httplib::Request& req, httplib::Response& res) {
    std::string empId = req.params.find("emp_id") != req.params.end()
        ? req.params.at("emp_id") : "";

    // 无工号 → 查询表单 + 平台概览
    if (empId.empty()) {
        int total = tripModel.getTripCount();
        int pend = tripModel.getPendingTripCount();
        res.set_content(
            EmployeeView::renderTaskQueryForm(total, pend), "text/html");
        return;
    }

    // 有工号 → 显示个人任务列表
    auto trips = tripModel.getTripsByEmpId(empId);
    res.set_content(
        EmployeeView::renderTaskList(trips, empId), "text/html");
}

// ============================================================
// ⑧ 确认任务
// ============================================================
void EmployeeController::confirmTask(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);

    if (tripModel.confirmTask(p["trip_id"])) {
        res.set_content(
            EmployeeView::renderTaskOpSuccess(p["emp_id"], "任务已确认"), "text/html");
    } else {
        res.set_content(EmployeeView::renderTaskOpFail(p["emp_id"]), "text/html");
    }
}

// ============================================================
// ⑨ 完成任务
// ============================================================
void EmployeeController::completeTask(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);

    if (tripModel.completeTask(p["trip_id"])) {
        res.set_content(
            EmployeeView::renderTaskOpSuccess(p["emp_id"], "任务已完成"), "text/html");
    } else {
        res.set_content(EmployeeView::renderTaskOpFail(p["emp_id"]), "text/html");
    }
}
