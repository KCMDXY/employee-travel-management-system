#include "trip_model.h"
#include <sstream>

// ============================================================
// 出差任务
// ============================================================

std::vector<TripData> TripModel::getTripsByEmpId(const std::string& empId) {
    std::vector<TripData> list;
    auto result = db.queryResult(
        "SELECT * FROM business_trip WHERE emp_id = '"
        + empId + "' ORDER BY trip_start_time DESC");
    for (auto& row : result) {
        TripData t;
        t.trip_id          = row["trip_id"];
        t.trip_location    = row["trip_location"];
        t.trip_start_time  = row["trip_start_time"];
        t.trip_end_time    = row["trip_end_time"];
        t.emp_id           = row["emp_id"];
        t.trip_description = row["trip_description"];
        t.trip_status      = row["trip_status"];
        list.push_back(t);
    }
    return list;
}

std::vector<TripData> TripModel::getAllTrips() {
    std::vector<TripData> list;
    auto result = db.queryResult(
        "SELECT bt.*, e.emp_name FROM business_trip bt "
        "JOIN employee e ON bt.emp_id = e.emp_id "
        "ORDER BY bt.trip_start_time DESC");
    for (auto& row : result) {
        TripData t;
        t.trip_id          = row["trip_id"];
        t.trip_location    = row["trip_location"];
        t.trip_start_time  = row["trip_start_time"];
        t.trip_end_time    = row["trip_end_time"];
        t.emp_id           = row["emp_id"];
        t.trip_description = row["trip_description"];
        t.trip_status      = row["trip_status"];
        t.emp_name         = row["emp_name"];
        list.push_back(t);
    }
    return list;
}

TripData TripModel::getTripById(const std::string& tripId) {
    auto result = db.queryResult(
        "SELECT * FROM business_trip WHERE trip_id = '" + tripId + "'");
    TripData t;
    if (!result.empty()) {
        auto& row = result[0];
        t.trip_id          = row["trip_id"];
        t.trip_location    = row["trip_location"];
        t.trip_start_time  = row["trip_start_time"];
        t.trip_end_time    = row["trip_end_time"];
        t.emp_id           = row["emp_id"];
        t.trip_description = row["trip_description"];
        t.trip_status      = row["trip_status"];
    }
    return t;
}

bool TripModel::addTrip(const TripData& trip) {
    return db.execute(
        "INSERT INTO business_trip (trip_id, emp_id, trip_location, "
        "trip_start_time, trip_end_time, trip_description, trip_status) "
        "VALUES ('" + trip.trip_id + "', '" + trip.emp_id + "', '"
        + trip.trip_location + "', '" + trip.trip_start_time + ":00', '"
        + trip.trip_end_time + ":00', '" + trip.trip_description
        + "', '待确认')");
}

bool TripModel::updateTrip(const TripData& trip) {
    return db.execute(
        "UPDATE business_trip SET emp_id = '" + trip.emp_id
        + "', trip_location = '" + trip.trip_location
        + "', trip_start_time = '" + trip.trip_start_time + ":00'"
        + ", trip_end_time = '" + trip.trip_end_time + ":00'"
        + ", trip_description = '" + trip.trip_description
        + "', trip_status = '" + trip.trip_status
        + "' WHERE trip_id = '" + trip.trip_id + "'");
}

bool TripModel::confirmTask(const std::string& tripId) {
    return db.execute(
        "UPDATE business_trip SET trip_status = '进行中' "
        "WHERE trip_id = '" + tripId + "'");
}

bool TripModel::completeTask(const std::string& tripId) {
    return db.execute(
        "UPDATE business_trip SET trip_status = '已完成' "
        "WHERE trip_id = '" + tripId + "'");
}

int TripModel::getTripCount() {
    auto r = db.queryResult("SELECT COUNT(*) as c FROM business_trip");
    return r.empty() ? 0 : std::stoi(r[0]["c"]);
}

int TripModel::getPendingTripCount() {
    auto r = db.queryResult(
        "SELECT COUNT(*) as c FROM business_trip WHERE trip_status = '待确认'");
    return r.empty() ? 0 : std::stoi(r[0]["c"]);
}

