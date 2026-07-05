import mysql.connector

conn = mysql.connector.connect(
    host='localhost',
    user='root',
    password='123456',
    database='business_trip_system'
)

cursor = conn.cursor()

triggers = [
    """
    CREATE TRIGGER trg_employee_delete_cascade
    BEFORE DELETE ON employee
    FOR EACH ROW
    BEGIN
        UPDATE department SET dept_manager = NULL WHERE dept_manager = OLD.emp_id;
    END
    """,
    """
    CREATE TRIGGER trg_application_approved_create_trip
    AFTER UPDATE ON trip_application
    FOR EACH ROW
    BEGIN
        IF NEW.app_status = '已批准' AND OLD.app_status != '已批准' THEN
            INSERT INTO business_trip (trip_id, trip_location, trip_start_time, trip_end_time, emp_id, trip_description, trip_status)
            VALUES (
                CONCAT('TRIP_', DATE_FORMAT(NOW(), '%Y%m%d%H%i%s'), '_', NEW.emp_id),
                NEW.app_location,
                NEW.app_start_time,
                NEW.app_end_time,
                NEW.emp_id,
                NEW.app_reason,
                '待确认'
            );
        END IF;
    END
    """,
    """
    CREATE TRIGGER trg_trip_create_notification
    AFTER INSERT ON business_trip
    FOR EACH ROW
    BEGIN
        INSERT INTO trip_notification (notify_id, trip_id, notify_content, notify_send_time, notify_read_status)
        VALUES (
            CONCAT('NOTIFY_', DATE_FORMAT(NOW(), '%Y%m%d%H%i%s')),
            NEW.trip_id,
            CONCAT('您有新的出差任务：前往', NEW.trip_location, '，时间：', DATE_FORMAT(NEW.trip_start_time, '%Y-%m-%d %H:%i'), ' 至 ', DATE_FORMAT(NEW.trip_end_time, '%Y-%m-%d %H:%i')),
            NOW(),
            0
        );
    END
    """
]

for trigger in triggers:
    try:
        cursor.execute(trigger)
        conn.commit()
        print("Trigger created successfully")
    except Exception as e:
        print(f"Error creating trigger: {e}")

cursor.close()
conn.close()
