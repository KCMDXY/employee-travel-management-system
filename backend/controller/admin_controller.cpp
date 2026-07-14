#include "admin_controller.h"
#include "../view/admin_view.h"
#include "../utils/security_utils.h"
#include "../utils/input_validator.h"
#include "../utils/logger.h"
#include <sstream>

void AdminController::index(const httplib::Request& req, httplib::Response& res) {
    int deptCount = std::stoi(db.queryResult("SELECT COUNT(*) as c FROM department")[0]["c"]);
    int empCount = std::stoi(db.queryResult("SELECT COUNT(*) as c FROM employee")[0]["c"]);
    int pendCount = tripModel.getPendingAppCount();
    int tripCount = tripModel.getTripCount();
    res.set_content(AdminView::renderIndex(deptCount, empCount, pendCount, tripCount), "text/html; charset=UTF-8");
}

void AdminController::employeeList(const httplib::Request& req, httplib::Response& res) {
    auto emps = empModel.getAll();
    res.set_content(AdminView::renderEmployeeList(emps), "text/html; charset=UTF-8");
}

void AdminController::addEmployee(const httplib::Request& req, httplib::Response& res) {
    auto depts = db.queryResult("SELECT dept_id, dept_name FROM department");
    std::vector<std::pair<std::string,std::string>> deptList;
    for (auto& d : depts) deptList.push_back({d["dept_id"], d["dept_name"]});
    res.set_content(AdminView::renderAddEmployee(deptList), "text/html; charset=UTF-8");
}

void AdminController::saveEmployee(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);
    
    EmployeeData emp;
    emp.emp_id = p["emp_id"]; emp.emp_name = p["emp_name"];
    emp.emp_gender = p["emp_gender"]; emp.dept_id = p["dept_id"];
    emp.emp_position = p["emp_position"]; emp.emp_id_card = p["emp_id_card"];
    emp.emp_salary_account = p["emp_salary_account"];
    emp.emp_business_card = p["emp_business_card"];
    emp.emp_phone = p["emp_phone"]; emp.emp_address = p["emp_address"];
    emp.emp_email = p["emp_email"];
    
    std::string validationResult = InputValidator::validateEmployee(emp);
    if (!validationResult.empty()) {
        res.set_content(AdminView::renderError(validationResult, "/admin/add_employee"), "text/html; charset=UTF-8");
        Logger::logWarning("员工数据验证失败: " + validationResult + ", 工号: " + emp.emp_id);
        return;
    }

    if (empModel.add(emp)) {
        res.set_content(AdminView::renderSuccess("员工添加成功", "/admin/employee"), "text/html; charset=UTF-8");
        Logger::logInfo("员工添加成功: " + emp.emp_id);
    } else {
        std::string errorMsg = "添加失败: " + db.getLastError();
        res.set_content(AdminView::renderError(errorMsg, "/admin/add_employee"), "text/html; charset=UTF-8");
        Logger::logError("员工添加失败: " + emp.emp_id + ", 错误: " + db.getLastError());
    }
}

void AdminController::editEmployee(const httplib::Request& req, httplib::Response& res) {
    std::string empId = req.params.find("emp_id") != req.params.end() ? req.params.at("emp_id") : "";
    EmployeeData emp = empModel.getById(empId);
    if (emp.emp_id.empty()) {
        res.set_content(AdminView::renderError("员工不存在", "/admin/employee"), "text/html; charset=UTF-8");
        return;
    }
    std::string deptName = empModel.getDeptName(emp.dept_id);
    auto depts = db.queryResult("SELECT dept_id, dept_name FROM department");
    std::vector<std::pair<std::string,std::string>> deptList;
    for (auto& d : depts) deptList.push_back({d["dept_id"], d["dept_name"]});
    auto tripC = db.queryResult("SELECT COUNT(*) as c FROM business_trip WHERE emp_id = '" + empId + "'");
    int tripCount = tripC.empty() ? 0 : std::stoi(tripC[0]["c"]);
    res.set_content(AdminView::renderEditEmployee(emp, deptName, deptList, tripCount), "text/html; charset=UTF-8");
}

