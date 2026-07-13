#ifndef INPUT_VALIDATOR_H
#define INPUT_VALIDATOR_H

#include "../model/employee_model.h"
#include "../model/trip_model.h"
#include <string>
#include <vector>

class InputValidator {
public:
    static std::string validateEmployee(const EmployeeData& emp);
    static std::string validateDepartment(const std::string& deptId, const std::string& deptName, const std::string& deptManager);
    static std::string validateTripApplication(const std::string& empId, const std::string& location, 
                                               const std::string& startTime, const std::string& endTime, const std::string& reason);
    static std::string validateTripTask(const std::string& empId, const std::string& location,
                                        const std::string& startTime, const std::string& endTime, const std::string& description);
    static std::string validateCSVRow(const std::vector<std::string>& fields);
    static bool isValidDeptId(const std::string& deptId);
    static bool isValidEmpId(const std::string& empId);
};

#endif