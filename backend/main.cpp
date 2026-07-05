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
    return R"(</div></main>
<script>
if (window.lucide) lucide.createIcons();
const canvas = document.getElementById('particle-canvas');
const ctx = canvas.getContext('2d');
let width, height;
let particles = [];
const pColors = ['#0066ff', '#ff6b35', '#00ffa3'];
let mouse = { x: null, y: null, radius: 150 };
window.addEventListener('mousemove', (e) => { mouse.x = e.x; mouse.y = e.y; });
window.addEventListener('mouseout', () => { mouse.x = undefined; mouse.y = undefined; });
function resizeCanvas() { width = window.innerWidth; height = window.innerHeight; canvas.width = width; canvas.height = height; }
class Particle {
    constructor() { this.x = Math.random() * width; this.y = Math.random() * height; this.vx = (Math.random() - 0.5) * 0.5; this.vy = (Math.random() - 0.5) * 0.5; this.radius = Math.random() * 2 + 1; this.color = pColors[Math.floor(Math.random() * pColors.length)]; }
    draw() { ctx.beginPath(); ctx.arc(this.x, this.y, this.radius, 0, Math.PI * 2); ctx.fillStyle = this.color; ctx.globalAlpha = 0.6; ctx.fill(); ctx.globalAlpha = 1; }
    update() { this.x += this.vx; this.y += this.vy; if (this.x < 0) this.x = width; if (this.x > width) this.x = 0; if (this.y < 0) this.y = height; if (this.y > height) this.y = 0; if (mouse.x != null) { let dx = mouse.x - this.x; let dy = mouse.y - this.y; let distance = Math.sqrt(dx * dx + dy * dy); if (distance < mouse.radius) { const fdX = dx / distance; const fdY = dy / distance; const force = (mouse.radius - distance) / mouse.radius; this.x -= fdX * force * 2; this.y -= fdY * force * 2; } } this.draw(); }
}
function initParticles() { particles = []; const num = Math.min(Math.floor(window.innerWidth / 15), 100); for (let i = 0; i < num; i++) particles.push(new Particle()); }
function animate() { requestAnimationFrame(animate); ctx.clearRect(0, 0, width, height); for (let i = 0; i < particles.length; i++) { particles[i].update(); for (let j = i; j < particles.length; j++) { let dx = particles[i].x - particles[j].x; let dy = particles[i].y - particles[j].y; let d = Math.sqrt(dx * dx + dy * dy); if (d < 120) { ctx.beginPath(); ctx.strokeStyle = particles[i].color; ctx.globalAlpha = 0.2 * (1 - d/120); ctx.lineWidth = 1; ctx.moveTo(particles[i].x, particles[i].y); ctx.lineTo(particles[j].x, particles[j].y); ctx.stroke(); ctx.globalAlpha = 1; } } } }
window.addEventListener('resize', () => { resizeCanvas(); initParticles(); });
resizeCanvas(); initParticles(); animate();
const header = document.getElementById('navbar');
window.addEventListener('scroll', () => { if (window.scrollY > 50) header.classList.add('scrolled'); else header.classList.remove('scrolled'); });
</script></body></html>)";
}