void AdminController::updateEmployee(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);
    EmployeeData emp;
    emp.emp_id = p["emp_id"]; emp.emp_name = p["emp_name"];
    emp.emp_gender = p["emp_gender"]; emp.dept_id = p["dept_id"];
    emp.emp_position = p["emp_position"]; emp.emp_id_card = p["emp_id_card"];
    emp.emp_salary_account = p["emp_salary_account"];
    emp.emp_business_card = p["emp_business_card"];
    emp.emp_phone = p["emp_phone"]; emp.emp_address = p["emp_address"];
    emp.emp_email = p["emp_email"];
    
    std::string validationResult = InputValidator::validateEmployee(emp);
    if (!validationResult.empty()) {
        res.set_content(AdminView::renderError(validationResult, "/admin/employee"), "text/html; charset=UTF-8");
        Logger::logWarning("员工数据验证失败: " + validationResult + ", 工号: " + emp.emp_id);
        return;
    }

    if (empModel.update(emp)) {
        res.set_content(AdminView::renderSuccess("员工信息已更新", "/admin/employee"), "text/html; charset=UTF-8");
        Logger::logInfo("员工信息更新成功: " + emp.emp_id);
    } else {
        std::string errorMsg = "更新失败: " + db.getLastError();
        res.set_content(AdminView::renderError(errorMsg, "/admin/employee"), "text/html; charset=UTF-8");
        Logger::logError("员工信息更新失败: " + emp.emp_id + ", 错误: " + db.getLastError());
    }
}

void AdminController::deleteEmployee(const httplib::Request& req, httplib::Response& res) {
    std::string empId = req.params.find("emp_id") != req.params.end() ? req.params.at("emp_id") : "";
    if (empModel.remove(empId))
        res.set_content(AdminView::renderSuccess("员工已删除", "/admin/employee"), "text/html; charset=UTF-8");
    else
        res.set_content(AdminView::renderError("删除失败", "/admin/employee"), "text/html; charset=UTF-8");
}

void AdminController::departmentList(const httplib::Request& req, httplib::Response& res) {
    auto result = db.queryResult(
        "SELECT d.*, e.emp_name FROM department d "
        "LEFT JOIN employee e ON d.dept_manager = e.emp_id");
    res.set_content(AdminView::renderDepartmentList(result), "text/html; charset=UTF-8");
}

void AdminController::addDepartment(const httplib::Request& req, httplib::Response& res) {
    auto emps = db.queryResult("SELECT emp_id, emp_name FROM employee");
    std::vector<std::pair<std::string,std::string>> empList;
    for (auto& e : emps) empList.push_back({e["emp_id"], e["emp_name"]});
    res.set_content(AdminView::renderAddDepartment(empList), "text/html; charset=UTF-8");
}

void AdminController::saveDepartment(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);
    
    std::string validationResult = InputValidator::validateDepartment(p["dept_id"], p["dept_name"], p["dept_manager"]);
    if (!validationResult.empty()) {
        res.set_content(AdminView::renderError(validationResult, "/admin/add_department"), "text/html; charset=UTF-8");
        Logger::logWarning("部门数据验证失败: " + validationResult + ", 部门编号: " + p["dept_id"]);
        return;
    }
    
    std::string sql = "INSERT INTO department (dept_id, dept_name, dept_manager) VALUES ('"
        + SecurityUtils::escapeSQL(p["dept_id"]) + "', '" + SecurityUtils::escapeSQL(p["dept_name"]) 
        + "', '" + SecurityUtils::escapeSQL(p["dept_manager"]) + "')";
    
    if (db.execute(sql)) {
        res.set_content(AdminView::renderSuccess("部门添加成功", "/admin/department"), "text/html; charset=UTF-8");
        Logger::logInfo("部门添加成功: " + p["dept_id"]);
    } else {
        std::string errorMsg = "添加失败: " + db.getLastError();
        res.set_content(AdminView::renderError(errorMsg, "/admin/add_department"), "text/html; charset=UTF-8");
        Logger::logError("部门添加失败: " + p["dept_id"] + ", 错误: " + db.getLastError());
    }
}

void AdminController::editDepartment(const httplib::Request& req, httplib::Response& res) {
    std::string deptId = req.params.find("dept_id") != req.params.end() ? req.params.at("dept_id") : "";
    auto r = db.queryResult("SELECT * FROM department WHERE dept_id = '" + deptId + "'");
    if (r.empty()) { res.set_content(AdminView::renderError("部门不存在", "/admin/department"), "text/html; charset=UTF-8"); return; }
    auto emps = db.queryResult("SELECT emp_id, emp_name FROM employee");
    std::vector<std::pair<std::string,std::string>> empList;
    for (auto& e : emps) empList.push_back({e["emp_id"], e["emp_name"]});
    res.set_content(AdminView::renderEditDepartment(r[0], empList), "text/html; charset=UTF-8");
}

