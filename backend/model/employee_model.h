#ifndef EMPLOYEE_MODEL_H
#define EMPLOYEE_MODEL_H

#include "../database.h"
#include <string>
#include <vector>

/* ======================== Model：员工模型 ======================== */

// 员工档案数据结构
struct EmployeeData {
    std::string emp_id, emp_name, emp_gender, dept_id;
    std::string emp_position, emp_id_card, emp_salary_account;
    std::string emp_business_card, emp_phone, emp_address, emp_email;
};

// 出差统计数据
struct TripStats {
    int total = 0, ongoing = 0, done = 0;
};

class EmployeeModel {
public:
    /* 根据工号查询员工完整档案 */
    EmployeeData getById(const std::string& empId);

    /* 查询员工是否存在 */
    bool exists(const std::string& empId);

    /* 统计员工的出差情况（总次数/进行中/已完成） */
    TripStats getTripStats(const std::string& empId);

    /* 根据部门ID查询部门名称 */
    std::string getDeptName(const std::string& deptId);

    /* 更新员工的联系方式（电话/邮箱/地址） */
    bool updateContact(const std::string& empId,
                       const std::string& phone,
                       const std::string& email,
                       const std::string& address);

    /* 获取全部员工列表 */
    std::vector<EmployeeData> getAll();

    /* 新增员工 */
    bool add(const EmployeeData& emp);

    /* 更新员工全部信息 */
    bool update(const EmployeeData& emp);

    /* 删除员工 */
    bool remove(const std::string& empId);
};

#endif
