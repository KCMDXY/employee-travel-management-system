#include "server.h"
#include "employee_handler.h"
#include "admin_handler.h"
#include <fstream>
#include <sstream>
#include <iomanip>

std::string read_file(const std::string& path) {
    std::ifstream file(path);
    if (!file) return "";
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

std::string url_decode(const std::string& str) {
    std::string result;
    for (size_t i = 0; i < str.size(); i++) {
        if (str[i] == '%' && i + 2 < str.size()) {
            int value = 0;
            std::istringstream iss(str.substr(i + 1, 2));
            iss >> std::hex >> value;
            result += static_cast<char>(value);
            i += 2;
        } else if (str[i] == '+') {
            result += ' ';
        } else {
            result += str[i];
        }
    }
    return result;
}

std::map<std::string, std::string> parse_form_data(const std::string& data) {
    std::map<std::string, std::string> params;
    size_t pos = 0;
    while (pos < data.size()) {
        size_t end = data.find('&', pos);
        std::string pair = data.substr(pos, end - pos);
        size_t eq = pair.find('=');
        if (eq != std::string::npos) {
            std::string key = url_decode(pair.substr(0, eq));
            std::string value = url_decode(pair.substr(eq + 1));
            params[key] = value;
        }
        pos = (end == std::string::npos) ? data.size() : end + 1;
    }
    return params;
}

std::string get_footer() {
    return R"(</div></div></div>
<script>lucide.createIcons();</script>
</body></html>)";
}