void AdminController::updateDepartment(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);
    
    std::string validationResult = InputValidator::validateDepartment(p["dept_id"], p["dept_name"], p["dept_manager"]);
    if (!validationResult.empty()) {
        res.set_content(AdminView::renderError(validationResult, "/admin/department"), "text/html; charset=UTF-8");
        Logger::logWarning("部门数据验证失败: " + validationResult + ", 部门编号: " + p["dept_id"]);
        return;
    }
    
    std::string sql = "UPDATE department SET dept_name = '" + SecurityUtils::escapeSQL(p["dept_name"])
        + "', dept_manager = '" + SecurityUtils::escapeSQL(p["dept_manager"])
        + "' WHERE dept_id = '" + SecurityUtils::escapeSQL(p["dept_id"]) + "'";
    
    if (db.execute(sql)) {
        res.set_content(AdminView::renderSuccess("部门已更新", "/admin/department"), "text/html; charset=UTF-8");
        Logger::logInfo("部门更新成功: " + p["dept_id"]);
    } else {
        std::string errorMsg = "更新失败: " + db.getLastError();
        res.set_content(AdminView::renderError(errorMsg, "/admin/department"), "text/html; charset=UTF-8");
        Logger::logError("部门更新失败: " + p["dept_id"] + ", 错误: " + db.getLastError());
    }
}

void AdminController::deleteDepartment(const httplib::Request& req, httplib::Response& res) {
    std::string deptId = req.params.find("dept_id") != req.params.end() ? req.params.at("dept_id") : "";
    if (db.execute("DELETE FROM department WHERE dept_id = '" + deptId + "'"))
        res.set_content(AdminView::renderSuccess("部门已删除", "/admin/department"), "text/html; charset=UTF-8");
    else
        res.set_content(AdminView::renderError("删除失败", "/admin/department"), "text/html; charset=UTF-8");
}

void AdminController::applicationList(const httplib::Request& req, httplib::Response& res) {
    auto apps = tripModel.getAllApplications();
    res.set_content(AdminView::renderAppList(apps), "text/html; charset=UTF-8");
}

void AdminController::approveApplication(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);
    std::string status = (p["action"] == "approve") ? "已批准" : "已驳回";
    if (tripModel.approveApplication(p["app_id"], status))
        res.set_content(AdminView::renderSuccess("审批完成", "/admin/application"), "text/html; charset=UTF-8");
    else
        res.set_content(AdminView::renderError("审批失败", "/admin/application"), "text/html; charset=UTF-8");
}

void AdminController::tripList(const httplib::Request& req, httplib::Response& res) {
    auto trips = tripModel.getAllTrips();
    res.set_content(AdminView::renderTripList(trips), "text/html; charset=UTF-8");
}

void AdminController::addTrip(const httplib::Request& req, httplib::Response& res) {
    auto emps = db.queryResult("SELECT emp_id, emp_name FROM employee");
    std::vector<std::pair<std::string,std::string>> empList;
    for (auto& e : emps) empList.push_back({e["emp_id"], e["emp_name"]});
    res.set_content(AdminView::renderAddTrip(empList), "text/html; charset=UTF-8");
}

void AdminController::saveTrip(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);
    
    std::string validationResult = InputValidator::validateTripTask(p["emp_id"], p["trip_location"],
                                                                     p["trip_start_time"], p["trip_end_time"], p["trip_description"]);
    if (!validationResult.empty()) {
        res.set_content(AdminView::renderError(validationResult, "/admin/add_trip"), "text/html; charset=UTF-8");
        Logger::logWarning("出差任务验证失败: " + validationResult + ", 员工: " + p["emp_id"]);
        return;
    }
    
    std::string tripId = "TRIP_" + p["trip_start_time"].substr(0, 4)
        + p["trip_start_time"].substr(5, 2)
        + p["trip_start_time"].substr(8, 2) + "_" + p["emp_id"];
    TripData trip;
    trip.trip_id = tripId; trip.emp_id = p["emp_id"];
    trip.trip_location = p["trip_location"];
    trip.trip_start_time = p["trip_start_time"];
    trip.trip_end_time = p["trip_end_time"];
    trip.trip_description = p["trip_description"];
    
    if (tripModel.addTrip(trip)) {
        res.set_content(AdminView::renderSuccess("任务添加成功", "/admin/trip"), "text/html; charset=UTF-8");
        Logger::logInfo("出差任务添加成功: " + tripId);
    } else {
        std::string errorMsg = "添加失败: " + db.getLastError();
        res.set_content(AdminView::renderError(errorMsg, "/admin/add_trip"), "text/html; charset=UTF-8");
        Logger::logError("出差任务添加失败: " + tripId + ", 错误: " + db.getLastError());
    }
}

