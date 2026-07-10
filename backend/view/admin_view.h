#ifndef ADMIN_VIEW_H
#define ADMIN_VIEW_H

#include "../model/employee_model.h"
#include "../model/trip_model.h"
#include <string>
#include <vector>

/* ======================== View：管理端视图生成 ======================== */

class AdminView {
public:
    static std::string renderIndex(int deptCount, int empCount,
                                    int pendCount, int tripCount);
    static std::string renderEmployeeList(const std::vector<EmployeeData>& emps);
    static std::string renderAddEmployee(const std::vector<std::pair<std::string,std::string>>& depts);
    static std::string renderEditEmployee(const EmployeeData& emp,
                                           const std::string& deptName,
                                           const std::vector<std::pair<std::string,std::string>>& depts,
                                           int tripCount);
    static std::string renderDepartmentList(const std::vector<std::map<std::string,std::string>>& depts);
    static std::string renderAddDepartment(const std::vector<std::pair<std::string,std::string>>& emps);
    static std::string renderEditDepartment(const std::map<std::string,std::string>& dept,
                                             const std::vector<std::pair<std::string,std::string>>& emps);
    static std::string renderAppList(const std::vector<ApplicationData>& apps);
    static std::string renderTripList(const std::vector<TripData>& trips);
    static std::string renderAddTrip(const std::vector<std::pair<std::string,std::string>>& emps);
    static std::string renderEditTrip(const TripData& trip);
    static std::string renderImport();
    static std::string renderImportResult(int success, int failed);
    static std::string renderQuery();
    static std::string renderQueryResult(const std::string& type,
                                          const std::vector<std::map<std::string,std::string>>& result);
    static std::string renderStatistics(
        const std::vector<std::map<std::string,std::string>>& empStats,
        const std::vector<std::map<std::string,std::string>>& tripStats,
        const std::vector<std::map<std::string,std::string>>& statusStats,
        const std::vector<std::map<std::string,std::string>>& monthStats);
    static std::string renderSuccess(const std::string& msg, const std::string& link);
    static std::string renderError(const std::string& msg, const std::string& link);
};

#endif
