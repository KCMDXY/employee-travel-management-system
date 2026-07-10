#include "employee_model.h"

EmployeeData EmployeeModel::getById(const std::string& empId) {
    auto result = db.queryResult(
        "SELECT * FROM employee WHERE emp_id = '" + empId + "'");
    EmployeeData emp;
    if (!result.empty()) {
        auto& row = result[0];
        emp.emp_id           = row["emp_id"];
        emp.emp_name         = row["emp_name"];
        emp.emp_gender       = row["emp_gender"];
        emp.dept_id          = row["dept_id"];
        emp.emp_position     = row["emp_position"];
        emp.emp_id_card      = row["emp_id_card"];
        emp.emp_salary_account = row["emp_salary_account"];
        emp.emp_business_card  = row["emp_business_card"];
        emp.emp_phone        = row["emp_phone"];
        emp.emp_address      = row["emp_address"];
        emp.emp_email        = row["emp_email"];
    }
    return emp;
}

bool EmployeeModel::exists(const std::string& empId) {
    auto r = db.queryResult(
        "SELECT COUNT(*) as c FROM employee WHERE emp_id = '" + empId + "'");
    return !r.empty() && r[0]["c"] != "0";
}

TripStats EmployeeModel::getTripStats(const std::string& empId) {
    auto ts = db.queryResult(
        "SELECT COUNT(*) as t, "
        "SUM(CASE WHEN trip_status='已完成' THEN 1 ELSE 0 END) as d, "
        "SUM(CASE WHEN trip_status='进行中' THEN 1 ELSE 0 END) as o "
        "FROM business_trip WHERE emp_id = '" + empId + "'");
    TripStats stats;
    if (!ts.empty()) {
        stats.total   = std::stoi(ts[0]["t"]);
        stats.done    = ts[0]["d"] == "NULL" ? 0 : std::stoi(ts[0]["d"]);
        stats.ongoing = ts[0]["o"] == "NULL" ? 0 : std::stoi(ts[0]["o"]);
    }
    return stats;
}

std::string EmployeeModel::getDeptName(const std::string& deptId) {
    auto r = db.queryResult(
        "SELECT dept_name FROM department WHERE dept_id = '" + deptId + "'");
    return r.empty() ? deptId : r[0]["dept_name"];
}

bool EmployeeModel::updateContact(const std::string& empId,
                                   const std::string& phone,
                                   const std::string& email,
                                   const std::string& address) {
    return db.execute(
        "UPDATE employee SET emp_phone = '" + phone
        + "', emp_address = '" + address
        + "', emp_email = '" + email
        + "' WHERE emp_id = '" + empId + "'");
}

std::vector<EmployeeData> EmployeeModel::getAll() {
    std::vector<EmployeeData> list;
    auto result = db.queryResult(
        "SELECT * FROM employee ORDER BY emp_id");
    for (auto& row : result) {
        EmployeeData emp;
        emp.emp_id           = row["emp_id"];
        emp.emp_name         = row["emp_name"];
        emp.emp_gender       = row["emp_gender"];
        emp.dept_id          = row["dept_id"];
        emp.emp_position     = row["emp_position"];
        emp.emp_id_card      = row["emp_id_card"];
        emp.emp_salary_account = row["emp_salary_account"];
        emp.emp_business_card  = row["emp_business_card"];
        emp.emp_phone        = row["emp_phone"];
        emp.emp_address      = row["emp_address"];
        emp.emp_email        = row["emp_email"];
        list.push_back(emp);
    }
    return list;
}

bool EmployeeModel::add(const EmployeeData& emp) {
    return db.execute(
        "INSERT INTO employee (emp_id, emp_name, emp_gender, dept_id, "
        "emp_position, emp_id_card, emp_salary_account, emp_business_card, "
        "emp_phone, emp_address, emp_email) VALUES ('"
        + emp.emp_id + "', '" + emp.emp_name + "', '" + emp.emp_gender
        + "', '" + emp.dept_id + "', '" + emp.emp_position + "', '"
        + emp.emp_id_card + "', '" + emp.emp_salary_account + "', '"
        + emp.emp_business_card + "', '" + emp.emp_phone + "', '"
        + emp.emp_address + "', '" + emp.emp_email + "')");
}

bool EmployeeModel::update(const EmployeeData& emp) {
    return db.execute(
        "UPDATE employee SET emp_name = '" + emp.emp_name
        + "', emp_gender = '" + emp.emp_gender
        + "', dept_id = '" + emp.dept_id
        + "', emp_position = '" + emp.emp_position
        + "', emp_id_card = '" + emp.emp_id_card
        + "', emp_salary_account = '" + emp.emp_salary_account
        + "', emp_business_card = '" + emp.emp_business_card
        + "', emp_phone = '" + emp.emp_phone
        + "', emp_address = '" + emp.emp_address
        + "', emp_email = '" + emp.emp_email
        + "' WHERE emp_id = '" + emp.emp_id + "'");
}

bool EmployeeModel::remove(const std::string& empId) {
    return db.execute(
        "DELETE FROM employee WHERE emp_id = '" + empId + "'");
}
