#ifndef EMPLOYEE_CONTROLLER_H
#define EMPLOYEE_CONTROLLER_H

#include "../server.h"
#include "../model/employee_model.h"
#include "../model/trip_model.h"

/* ======================== Controller：员工端控制器 ========================
 *
 * 职责：
 *   1. 接收 HTTP 请求，解析参数
 *   2. 调用 Model 获取/写入数据
 *   3. 调用 View 生成 HTML
 *   4. 设置 HTTP 响应
 *
 * 注意：Controller 本身不直接操作数据库，也不直接拼接 HTML，
 *       所有数据操作委托给 Model，所有HTML生成委托给 View
 * ============================================================ */

class EmployeeController {
public:
    /* GET /employee — 工作台首页 */
    void index(const httplib::Request& req, httplib::Response& res);

    /* GET /employee/profile — 个人信息 */
    void profile(const httplib::Request& req, httplib::Response& res);

    /* POST /employee/update_profile — 修改联系方式 */
    void updateProfile(const httplib::Request& req, httplib::Response& res);

    /* GET /employee/notifications — 出差通知 */
    void notifications(const httplib::Request& req, httplib::Response& res);

    /* GET /employee/apply — 出差申请表 */
    void apply(const httplib::Request& req, httplib::Response& res);

    /* POST /employee/submit_apply — 提交申请 */
    void submitApply(const httplib::Request& req, httplib::Response& res);

    /* GET /employee/task_confirm — 任务确认页 */
    void taskConfirm(const httplib::Request& req, httplib::Response& res);

    /* POST /employee/confirm_task — 确认任务 */
    void confirmTask(const httplib::Request& req, httplib::Response& res);

    /* POST /employee/complete_task — 完成任务 */
    void completeTask(const httplib::Request& req, httplib::Response& res);

    /* POST /employee/mark_read — 标记通知已读 */
    void markRead(const httplib::Request& req, httplib::Response& res);

private:
    EmployeeModel empModel;
    TripModel tripModel;
};

#endif
