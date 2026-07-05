#ifndef EMPLOYEE_HANDLER_H
#define EMPLOYEE_HANDLER_H

#include "server.h"

void handle_employee_index(const httplib::Request& req, httplib::Response& res);
void handle_employee_profile(const httplib::Request& req, httplib::Response& res);
void handle_employee_update_profile(const httplib::Request& req, httplib::Response& res);
void handle_employee_notifications(const httplib::Request& req, httplib::Response& res);
void handle_employee_apply(const httplib::Request& req, httplib::Response& res);
void handle_employee_submit_apply(const httplib::Request& req, httplib::Response& res);
void handle_employee_task_confirm(const httplib::Request& req, httplib::Response& res);
void handle_employee_confirm_task(const httplib::Request& req, httplib::Response& res);
void handle_employee_complete_task(const httplib::Request& req, httplib::Response& res);

#endif