void AdminController::editTrip(const httplib::Request& req, httplib::Response& res) {
    std::string tripId = req.params.find("trip_id") != req.params.end() ? req.params.at("trip_id") : "";
    TripData trip = tripModel.getTripById(tripId);
    if (trip.trip_id.empty()) {
        res.set_content(AdminView::renderError("任务不存在", "/admin/trip"), "text/html; charset=UTF-8");
        return;
    }
    res.set_content(AdminView::renderEditTrip(trip), "text/html; charset=UTF-8");
}

void AdminController::updateTrip(const httplib::Request& req, httplib::Response& res) {
    auto p = parse_form_data(req.body);
    TripData trip;
    trip.trip_id = p["trip_id"]; trip.emp_id = p["emp_id"];
    trip.trip_location = p["trip_location"];
    trip.trip_start_time = p["trip_start_time"];
    trip.trip_end_time = p["trip_end_time"];
    trip.trip_description = p["trip_description"];
    trip.trip_status = p["trip_status"];
    if (tripModel.updateTrip(trip))
        res.set_content(AdminView::renderSuccess("任务已更新", "/admin/trip"), "text/html; charset=UTF-8");
    else
        res.set_content(AdminView::renderError("更新失败", "/admin/trip"), "text/html; charset=UTF-8");
}

void AdminController::importPage(const httplib::Request& req, httplib::Response& res) {
    res.set_content(AdminView::renderImport(), "text/html; charset=UTF-8");
}

