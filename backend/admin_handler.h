#ifndef ADMIN_HANDLER_H
#define ADMIN_HANDLER_H

#include "server.h"

void handle_admin_index(const httplib::Request& req, httplib::Response& res);
void handle_admin_employee(const httplib::Request& req, httplib::Response& res);
void handle_admin_add_employee(const httplib::Request& req, httplib::Response& res);
void handle_admin_save_employee(const httplib::Request& req, httplib::Response& res);
void handle_admin_edit_employee(const httplib::Request& req, httplib::Response& res);
void handle_admin_update_employee(const httplib::Request& req, httplib::Response& res);
void handle_admin_delete_employee(const httplib::Request& req, httplib::Response& res);
void handle_admin_department(const httplib::Request& req, httplib::Response& res);
void handle_admin_add_department(const httplib::Request& req, httplib::Response& res);
void handle_admin_save_department(const httplib::Request& req, httplib::Response& res);
void handle_admin_edit_department(const httplib::Request& req, httplib::Response& res);
void handle_admin_update_department(const httplib::Request& req, httplib::Response& res);
void handle_admin_delete_department(const httplib::Request& req, httplib::Response& res);
void handle_admin_application(const httplib::Request& req, httplib::Response& res);
void handle_admin_approve_application(const httplib::Request& req, httplib::Response& res);
void handle_admin_trip(const httplib::Request& req, httplib::Response& res);
void handle_admin_add_trip(const httplib::Request& req, httplib::Response& res);
void handle_admin_save_trip(const httplib::Request& req, httplib::Response& res);
void handle_admin_edit_trip(const httplib::Request& req, httplib::Response& res);
void handle_admin_update_trip(const httplib::Request& req, httplib::Response& res);
void handle_admin_import(const httplib::Request& req, httplib::Response& res);
void handle_admin_import_post(const httplib::Request& req, httplib::Response& res);
void handle_admin_query(const httplib::Request& req, httplib::Response& res);
void handle_admin_statistics(const httplib::Request& req, httplib::Response& res);

#endif
