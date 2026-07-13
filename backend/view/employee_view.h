#ifndef EMPLOYEE_VIEW_H
#define EMPLOYEE_VIEW_H

#include "../model/employee_model.h"
#include "../model/trip_model.h"
#include <string>
#include <vector>

/* ======================== View：员工端视图 ======================== */

class EmployeeView {
public:
    /* 工作台首页：统计行 + 快速操作卡片 + 系统数据概览 */
    static std::string renderIndex(int deptCount, int empCount,
                                   int tripCount, int pendCount);

    /* 个人信息页：查询表单（空工号时） */
    static std::string renderProfileForm();

    /* 个人信息页：完整档案展示 */
    static std::string renderProfile(const EmployeeData& emp,
                                     const TripStats& stats,
                                     const std::string& deptName,
                                     const std::vector<TripData>& recentTrips);

    /* 个人信息页：员工不存在提示 */
    static std::string renderProfileNotFound();

    /* 联系方式修改成功 */
    static std::string renderUpdateSuccess(const std::string& empId);

    /* 联系方式修改失败 */
    static std::string renderUpdateFail(const std::string& empId);

    /* 出差通知页：查询表单 */
    static std::string renderNotifForm();

    /* 出差通知页：通知列表 */
    static std::string renderNotifList(const std::vector<NotificationData>& notifs);

    /* 出差申请页：申请表 + 统计 */
    static std::string renderApplyForm(int totalApps, int pendingApps);

    /* 申请提交成功 */
    static std::string renderApplySuccess(const std::string& empId);

    /* 申请提交失败 */
    static std::string renderApplyFail(const std::string& message = "");

    /* 任务确认页：查询表单 + 概览 */
    static std::string renderTaskQueryForm(int totalTrips, int pendingTrips);

    /* 任务确认页：任务列表 */
    static std::string renderTaskList(const std::vector<TripData>& trips,
                                      const std::string& empId);

    /* 任务操作成功/失败 */
    static std::string renderTaskOpSuccess(const std::string& empId,
                                            const std::string& msg);
    static std::string renderTaskOpFail(const std::string& empId);
};

#endif
