#include "employee_controller.h"
#include "../view/employee_view.h"
#include "../view/layout.h"
#include "../utils/security_utils.h"
#include "../utils/input_validator.h"
#include "../utils/logger.h"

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
    res.set_content(html, "text/html; charset=UTF-8");
}

// ============================================================
// ② 个人信息
// ============================================================
void EmployeeController::profile(const httplib::Request& req, httplib::Response& res) {
    std::string empId = req.params.find("emp_id") != req.params.end()
        ? req.params.at("emp_id") : "";

    // 无工号 → 显示查询表单
    if (empId.empty()) {
        res.set_content(EmployeeView::renderProfileForm(), "text/html; charset=UTF-8");
        return;
    }

    // 员工不存在 → 错误提示
    if (!empModel.exists(empId)) {
        res.set_content(EmployeeView::renderProfileNotFound(), "text/html; charset=UTF-8");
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
    res.set_content(html, "text/html; charset=UTF-8");
}

// ============================================================
// ③ 修改联系方式
// ============================================================
void EmployeeController::updateProfile(const httplib::Request& req, httplib::Response& res) {
    auto params = parse_form_data(req.body);
    std::string empId = params["emp_id"];

    if (!InputValidator::isValidEmpId(empId)) {
        res.set_content(EmployeeView::renderUpdateFail(empId), "text/html; charset=UTF-8");
        Logger::logWarning("联系方式修改失败: 工号格式不正确 - " + empId);
        return;
    }

    if (!params["emp_email"].empty() && !SecurityUtils::validateEmail(params["emp_email"])) {
        res.set_content(EmployeeView::renderUpdateFail(empId), "text/html; charset=UTF-8");
        Logger::logWarning("联系方式修改失败: 邮箱格式不正确 - " + empId);
        return;
    }

    if (!params["emp_phone"].empty() && !SecurityUtils::validatePhone(params["emp_phone"])) {
        res.set_content(EmployeeView::renderUpdateFail(empId), "text/html; charset=UTF-8");
        Logger::logWarning("联系方式修改失败: 手机号格式不正确 - " + empId);
        return;
    }

    bool ok = empModel.updateContact(
        SecurityUtils::escapeSQL(empId),
        SecurityUtils::escapeSQL(params["emp_phone"]),
        SecurityUtils::escapeSQL(params["emp_email"]),
        SecurityUtils::escapeSQL(params["emp_address"])
    );

    if (ok) {
        res.set_content(EmployeeView::renderUpdateSuccess(empId), "text/html; charset=UTF-8");
        Logger::logInfo("联系方式修改成功: " + empId);
    } else {
        std::string errorMsg = db.getLastError();
        res.set_content(EmployeeView::renderUpdateFail(empId), "text/html; charset=UTF-8");
        Logger::logError("联系方式修改失败: " + empId + ", 错误: " + errorMsg);
    }
}

// ============================================================
// ④ 出差通知
// ============================================================
void EmployeeController::notifications(const httplib::Request& req, httplib::Response& res) {
    std::string empId = req.params.find("emp_id") != req.params.end()
        ? req.params.at("emp_id") : "";

    if (empId.empty()) {
        res.set_content(EmployeeView::renderNotifForm(), "text/html; charset=UTF-8");
        return;
    }

    auto notifs = tripModel.getNotificationsByEmpId(empId);
    res.set_content(EmployeeView::renderNotifList(notifs), "text/html; charset=UTF-8");
}

// ============================================================
// ⑤ 出差申请
// ============================================================
void EmployeeController::apply(const httplib::Request& req, httplib::Response& res) {
    int totalApps = tripModel.getTotalAppCount();
    int pendApps = tripModel.getPendingAppCount();
    res.set_content(
        EmployeeView::renderApplyForm(totalApps, pendApps), "text/html; charset=UTF-8");
}

// ============================================================
// ⑥ 提交出差申请
// ============================================================
void EmployeeController::submitApply(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);
    
    std::string validationResult = InputValidator::validateTripApplication(
        p["emp_id"], p["app_location"], p["app_start_time"], p["app_end_time"], p["app_reason"]
    );
    
    if (!validationResult.empty()) {
        res.set_content(EmployeeView::renderApplyFail(validationResult), "text/html; charset=UTF-8");
        Logger::logWarning("出差申请验证失败: " + p["emp_id"] + ", " + validationResult);
        return;
    }

    bool ok = tripModel.submitApplication(
        SecurityUtils::escapeSQL(p["emp_id"]),
        SecurityUtils::escapeSQL(p["app_location"]),
        SecurityUtils::escapeSQL(p["app_start_time"]),
        SecurityUtils::escapeSQL(p["app_end_time"]),
        SecurityUtils::escapeSQL(p["app_reason"])
    );

    if (ok) {
        res.set_content(EmployeeView::renderApplySuccess(p["emp_id"]), "text/html; charset=UTF-8");
        Logger::logInfo("出差申请提交成功: " + p["emp_id"]);
    } else {
        std::string errorMsg = db.getLastError();
        res.set_content(EmployeeView::renderApplyFail(errorMsg), "text/html; charset=UTF-8");
        Logger::logError("出差申请提交失败: " + p["emp_id"] + ", 错误: " + errorMsg);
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
            EmployeeView::renderTaskQueryForm(total, pend), "text/html; charset=UTF-8");
        return;
    }

    // 有工号 → 显示个人任务列表
    auto trips = tripModel.getTripsByEmpId(empId);
    res.set_content(
        EmployeeView::renderTaskList(trips, empId), "text/html; charset=UTF-8");
}