// ============================================================
// 出差申请
// ============================================================

std::vector<ApplicationData> TripModel::getAllApplications() {
    std::vector<ApplicationData> list;
    auto result = db.queryResult(
        "SELECT ta.*, e.emp_name, e.dept_id FROM trip_application ta "
        "JOIN employee e ON ta.emp_id = e.emp_id "
        "ORDER BY ta.app_submit_time DESC");
    for (auto& row : result) {
        ApplicationData a;
        a.app_id          = row["app_id"];
        a.emp_id          = row["emp_id"];
        a.app_location    = row["app_location"];
        a.app_start_time  = row["app_start_time"];
        a.app_end_time    = row["app_end_time"];
        a.app_reason      = row["app_reason"];
        a.app_status      = row["app_status"];
        a.app_opinion     = row["app_opinion"];
        a.app_submit_time = row["app_submit_time"];
        a.emp_name        = row["emp_name"];
        a.dept_id         = row["dept_id"];
        list.push_back(a);
    }
    return list;
}

bool TripModel::submitApplication(const std::string& empId,
                                   const std::string& location,
                                   const std::string& startTime,
                                   const std::string& endTime,
                                   const std::string& reason) {
    // 生成申请编号：APP_YYYYMMDDHHMM_工号
    std::string appId = "APP_"
        + startTime.substr(0, 4) + startTime.substr(5, 2)
        + startTime.substr(8, 2) + startTime.substr(11, 2)
        + startTime.substr(14, 2) + "_" + empId;

    // 替换 T 为空格以兼容 MySQL DATETIME 格式
    std::string sqlStart = startTime;
    std::string sqlEnd = endTime;
    for (auto& c : sqlStart) { if (c == 'T') c = ' '; }
    for (auto& c : sqlEnd) { if (c == 'T') c = ' '; }

    return db.execute(
        "INSERT INTO trip_application (app_id, emp_id, app_location, "
        "app_start_time, app_end_time, app_reason, app_status, app_submit_time) "
        "VALUES ('" + appId + "', '" + empId + "', '" + location + "', '"
        + sqlStart + ":00', '" + sqlEnd + ":00', '"
        + reason + "', '待审批', NOW())");
}

bool TripModel::approveApplication(const std::string& appId,
                                    const std::string& status) {
    return db.execute(
        "UPDATE trip_application SET app_status = '"
        + status + "' WHERE app_id = '" + appId + "'");
}

int TripModel::getPendingAppCount() {
    auto r = db.queryResult(
        "SELECT COUNT(*) as c FROM trip_application WHERE app_status = '待审批'");
    return r.empty() ? 0 : std::stoi(r[0]["c"]);
}

int TripModel::getTotalAppCount() {
    auto r = db.queryResult("SELECT COUNT(*) as c FROM trip_application");
    return r.empty() ? 0 : std::stoi(r[0]["c"]);
}

// ============================================================
// 出差通知
// ============================================================

std::vector<NotificationData> TripModel::getNotificationsByEmpId(const std::string& empId) {
    std::vector<NotificationData> list;
    auto result = db.queryResult(
        "SELECT tn.*, bt.trip_location, bt.trip_start_time "
        "FROM trip_notification tn "
        "JOIN business_trip bt ON tn.trip_id = bt.trip_id "
        "WHERE bt.emp_id = '" + empId + "' "
        "ORDER BY tn.notify_send_time DESC");
    for (auto& row : result) {
        NotificationData n;
        n.notify_id         = row["notify_id"];
        n.trip_id           = row["trip_id"];
        n.notify_content    = row["notify_content"];
        n.notify_send_time  = row["notify_send_time"];
        n.notify_read_status = row["notify_read_status"];
        n.trip_location     = row["trip_location"];
        n.trip_start_time   = row["trip_start_time"];
        list.push_back(n);
    }
    return list;
}

bool TripModel::markNotificationRead(const std::string& notifyId) {
    return db.execute(
        "UPDATE trip_notification SET notify_read_status = 1 "
        "WHERE notify_id = '" + notifyId + "'");
}
