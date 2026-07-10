#ifndef ADMIN_CONTROLLER_H
#define ADMIN_CONTROLLER_H

#include "../server.h"
#include "../model/employee_model.h"
#include "../model/trip_model.h"

class AdminController {
public:
    void index(const httplib::Request& req, httplib::Response& res);
    void employeeList(const httplib::Request& req, httplib::Response& res);
    void addEmployee(const httplib::Request& req, httplib::Response& res);
    void saveEmployee(const httplib::Request& req, httplib::Response& res);
    void editEmployee(const httplib::Request& req, httplib::Response& res);
    void updateEmployee(const httplib::Request& req, httplib::Response& res);
    void deleteEmployee(const httplib::Request& req, httplib::Response& res);
    void departmentList(const httplib::Request& req, httplib::Response& res);
    void addDepartment(const httplib::Request& req, httplib::Response& res);
    void saveDepartment(const httplib::Request& req, httplib::Response& res);
    void editDepartment(const httplib::Request& req, httplib::Response& res);
    void updateDepartment(const httplib::Request& req, httplib::Response& res);
    void deleteDepartment(const httplib::Request& req, httplib::Response& res);
    void applicationList(const httplib::Request& req, httplib::Response& res);
    void approveApplication(const httplib::Request& req, httplib::Response& res);
    void tripList(const httplib::Request& req, httplib::Response& res);
    void addTrip(const httplib::Request& req, httplib::Response& res);
    void saveTrip(const httplib::Request& req, httplib::Response& res);
    void editTrip(const httplib::Request& req, httplib::Response& res);
    void updateTrip(const httplib::Request& req, httplib::Response& res);
    void importPage(const httplib::Request& req, httplib::Response& res);
    void importPost(const httplib::Request& req, httplib::Response& res);
    void query(const httplib::Request& req, httplib::Response& res);
    void statistics(const httplib::Request& req, httplib::Response& res);

private:
    EmployeeModel empModel;
    TripModel tripModel;
};

#endif
