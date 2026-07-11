#include "layout.h"

std::string Layout::employeeHeader() {
    return R"(<!DOCTYPE html><html lang="zh-CN"><head>
<meta charset="UTF-8"><meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>员工端 - 员工出差管理系统</title>
<link rel="stylesheet" href="/css/style.css">
<script src="https://unpkg.com/lucide@latest"></script>
</head><body>
<div class="app-layout">
<aside class="sidebar">
<div class="sidebar-logo">TRIP MANAGER</div>
<div class="sidebar-section">员工导航</div>
<div class="sidebar-nav">
<a href="/employee" class="sidebar-link"><i data-lucide="layout-dashboard"></i><span>工作台</span></a>
<a href="/employee/profile" class="sidebar-link"><i data-lucide="id-card"></i><span>个人信息</span></a>
<a href="/employee/notifications" class="sidebar-link"><i data-lucide="bell"></i><span>出差通知</span></a>
<a href="/employee/apply" class="sidebar-link"><i data-lucide="file-text"></i><span>出差申请</span></a>
<a href="/employee/task_confirm" class="sidebar-link"><i data-lucide="check-square"></i><span>任务确认</span></a>
<div class="sidebar-section" style="margin-top: 16px;">导航</div>
<a href="/" class="sidebar-link"><i data-lucide="home"></i><span>返回首页</span></a>
<a href="/admin" class="sidebar-link"><i data-lucide="settings"></i><span>管理端</span></a>
</div>
</aside>
<div class="main-content">
<header class="topbar">
<div class="topbar-title">员工工作台</div>
<div class="topbar-actions">
<a href="/"><i data-lucide="home"></i> 首页</a>
<a href="/employee"><i data-lucide="user"></i> 员工端</a>
<a href="/admin"><i data-lucide="shield"></i> 管理端</a>
</div>
</header>
<div class="page-content">)";
}

std::string Layout::adminHeader() {
    return R"(<!DOCTYPE html><html lang="zh-CN"><head>
<meta charset="UTF-8"><meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>管理员端 - 员工出差管理系统</title>
<link rel="stylesheet" href="/css/style.css">
<script src="https://unpkg.com/lucide@latest"></script>
</head><body>
<div class="app-layout">
<aside class="sidebar">
<div class="sidebar-logo">TRIP MANAGER</div>
<div class="sidebar-section">管理导航</div>
<div class="sidebar-nav">
<a href="/admin" class="sidebar-link"><i data-lucide="layout-dashboard"></i><span>控制台</span></a>
<a href="/admin/employee" class="sidebar-link"><i data-lucide="users"></i><span>员工管理</span></a>
<a href="/admin/department" class="sidebar-link"><i data-lucide="building"></i><span>部门管理</span></a>
<a href="/admin/application" class="sidebar-link"><i data-lucide="file-check"></i><span>申请审批</span></a>
<a href="/admin/trip" class="sidebar-link"><i data-lucide="plane"></i><span>任务管理</span></a>
<a href="/admin/import" class="sidebar-link"><i data-lucide="upload"></i><span>批量导入</span></a>
<a href="/admin/query" class="sidebar-link"><i data-lucide="search"></i><span>高级查询</span></a>
<a href="/admin/statistics" class="sidebar-link"><i data-lucide="bar-chart-2"></i><span>统计分析</span></a>
<div class="sidebar-section" style="margin-top: 16px;">导航</div>
<a href="/" class="sidebar-link"><i data-lucide="home"></i><span>返回首页</span></a>
<a href="/employee" class="sidebar-link"><i data-lucide="user"></i><span>员工端</span></a>
</div>
</aside>
<div class="main-content">
<header class="topbar">
<div class="topbar-title">管理控制台</div>
<div class="topbar-actions">
<a href="/"><i data-lucide="home"></i> 首页</a>
<a href="/employee"><i data-lucide="user"></i> 员工端</a>
<a href="/admin"><i data-lucide="shield"></i> 管理端</a>
</div>
</header>
<div class="page-content">)";
}

std::string Layout::footer() {
    return R"(</div></div></div>
<script>lucide.createIcons();</script>
<script>
(function(){var a=document.querySelectorAll('.sidebar-link'),p=location.pathname,b,l=0;a.forEach(function(e){var h=e.getAttribute('href');if(p===h){if(h.length>l){l=h.length;b=e;}}else if(h!=='/'&&p.startsWith(h+'/')&&h.lastIndexOf('/')>0){if(h.length>l){l=h.length;b=e;}}});if(!b&&p.startsWith('/admin/')){var r=p.substring(7);if(r.startsWith('add_')||r.startsWith('edit_')){var t=r.substring(4);a.forEach(function(e){if(e.getAttribute('href')==='/admin/'+t)b=e;});}}if(b)b.classList.add('active');})();
</script>
</body></html>)";
}