void AdminController::importPost(const httplib::Request& req, httplib::Response& res) {
    std::string content;
    auto ct = req.headers.find("Content-Type");
    if (ct != req.headers.end() && ct->second.find("text/plain") != std::string::npos) {
        content = req.body;
    } else {
        auto params = parse_form_data(req.body);
        content = params["csv_data"];
    }
    
    if (content.size() > 10 * 1024 * 1024) {
        res.set_content(AdminView::renderError("文件大小超过限制（最大10MB）", "/admin/import"), "text/html; charset=UTF-8");
        Logger::logWarning("CSV导入文件过大: " + std::to_string(content.size()) + " bytes");
        return;
    }
    
    if (content.empty()) {
        res.set_content(AdminView::renderError("请输入数据", "/admin/import"), "text/html; charset=UTF-8");
        return;
    }
    
    for (unsigned char c : content) {
        if (c < 0x20 && c != '\r' && c != '\n' && c != '\t') {
            res.set_content(AdminView::renderError("文件包含非法字符", "/admin/import"), "text/html; charset=UTF-8");
            Logger::logWarning("CSV导入文件包含非法字符");
            return;
        }
    }
    
    while (!content.empty() && (content.back() == '\r' || content.back() == '\n'))
        content.pop_back();
    
    int s = 0, f = 0;
    std::stringstream ss(content);
    std::string line;
    
    while (std::getline(ss, line)) {
        if (line.empty()) continue;
        if (line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        
        std::stringstream ls(line);
        std::vector<std::string> fd;
        std::string fl;
        while (std::getline(ls, fl, ',')) {
            if (!fl.empty() && (fl.back() == '\r' || fl.back() == ' ')) fl.pop_back();
            if (!fl.empty() && fl.front()=='"' && fl.back()=='"')
                fl = fl.substr(1, fl.size()-2);
            
            if (!fl.empty() && (fl.front() == '=' || fl.front() == '+' || 
                                fl.front() == '-' || fl.front() == '@' || fl.front() == '\t' || fl.front() == '\r')) {
                fl = "'" + fl;
            }
            
            fd.push_back(fl);
        }
        
        std::string validationResult = InputValidator::validateCSVRow(fd);
        if (!validationResult.empty()) {
            f++;
            Logger::logWarning("CSV行验证失败: " + validationResult);
            continue;
        }
        
        if (fd.size() >= 8) {
            std::string v1=SecurityUtils::escapeSQL(fd[0]), 
                        v2=SecurityUtils::escapeSQL(fd[1]),
                        v3=SecurityUtils::escapeSQL(fd[2]),
                        v4=SecurityUtils::escapeSQL(fd[3]),
                        v5=SecurityUtils::escapeSQL(fd[4]),
                        v6=fd.size()>5 ? SecurityUtils::escapeSQL(fd[5]) : "",
                        v7=fd.size()>6 ? SecurityUtils::escapeSQL(fd[6]) : "",
                        v8=fd.size()>7 ? SecurityUtils::escapeSQL(fd[7]) : "",
                        v9=fd.size()>8 ? SecurityUtils::escapeSQL(fd[8]) : "",
                        v10=fd.size()>9 ? SecurityUtils::escapeSQL(fd[9]) : "";
            
            std::string sql = "INSERT INTO employee (emp_id, emp_name, emp_gender, dept_id, emp_position, emp_id_card, emp_salary_account, emp_business_card, emp_phone, emp_email) VALUES ('"+v1+"','"+v2+"','"+v3+"','"+v4+"','"+v5+"','"+v6+"','"+v7+"','"+v8+"','"+v9+"','"+v10+"') ON DUPLICATE KEY UPDATE emp_name='"+v2+"', emp_gender='"+v3+"', dept_id='"+v4+"', emp_position='"+v5+"'";
            
            if (db.execute(sql)) {
                s++;
                Logger::logInfo("CSV导入成功: " + v1);
            } else {
                f++;
                Logger::logError("CSV导入失败: " + v1 + ", 错误: " + db.getLastError());
            }
        } else {
            f++;
            Logger::logWarning("CSV导入字段数量不足: " + std::to_string(fd.size()) + " < 8");
        }
    }
    
    res.set_content(AdminView::renderImportResult(s, f), "text/html; charset=UTF-8");
    Logger::logInfo("CSV导入完成: 成功" + std::to_string(s) + "条, 失败" + std::to_string(f) + "条");
}

void AdminController::query(const httplib::Request& req, httplib::Response& res) {
    if (req.params.count("keyword") == 0 || req.params.at("keyword").empty()) {
        res.set_content(AdminView::renderQuery(), "text/html; charset=UTF-8");
        return;
    }
    std::string qt = req.params.at("query_type");
    std::string cd = req.params.at("condition");
    std::string fd = req.params.at("field");
    std::string kw = req.params.at("keyword");
    
    if (!SecurityUtils::isValidTableName(qt)) {
        res.set_content(AdminView::renderError("非法查询表名", "/admin/query"), "text/html; charset=UTF-8");
        Logger::logWarning("非法查询表名: " + qt);
        return;
    }
    
    if (!SecurityUtils::isValidFieldName(qt, fd)) {
        res.set_content(AdminView::renderError("非法查询字段", "/admin/query"), "text/html; charset=UTF-8");
        Logger::logWarning("非法查询字段: " + fd + " (表: " + qt + ")");
        return;
    }
    
    std::string escapedKw = SecurityUtils::escapeSQL(kw);
    std::string sql = (cd == "equal")
        ? ("SELECT * FROM " + qt + " WHERE " + fd + " = '" + escapedKw + "'")
        : ("SELECT * FROM " + qt + " WHERE " + fd + " LIKE '%" + escapedKw + "%'");
    
    auto result = db.queryResult(sql);
    res.set_content(AdminView::renderQueryResult(qt, result), "text/html; charset=UTF-8");
}

void AdminController::statistics(const httplib::Request& req, httplib::Response& res) {
    auto empStats = db.queryResult("SELECT dept_id, COUNT(*) as c FROM employee GROUP BY dept_id");
    auto tripStats = db.queryResult("SELECT emp_id, COUNT(*) as c FROM business_trip GROUP BY emp_id ORDER BY c DESC LIMIT 10");
    auto statusStats = db.queryResult("SELECT trip_status, COUNT(*) as c FROM business_trip GROUP BY trip_status");
    auto monthStats = db.queryResult("SELECT DATE_FORMAT(trip_start_time, '%Y-%m') as m, COUNT(*) as c FROM business_trip GROUP BY DATE_FORMAT(trip_start_time, '%Y-%m') ORDER BY m LIMIT 12");
    res.set_content(AdminView::renderStatistics(empStats, tripStats, statusStats, monthStats), "text/html; charset=UTF-8");
}