// ============================================================
// ⑧ 确认任务
// ============================================================
void EmployeeController::confirmTask(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);
    
    std::string tripId = p["trip_id"];
    std::string empId = p["emp_id"];

    if (tripId.empty()) {
        res.set_content("{\"success\":false,\"message\":\"任务ID为空\"}", "application/json");
        Logger::logWarning("任务确认失败: 任务ID为空");
        return;
    }

    if (!InputValidator::isValidEmpId(empId)) {
        res.set_content("{\"success\":false,\"message\":\"工号格式不正确\"}", "application/json");
        Logger::logWarning("任务确认失败: 工号格式不正确 - " + empId);
        return;
    }

    if (tripModel.confirmTask(SecurityUtils::escapeSQL(tripId))) {
        res.set_content("{\"success\":true,\"message\":\"任务已确认\"}", "application/json");
        Logger::logInfo("任务确认成功: " + tripId + ", 员工: " + empId);
    } else {
        res.set_content("{\"success\":false,\"message\":\"操作失败\"}", "application/json");
        Logger::logError("任务确认失败: " + tripId + ", 员工: " + empId);
    }
}

// ============================================================
// ⑨ 完成任务
// ============================================================
void EmployeeController::completeTask(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);
    
    std::string tripId = p["trip_id"];
    std::string empId = p["emp_id"];

    if (tripId.empty()) {
        res.set_content("{\"success\":false,\"message\":\"任务ID为空\"}", "application/json");
        Logger::logWarning("任务完成失败: 任务ID为空");
        return;
    }

    if (!InputValidator::isValidEmpId(empId)) {
        res.set_content("{\"success\":false,\"message\":\"工号格式不正确\"}", "application/json");
        Logger::logWarning("任务完成失败: 工号格式不正确 - " + empId);
        return;
    }

    if (tripModel.completeTask(SecurityUtils::escapeSQL(tripId))) {
        res.set_content("{\"success\":true,\"message\":\"任务已完成\"}", "application/json");
        Logger::logInfo("任务完成成功: " + tripId + ", 员工: " + empId);
    } else {
        res.set_content("{\"success\":false,\"message\":\"操作失败\"}", "application/json");
        Logger::logError("任务完成失败: " + tripId + ", 员工: " + empId);
    }
}

// ============================================================
// ⑩ 标记通知已读
// ============================================================
void EmployeeController::markRead(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);
    std::string notifyId = p["notify_id"];

    if (notifyId.empty()) {
        res.set_content("{\"success\":false,\"message\":\"通知ID为空\"}", "application/json");
        return;
    }

    if (tripModel.markNotificationRead(SecurityUtils::escapeSQL(notifyId))) {
        res.set_content("{\"success\":true,\"message\":\"已标为已读\"}", "application/json");
        Logger::logInfo("通知标记已读: " + notifyId);
    } else {
        res.set_content("{\"success\":false,\"message\":\"操作失败\"}", "application/json");
        Logger::logError("通知标记已读失败: " + notifyId);
    }
}