void setup_routes(httplib::Server& server) {
    server.Get("/", [](const httplib::Request& req, httplib::Response& res) {
        std::string html = R"(<!DOCTYPE html><html lang="zh-CN"><head>
<meta charset="UTF-8"><meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>员工出差管理系统</title>
<link href="https://fonts.googleapis.com/css2?family=Inter:wght@400;500;600&family=JetBrains+Mono:wght@400;700&family=Playfair+Display:ital,wght@0,400;0,700;1,400&display=swap" rel="stylesheet">
<link rel="stylesheet" href="/css/style.css">
<script src="https://unpkg.com/lucide@latest"></script>
</head><body>
<canvas id="particle-canvas"></canvas>
<header id="navbar">
<div class="container nav-container">
<a href="/" class="logo serif">TRIP MANAGER</a>
<nav class="nav-links">
<a href="/" class="nav-btn active"><i data-lucide="home"></i><span>首页</span></a>
<a href="/employee" class="nav-btn"><i data-lucide="user"></i><span>员工端</span></a>
<a href="/admin" class="nav-btn"><i data-lucide="settings"></i><span>管理员端</span></a>
</nav>
</div>
</header>
<main>
<section id="hero" class="container">
<span class="hero-issue mono">ISSUE 01 · BUSINESS TRIP SYSTEM</span>
<h1 class="hero-title serif">员工出差<br>管理系统</h1>
<p class="hero-subtitle sans">高效管理出差流程，提升团队协作效率</p>
<div class="menu-grid">
<a href="/employee" class="menu-card menu-employee">
<div class="menu-card-icon"><i data-lucide="user"></i></div>
<h3 class="serif">员工端</h3>
<p class="sans">个人信息管理、出差申请、任务确认</p>
</a>
<a href="/admin" class="menu-card menu-admin">
<div class="menu-card-icon"><i data-lucide="settings"></i></div>
<h3 class="serif">管理员端</h3>
<p class="sans">员工管理、审批流程、任务调度</p>
</a>
</div>
</section>
</main>
<script>
lucide.createIcons();
const canvas = document.getElementById('particle-canvas');
const ctx = canvas.getContext('2d');
let width, height;
let particles = [];
const pColors = ['#0066ff', '#ff6b35', '#00ffa3'];
let mouse = { x: null, y: null, radius: 150 };
window.addEventListener('mousemove', (e) => { mouse.x = e.x; mouse.y = e.y; });
window.addEventListener('mouseout', () => { mouse.x = undefined; mouse.y = undefined; });
function resizeCanvas() { width = window.innerWidth; height = window.innerHeight; canvas.width = width; canvas.height = height; }
class Particle {
    constructor() { this.x = Math.random() * width; this.y = Math.random() * height; this.vx = (Math.random() - 0.5) * 0.5; this.vy = (Math.random() - 0.5) * 0.5; this.radius = Math.random() * 2 + 1; this.color = pColors[Math.floor(Math.random() * pColors.length)]; }
    draw() { ctx.beginPath(); ctx.arc(this.x, this.y, this.radius, 0, Math.PI * 2); ctx.fillStyle = this.color; ctx.globalAlpha = 0.6; ctx.fill(); ctx.globalAlpha = 1; }
    update() { this.x += this.vx; this.y += this.vy; if (this.x < 0) this.x = width; if (this.x > width) this.x = 0; if (this.y < 0) this.y = height; if (this.y > height) this.y = 0; if (mouse.x != null) { let dx = mouse.x - this.x; let dy = mouse.y - this.y; let distance = Math.sqrt(dx * dx + dy * dy); if (distance < mouse.radius) { const fdX = dx / distance; const fdY = dy / distance; const force = (mouse.radius - distance) / mouse.radius; this.x -= fdX * force * 2; this.y -= fdY * force * 2; } } this.draw(); }
}
function initParticles() { particles = []; const num = Math.min(Math.floor(window.innerWidth / 15), 100); for (let i = 0; i < num; i++) particles.push(new Particle()); }
function animate() { requestAnimationFrame(animate); ctx.clearRect(0, 0, width, height); for (let i = 0; i < particles.length; i++) { particles[i].update(); for (let j = i; j < particles.length; j++) { let dx = particles[i].x - particles[j].x; let dy = particles[i].y - particles[j].y; let d = Math.sqrt(dx * dx + dy * dy); if (d < 120) { ctx.beginPath(); ctx.strokeStyle = particles[i].color; ctx.globalAlpha = 0.2 * (1 - d/120); ctx.lineWidth = 1; ctx.moveTo(particles[i].x, particles[i].y); ctx.lineTo(particles[j].x, particles[j].y); ctx.stroke(); ctx.globalAlpha = 1; } } } }
window.addEventListener('resize', () => { resizeCanvas(); initParticles(); });
resizeCanvas(); initParticles(); animate();
const header = document.getElementById('navbar');
window.addEventListener('scroll', () => { if (window.scrollY > 50) header.classList.add('scrolled'); else header.classList.remove('scrolled'); });
</script></body></html>)";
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
    if (!db.connect("localhost", "root", "123456", "business_trip_system", 3306)) {
        std::cerr << "Database connection failed: " << db.getLastError() << std::endl;
        return 1;
    }
    
    std::cout << "Database connected successfully" << std::endl;
    
    httplib::Server server;
    setup_routes(server);
    server.start("0.0.0.0", 8080);
    
    return 0;
}
