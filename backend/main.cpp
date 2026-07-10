#include "server.h"
#include "employee_handler.h"
#include "admin_handler.h"
#include <fstream>
#include <sstream>
#include <iomanip>

// ============================================================
// 工具函数
// ============================================================

// 读取文件内容为字符串（用于加载 CSS 样式文件）
std::string read_file(const std::string& path) {
    std::ifstream file(path);
    if (!file) return "";
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

// URL 编码解码：将 %XX 还原为对应字符，+ 还原为空格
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

// 解析 URL 编码的表单数据（key1=value1&key2=value2 → map）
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

// 公共页脚：关闭页面内容容器 + 初始化 Lucide 图标渲染
// 每个页面渲染后都必须调用 lucide.createIcons() 将 data-lucide 属性替换为 SVG
std::string get_footer() {
    return R"(</div></div></div>
<script>lucide.createIcons();</script>
</body></html>)";
}

void setup_routes(httplib::Server& server) {
    // ==================== 首页路由（/） ====================
    // 系统入口页：提供"员工端"和"管理员端"两个入口卡片
    // 包含粒子特效背景、动画图标、统计信息展示
    server.Get("/", [](const httplib::Request& req, httplib::Response& res) {
        std::string html = R"html(<!DOCTYPE html><html lang="zh-CN"><head>
<meta charset="UTF-8"><meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>员工出差管理系统</title>
<link rel="stylesheet" href="/css/style.css">
<script src="https://unpkg.com/lucide@latest"></script>
<style>
* { margin: 0; padding: 0; box-sizing: border-box; }
.home-layout { display: flex; flex-direction: column; min-height: 100vh; background: #0f172a; position: relative; overflow: hidden; }
.home-layout::before {
    content: ''; position: absolute; top: 0; left: 0; right: 0; bottom: 0;
    background:
        radial-gradient(ellipse at 20% 30%, rgba(22,119,255,0.12) 0%, transparent 50%),
        radial-gradient(ellipse at 75% 70%, rgba(124,58,237,0.10) 0%, transparent 50%),
        radial-gradient(ellipse at 40% 50%, rgba(34,197,94,0.06) 0%, transparent 50%);
    animation: bgShift 12s ease-in-out infinite alternate;
}
@keyframes bgShift {
    0% { opacity: 0.7; }
    100% { opacity: 1; }
}
.home-shapes { position: absolute; top: 0; left: 0; right: 0; bottom: 0; pointer-events: none; }
.home-shape {
    position: absolute; border: 2px solid rgba(255,255,255,0.03);
    border-radius: 50%; animation: floatShape 20s linear infinite;
}
.home-shape:nth-child(1) { width: 400px; height: 400px; top: -10%; left: -5%; animation-delay: 0s; }
.home-shape:nth-child(2) { width: 300px; height: 300px; bottom: -5%; right: -5%; animation-delay: -7s; }
.home-shape:nth-child(3) { width: 200px; height: 200px; top: 40%; right: 15%; animation-delay: -13s; }
@keyframes floatShape {
    0% { transform: translateY(0) rotate(0deg); opacity: 0.3; }
    50% { transform: translateY(-40px) rotate(180deg); opacity: 0.6; }
    100% { transform: translateY(0) rotate(360deg); opacity: 0.3; }
}
.home-nav {
    height: 64px; display: flex; align-items: center; justify-content: space-between;
    padding: 0 40px; position: relative; z-index: 10;
    background: rgba(15,23,42,0.6); backdrop-filter: blur(20px);
    border-bottom: 1px solid rgba(255,255,255,0.05);
}
.home-nav .logo {
    font-size: 22px; font-weight: 800; letter-spacing: 4px;
    background: linear-gradient(135deg, #60a5fa, #a78bfa);
    -webkit-background-clip: text; -webkit-text-fill-color: transparent;
    background-clip: text;
}
.home-nav-links { display: flex; gap: 4px; }
.home-nav-links a {
    display: flex; align-items: center; gap: 7px; padding: 8px 20px;
    border-radius: 8px; color: rgba(255,255,255,0.55);
    text-decoration: none; font-size: 14px; font-weight: 500;
    transition: all 0.3s;
}
.home-nav-links a:hover { color: #fff; background: rgba(255,255,255,0.06); }
.home-nav-links a svg { width: 16px; height: 16px; }
.home-hero { flex: 1; display: flex; align-items: center; justify-content: center; text-align: center; padding: 40px; position: relative; z-index: 1; }
.home-hero-content { max-width: 700px; animation: fadeUpHome 1s cubic-bezier(0.22,1,0.36,1) both; }
@keyframes fadeUpHome {
    from { opacity: 0; transform: translateY(30px); }
    to { opacity: 1; transform: translateY(0); }
}
.home-hero-icon { margin-bottom: 24px; display: inline-block; animation: floatIcon 3s ease-in-out infinite; }
@keyframes floatIcon {
    0%, 100% { transform: translateY(0); }
    50% { transform: translateY(-10px); }
}
.home-hero-icon svg { width: 56px; height: 56px; }
.home-hero h1 {
    font-size: 52px; font-weight: 800; margin-bottom: 12px; line-height: 1.15;
    background: linear-gradient(135deg, #f0f5ff 0%, #c4d5f6 30%, #a78bfa 60%, #c4d5f6 100%);
    -webkit-background-clip: text; -webkit-text-fill-color: transparent;
    background-clip: text; background-size: 200% 100%;
    animation: gradientShift 4s ease-in-out infinite;
}
@keyframes gradientShift {
    0%, 100% { background-position: 0% 50%; }
    50% { background-position: 100% 50%; }
}
.home-hero p {
    font-size: 18px; color: rgba(255,255,255,0.4); margin-bottom: 48px;
    font-weight: 400; letter-spacing: 0.02em;
}
.home-hero-stats {
    display: grid; grid-template-columns: repeat(3, 1fr); gap: 12px;
    margin-bottom: 40px;
}
.home-stat {
    padding: 16px 12px; background: rgba(255,255,255,0.03);
    border: 1px solid rgba(255,255,255,0.06); border-radius: 12px;
    backdrop-filter: blur(10px); transition: all 0.3s;
}
.home-stat:hover {
    background: rgba(255,255,255,0.06); border-color: rgba(255,255,255,0.1);
    transform: translateY(-2px);
}
.home-stat-num { font-size: 28px; font-weight: 800; color: #fff; line-height: 1.1; }
.home-stat-lbl { font-size: 12px; color: rgba(255,255,255,0.3); margin-top: 4px; font-weight: 500; letter-spacing: 0.05em; text-transform: uppercase; }
.home-cards { display: grid; grid-template-columns: 1fr 1fr; gap: 20px; }
.home-card {
    background: rgba(255,255,255,0.03); border: 1px solid rgba(255,255,255,0.06);
    border-radius: 16px; padding: 36px 30px; text-decoration: none; color: #fff;
    text-align: left; transition: all 0.4s cubic-bezier(0.4,0,0.2,1);
    display: flex; flex-direction: column; align-items: flex-start;
    backdrop-filter: blur(10px); position: relative; overflow: hidden;
}
.home-card::before {
    content: ''; position: absolute; top: 0; left: 0; right: 0; bottom: 0;
    border-radius: 16px; opacity: 0; transition: opacity 0.4s;
    z-index: 0;
}
.home-card:hover { transform: translateY(-4px); }
.home-card:hover::before { opacity: 1; }
.home-card:first-child {
    box-shadow: 0 4px 24px rgba(22,119,255,0.1);
}
.home-card:first-child::before {
    background: linear-gradient(135deg, rgba(22,119,255,0.08), transparent);
}
.home-card:first-child:hover {
    border-color: rgba(22,119,255,0.3);
    box-shadow: 0 8px 40px rgba(22,119,255,0.18);
}
.home-card:last-child {
    box-shadow: 0 4px 24px rgba(34,197,94,0.08);
}
.home-card:last-child::before {
    background: linear-gradient(135deg, rgba(34,197,94,0.08), transparent);
}
.home-card:last-child:hover {
    border-color: rgba(34,197,94,0.3);
    box-shadow: 0 8px 40px rgba(34,197,94,0.15);
}
.home-card-icon {
    width: 52px; height: 52px; border-radius: 14px;
    display: flex; align-items: center; justify-content: center;
    margin-bottom: 20px; position: relative; z-index: 1;
}
.home-card-icon svg { width: 26px; height: 26px; }
.home-card h3 { font-size: 20px; font-weight: 700; margin-bottom: 8px; position: relative; z-index: 1; }
.home-card p { font-size: 13px; color: rgba(255,255,255,0.35); margin: 0; position: relative; z-index: 1; line-height: 1.5; }
.home-card-arrow {
    margin-top: 20px; display: flex; align-items: center; gap: 6px;
    font-size: 13px; font-weight: 600; position: relative; z-index: 1;
    transition: gap 0.3s;
}
.home-card:hover .home-card-arrow { gap: 12px; }
.home-card-arrow svg { width: 14px; height: 14px; }
.home-footer {
    text-align: center; padding: 20px;
    font-size: 12px; color: rgba(255,255,255,0.2);
    position: relative; z-index: 1; letter-spacing: 0.05em;
}
</style>
</head><body>
<div class="home-layout">
<div class="home-shapes">
    <div class="home-shape"></div>
    <div class="home-shape"></div>
    <div class="home-shape"></div>
</div>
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
        <div class="home-hero-icon">
            <svg width="56" height="56" viewBox="0 0 24 24" fill="none" stroke="url(#grad)" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round">
                <defs><linearGradient id="grad" x1="0%" y1="0%" x2="100%" y2="100%"><stop offset="0%" stop-color="#60a5fa"/><stop offset="100%" stop-color="#a78bfa"/></linearGradient></defs>
                <path d="M17.8 19.2 16 11l3.5-3.5C21 6 21.5 4 21 3c-1-.5-3 0-4.5 1.5L13 8 4.8 6.2c-.5-.1-.9.1-1.1.5l-.3.5c-.2.5-.1 1 .3 1.3L9 12l-2 3H4l-1 1 3 2 2 3 1-1v-3l3-2 3.5 5.3c.3.4.8.5 1.3.3l.5-.2c.4-.3.6-.7.5-1.2z"/>
            </svg>
        </div>
        <h1>员工出差管理系统</h1>
        <p>智能 · 高效 · 协同 &mdash; 一站式差旅管理平台</p>
        <div class="home-cards">
            <a href="/employee" class="home-card">
                <div class="home-card-icon" style="background: linear-gradient(135deg, rgba(22,119,255,0.2), rgba(22,119,255,0.05)); color: #60a5fa;">
                    <i data-lucide="user"></i>
                </div>
                <h3>员工端</h3>
                <p>个人信息管理、出差申请、任务确认</p>
                <div class="home-card-arrow" style="color: #60a5fa;">进入工作台 <i data-lucide="arrow-right"></i></div>
            </a>
            <a href="/admin" class="home-card">
                <div class="home-card-icon" style="background: linear-gradient(135deg, rgba(34,197,94,0.2), rgba(34,197,94,0.05)); color: #4ade80;">
                    <i data-lucide="shield"></i>
                </div>
                <h3>管理员端</h3>
                <p>员工管理、审批流程、任务调度与数据分析</p>
                <div class="home-card-arrow" style="color: #4ade80;">进入控制台 <i data-lucide="arrow-right"></i></div>
            </a>
        </div>
    </div>
</div>
<div class="home-footer">&copy; 2026 Business Trip Management System</div>
</div>
<script>lucide.createIcons();</script>
</body></html>)html";
        res.set_content(html, "text/html");
    });

    // ==================== 员工端路由注册 ====================
    // 所有 /employee/* 路由由 employee_handler.cpp 中对应的函数处理
    server.Get("/employee", handle_employee_index);                     // 工作台首页
    server.Get("/employee/profile", handle_employee_profile);           // 个人信息查询
    server.Post("/employee/update_profile", handle_employee_update_profile); // 修改联系方式
    server.Get("/employee/notifications", handle_employee_notifications);     // 出差通知查询
    server.Get("/employee/apply", handle_employee_apply);               // 出差申请表
    server.Post("/employee/submit_apply", handle_employee_submit_apply);     // 提交申请
    server.Get("/employee/task_confirm", handle_employee_task_confirm);       // 任务确认页
    server.Post("/employee/confirm_task", handle_employee_confirm_task);       // 确认任务
    server.Post("/employee/complete_task", handle_employee_complete_task);     // 完成任务

    // ==================== 管理端路由注册 ====================
    // 所有 /admin/* 路由由 admin_handler.cpp 中对应的函数处理
    // （以下为管理员权限的 CRUD 操作，员工不涉及）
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

    // ==================== 静态资源路由 ====================
    // 读取并返回前端 CSS 样式文件（位于 ../frontend/css/style.css）
    server.Get("/css/style.css", [](const httplib::Request& req, httplib::Response& res) {
        std::string css = read_file("../frontend/css/style.css");
        res.set_content(css, "text/css");
    });
}

int main() {
    // ==================== 数据库连接配置 ====================
    // 连接参数：主机(localhost) / 用户名(root) / 密码(qwe123)
    // 数据库(business_trip_system) / 端口(3306)
    // 如需修改密码，请编辑此处参数
    if (!db.connect("localhost", "root", "qwe123", "business_trip_system", 3306)) {
        std::cerr << "Database connection failed: " << db.getLastError() << std::endl;
        return 1;
    }
    
    std::cout << "Database connected successfully" << std::endl;
    
    httplib::Server server;
    setup_routes(server);
    // 启动 HTTP 服务器，监听 0.0.0.0:8080（局域网内均可访问）
    server.start("0.0.0.0", 8080);
    
    return 0;
}
