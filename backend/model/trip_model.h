#ifndef TRIP_MODEL_H
#define TRIP_MODEL_H

#include "../database.h"
#include <string>
#include <vector>

/* ======================== Model：出差业务模型 ======================== */

// 出差任务数据结构
struct TripData {
    std::string trip_id, trip_location, trip_start_time;
    std::string trip_end_time, emp_id, trip_description, trip_status;
    std::string emp_name; // JOIN 员工姓名
};

// 出差申请数据结构
struct ApplicationData {
    std::string app_id, emp_id, app_location, app_start_time;
    std::string app_end_time, app_reason, app_status;
    std::string app_opinion, app_submit_time;
    std::string emp_name, dept_id; // JOIN 字段
};

// 出差通知数据结构
struct NotificationData {
    std::string notify_id, trip_id, notify_content;
    std::string notify_send_time, notify_read_status;
    std::string trip_location, trip_start_time; // JOIN 字段
};

class TripModel {
public:
    /* ----- 出差任务 ----- */
    std::vector<TripData> getTripsByEmpId(const std::string& empId);
    std::vector<TripData> getAllTrips();
    TripData getTripById(const std::string& tripId);
    bool addTrip(const TripData& trip);
    bool updateTrip(const TripData& trip);
    bool confirmTask(const std::string& tripId);
    bool completeTask(const std::string& tripId);
    int getTripCount();
    int getPendingTripCount();

    /* ----- 出差申请 ----- */
    std::vector<ApplicationData> getAllApplications();
    bool submitApplication(const std::string& empId,
                           const std::string& location,
                           const std::string& startTime,
                           const std::string& endTime,
                           const std::string& reason);
    bool approveApplication(const std::string& appId, const std::string& status);
    int getPendingAppCount();
    int getTotalAppCount();

    /* ----- 出差通知 ----- */
    std::vector<NotificationData> getNotificationsByEmpId(const std::string& empId);
    bool markNotificationRead(const std::string& notifyId);
};

#endif
