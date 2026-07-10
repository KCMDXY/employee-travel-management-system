#ifndef EMPLOYEE_HANDLER_H
#define EMPLOYEE_HANDLER_H

#include "server.h"

/* ======================== 员工端 - 页面路由处理器 ======================== */

/* 工作台首页：显示系统统计概览 + 快速操作入口卡片 */
void handle_employee_index(const httplib::Request& req, httplib::Response& res);

/* 个人信息：GET 根据 emp_id 查询个人档案 + 出差统计 + 编辑联系方式表单 */
void handle_employee_profile(const httplib::Request& req, httplib::Response& res);

/* 修改联系方式：POST 接收电话/邮箱/地址，更新 employee 表 */
void handle_employee_update_profile(const httplib::Request& req, httplib::Response& res);

/* 出差通知：GET 根据 emp_id 查询通知列表，显示已读/未读状态 */
void handle_employee_notifications(const httplib::Request& req, httplib::Response& res);

/* 出差申请页：GET 渲染申请表 + 显示申请概况统计 */
void handle_employee_apply(const httplib::Request& req, httplib::Response& res);

/* 提交申请：POST 接收表单数据，插入 trip_application（状态=待审批） */
void handle_employee_submit_apply(const httplib::Request& req, httplib::Response& res);

/* 任务确认页：GET 根据 emp_id 查询任务列表，按状态渲染操作按钮 */
void handle_employee_task_confirm(const httplib::Request& req, httplib::Response& res);

/* 确认任务：POST 将 trip_status 从"待确认"改为"进行中" */
void handle_employee_confirm_task(const httplib::Request& req, httplib::Response& res);

/* 完成任务：POST 将 trip_status 从"进行中"改为"已完成" */
void handle_employee_complete_task(const httplib::Request& req, httplib::Response& res);

#endif
