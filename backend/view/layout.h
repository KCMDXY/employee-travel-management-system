#ifndef LAYOUT_H
#define LAYOUT_H

#include <string>

/* ======================== View：布局模板 ======================== */

class Layout {
public:
    /* 员工端页面头部（侧边栏 + 顶部导航） */
    static std::string employeeHeader();

    /* 管理端页面头部（侧边栏 + 顶部导航） */
    static std::string adminHeader();

    /* 公共页面尾部（关闭容器 + Lucide 图标初始化） */
    static std::string footer();
};

#endif
