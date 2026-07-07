USE business_trip_system;

SET FOREIGN_KEY_CHECKS = 0;
DELETE FROM trip_notification;
DELETE FROM business_trip;
DELETE FROM trip_application;
DELETE FROM employee;
DELETE FROM department;
SET FOREIGN_KEY_CHECKS = 1;

INSERT INTO department (dept_id, dept_name) VALUES
('D001', '技术部'),
('D002', '市场部'),
('D003', '人事部');

INSERT INTO employee (emp_id, emp_name, emp_gender, dept_id, emp_position, emp_id_card, emp_salary_account, emp_business_card, emp_phone, emp_address, emp_email) VALUES
('E001', '张三', '男', 'D001', '高级工程师', '110101199001011234', '6222021234567890123', '9558801234567890', '13800138001', '北京市海淀区中关村大街1号', 'zhangsan@company.com'),
('E002', '李四', '女', 'D002', '市场经理', '110101199202022345', '6222021234567890124', '9558801234567891', '13800138002', '北京市朝阳区建国路88号', 'lisi@company.com'),
('E003', '王五', '男', 'D003', '人事主管', '110101199103033456', '6222021234567890125', '9558801234567892', '13800138003', '北京市西城区西直门外大街1号', 'wangwu@company.com'),
('E004', '赵六', '女', 'D001', '软件工程师', '110101199304044567', '6222021234567890126', '9558801234567893', '13800138004', '北京市东城区王府井大街1号', 'zhaoliu@company.com'),
('E005', '钱七', '男', 'D002', '销售代表', '110101199405055678', '6222021234567890127', '9558801234567894', '13800138005', '北京市丰台区丰台路1号', 'qianqi@company.com');

UPDATE department SET dept_manager = 'E001' WHERE dept_id = 'D001';
UPDATE department SET dept_manager = 'E002' WHERE dept_id = 'D002';
UPDATE department SET dept_manager = 'E003' WHERE dept_id = 'D003';

INSERT INTO business_trip (trip_id, trip_location, trip_start_time, trip_end_time, emp_id, trip_description, trip_status) VALUES
('TRIP_20240115090000_E001', '上海', '2024-01-15 09:00:00', '2024-01-18 18:00:00', 'E001', '参加技术研讨会', '已完成');
SELECT SLEEP(1);
INSERT INTO business_trip (trip_id, trip_location, trip_start_time, trip_end_time, emp_id, trip_description, trip_status) VALUES
('TRIP_20240220100000_E002', '广州', '2024-02-20 10:00:00', '2024-02-23 18:00:00', 'E002', '客户拜访', '进行中');



INSERT INTO trip_application (app_id, emp_id, app_location, app_start_time, app_end_time, app_reason, app_status, app_opinion, app_approval_time) VALUES
('APP_20240108100000_E001', 'E001', '上海', '2024-01-15 09:00:00', '2024-01-18 18:00:00', '参加技术研讨会，学习最新技术', '已批准', '同意出差', '2024-01-09 10:00:00'),
('APP_20240301090000_E004', 'E004', '深圳', '2024-03-10 09:00:00', '2024-03-12 18:00:00', '客户技术支持', '待审批', NULL, NULL);