void setup_routes(httplib::Server& server) {
    server.Get("/", [](const httplib::Request& req, httplib::Response& res) {
        std::string html = R"(<!DOCTYPE html><html lang="zh-CN"><head>
<meta charset="UTF-8"><meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>员工出差管理系统</title>
<link rel="stylesheet" href="/css/style.css">
<script src="https://unpkg.com/lucide@latest"></script>
<style>
.home-layout { display: flex; flex-direction: column; min-height: 100vh; background: #f0f2f5; }
.home-nav { height: 56px; background: #001529; display: flex; align-items: center; justify-content: space-between; padding: 0 32px; }
.home-nav .logo { font-size: 18px; font-weight: 700; letter-spacing: 2px; color: #fff; }
.home-nav-links { display: flex; gap: 8px; }
.home-nav-links a { display: flex; align-items: center; gap: 6px; padding: 7px 18px; border-radius: 6px; color: rgba(255,255,255,0.65); text-decoration: none; font-size: 14px; transition: all 0.2s; }
.home-nav-links a:hover { color: #fff; background: rgba(255,255,255,0.08); }
.home-nav-links a svg { width: 16px; height: 16px; }
.home-hero { flex: 1; display: flex; align-items: center; justify-content: center; text-align: center; padding: 40px; }
.home-hero-content { max-width: 600px; }
.home-hero h1 { font-size: 48px; font-weight: 700; color: #1f2937; margin-bottom: 12px; }
.home-hero p { font-size: 16px; color: #6b7280; margin-bottom: 40px; }
.home-cards { display: grid; grid-template-columns: 1fr 1fr; gap: 20px; }
.home-card { background: #fff; border: 1px solid #e5e7eb; border-radius: 12px; padding: 32px 28px; text-decoration: none; color: #1f2937; text-align: left; transition: all 0.3s; display: flex; flex-direction: column; align-items: flex-start; box-shadow: 0 1px 3px rgba(0,0,0,0.04); }
.home-card:hover { box-shadow: 0 4px 16px rgba(0,0,0,0.08); transform: translateY(-2px); border-color: #1677ff; }
.home-card-icon { width: 48px; height: 48px; border-radius: 12px; display: flex; align-items: center; justify-content: center; margin-bottom: 16px; }
.home-card-icon svg { width: 24px; height: 24px; }
.home-card h3 { font-size: 18px; font-weight: 600; margin-bottom: 6px; }
.home-card p { font-size: 13px; color: #6b7280; margin: 0; }
.home-footer { text-align: center; padding: 16px; font-size: 12px; color: #9ca3af; }
</style>
</head><body>
<div class="home-layout">
<nav class="home-nav">
<div class="logo">TRIP MANAGER</div>
<div class="home-nav-links">
<a href="/"><i data-lucide="home"></i> 首页</a>
<a href="/employee"><i data-lucide="user"></i> 员工端</a>
<a href="/admin"><i data-lucide="shield"></i> 管理端</a>
</div>
</nav>
<div class="home-hero">
<div class="home-hero-content">
<h1>员工出差管理系统</h1>
<p>高效管理出差流程，提升团队协作效率</p>
<div class="home-cards">
<a href="/employee" class="home-card">
<div class="home-card-icon" style="background: #e6f4ff; color: #1677ff;"><i data-lucide="user"></i></div>
<h3>员工端</h3>
<p>个人信息管理、出差申请、任务确认</p>
</a>
<a href="/admin" class="home-card">
<div class="home-card-icon" style="background: #f6ffed; color: #52c41a;"><i data-lucide="shield"></i></div>
<h3>管理员端</h3>
<p>员工管理、审批流程、任务调度</p>
</a>
</div>
</div>
</div>
<div class="home-footer">Business Trip Management System</div>
</div>
<script>lucide.createIcons();</script>
</body></html>)";
        res.set_content(html, "text/html");
    });

    server.Get("/employee", handle_employee_index);
    server.Get("/employee/profile", handle_employee_profile);
    server.Post("/employee/update_profile", handle_employee_update_profile);
    server.Get("/employee/notifications", handle_employee_notifications);
    server.Get("/employee/apply", handle_employee_apply);
    server.Post("/employee/submit_apply", handle_employee_submit_apply);
    server.Get("/employee/task_confirm", handle_employee_task_confirm);
    server.Post("/employee/confirm_task", handle_employee_confirm_task);
    server.Post("/employee/complete_task", handle_employee_complete_task);

    server.Get("/admin", handle_admin_index);
    server.Get("/admin/employee", handle_admin_employee);
    server.Get("/admin/add_employee", handle_admin_add_employee);
    server.Post("/admin/save_employee", handle_admin_save_employee);
    server.Get("/admin/edit_employee", handle_admin_edit_employee);
    server.Post("/admin/update_employee", handle_admin_update_employee);
    server.Get("/admin/delete_employee", handle_admin_delete_employee);
    server.Get("/admin/department", handle_admin_department);
    server.Get("/admin/add_department", handle_admin_add_department);
    server.Post("/admin/save_department", handle_admin_save_department);
    server.Get("/admin/edit_department", handle_admin_edit_department);
    server.Post("/admin/update_department", handle_admin_update_department);
    server.Get("/admin/delete_department", handle_admin_delete_department);
    server.Get("/admin/application", handle_admin_application);
    server.Post("/admin/approve_application", handle_admin_approve_application);
    server.Get("/admin/trip", handle_admin_trip);
    server.Get("/admin/add_trip", handle_admin_add_trip);
    server.Post("/admin/save_trip", handle_admin_save_trip);
    server.Get("/admin/edit_trip", handle_admin_edit_trip);
    server.Post("/admin/update_trip", handle_admin_update_trip);
    server.Get("/admin/import", handle_admin_import);
    server.Post("/admin/import", handle_admin_import_post);
    server.Get("/admin/query", handle_admin_query);
    server.Get("/admin/statistics", handle_admin_statistics);

    server.Get("/css/style.css", [](const httplib::Request& req, httplib::Response& res) {
        std::string css = read_file("../frontend/css/style.css");
        res.set_content(css, "text/css");
    });
}

int main() {
    if (!db.connect("localhost", "root", "qwe123", "business_trip_system", 3306)) {
        std::cerr << "Database connection failed: " << db.getLastError() << std::endl;
        return 1;
    }
    
    std::cout << "Database connected successfully" << std::endl;
    
    httplib::Server server;
    setup_routes(server);
    server.start("0.0.0.0", 8080);
    
    return 0;
}
