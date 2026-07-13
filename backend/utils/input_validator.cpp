#include "input_validator.h"
#include "security_utils.h"

std::string InputValidator::validateEmployee(const EmployeeData& emp) {
    if (!isValidEmpId(emp.emp_id))
        return "工号格式不正确（应为E开头+数字）";
    if (!SecurityUtils::validateLength(emp.emp_name, 2, 50))
        return "姓名长度应在2-50个字符之间";
    if (!emp.emp_gender.empty() && emp.emp_gender != "男" && emp.emp_gender != "女")
        return "性别只能为'男'或'女'";
    if (!isValidDeptId(emp.dept_id))
        return "部门编号格式不正确";
    if (!SecurityUtils::validateIdCard(emp.emp_id_card))
        return "身份证号格式不正确";
    if (!emp.emp_email.empty() && !SecurityUtils::validateEmail(emp.emp_email))
        return "邮箱格式不正确";
    if (!emp.emp_phone.empty() && !SecurityUtils::validatePhone(emp.emp_phone))
        return "手机号格式不正确";
    if (!SecurityUtils::validateLength(emp.emp_position, 1, 50))
        return "职位长度应在1-50个字符之间";
    return "";
}

std::string InputValidator::validateDepartment(const std::string& deptId, const std::string& deptName, const std::string& deptManager) {
    if (!isValidDeptId(deptId))
        return "部门编号格式不正确（应为D开头+数字）";
    if (!SecurityUtils::validateLength(deptName, 2, 50))
        return "部门名称长度应在2-50个字符之间";
    if (!deptManager.empty() && !isValidEmpId(deptManager))
        return "负责人工号格式不正确";
    return "";
}

std::string InputValidator::validateTripApplication(const std::string& empId, const std::string& location,
                                                     const std::string& startTime, const std::string& endTime,
                                                     const std::string& reason) {
    if (!isValidEmpId(empId))
        return "工号格式不正确";
    if (!SecurityUtils::validateLength(location, 1, 100))
        return "出差地点长度应在1-100个字符之间";
    if (!SecurityUtils::validateDateTime(startTime))
        return "开始时间格式不正确（应为YYYY-MM-DD HH:MM:SS）";
    if (!SecurityUtils::validateDateTime(endTime))
        return "结束时间格式不正确（应为YYYY-MM-DD HH:MM:SS）";
    if (startTime >= endTime)
        return "开始时间不能晚于结束时间";
    if (!SecurityUtils::validateLength(reason, 10, 500))
        return "出差理由长度应在10-500个字符之间";
    return "";
}

std::string InputValidator::validateTripTask(const std::string& empId, const std::string& location,
                                              const std::string& startTime, const std::string& endTime,
                                              const std::string& description) {
    if (!isValidEmpId(empId))
        return "工号格式不正确";
    if (!SecurityUtils::validateLength(location, 1, 100))
        return "出差地点长度应在1-100个字符之间";
    if (!SecurityUtils::validateDateTime(startTime))
        return "开始时间格式不正确（应为YYYY-MM-DD HH:MM:SS）";
    if (!SecurityUtils::validateDateTime(endTime))
        return "结束时间格式不正确（应为YYYY-MM-DD HH:MM:SS）";
    if (startTime >= endTime)
        return "开始时间不能晚于结束时间";
    if (!SecurityUtils::validateLength(description, 1, 500))
        return "任务描述长度应在1-500个字符之间";
    return "";
}

std::string InputValidator::validateCSVRow(const std::vector<std::string>& fields) {
    if (fields.size() < 8)
        return "字段数量不足（至少需要8个字段）";
    if (!isValidEmpId(fields[0]))
        return "工号格式不正确";
    if (!SecurityUtils::validateLength(fields[1], 2, 50))
        return "姓名长度应在2-50个字符之间";
    if (!fields[2].empty() && fields[2] != "男" && fields[2] != "女")
        return "性别只能为'男'或'女'";
    if (!isValidDeptId(fields[3]))
        return "部门编号格式不正确";
    if (!SecurityUtils::validateLength(fields[4], 1, 50))
        return "职位长度应在1-50个字符之间";
    if (!fields[5].empty() && !SecurityUtils::validateIdCard(fields[5]))
        return "身份证号格式不正确";
    if (!fields[8].empty() && !SecurityUtils::validatePhone(fields[8]))
        return "手机号格式不正确";
    if (!fields[9].empty() && !SecurityUtils::validateEmail(fields[9]))
        return "邮箱格式不正确";
    return "";
}

bool InputValidator::isValidEmpId(const std::string& empId) {
    if (empId.empty() || empId.length() < 3) return false;
    if (empId[0] != 'E') return false;
    for (size_t i = 1; i < empId.length(); i++) {
        if (!isdigit(empId[i])) return false;
    }
    return true;
}

bool InputValidator::isValidDeptId(const std::string& deptId) {
    if (deptId.empty() || deptId.length() < 3) return false;
    if (deptId[0] != 'D') return false;
    for (size_t i = 1; i < deptId.length(); i++) {
        if (!isdigit(deptId[i])) return false;
    }
    return true;
}