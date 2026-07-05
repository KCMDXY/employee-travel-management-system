CREATE DATABASE IF NOT EXISTS business_trip_system DEFAULT CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

USE business_trip_system;

DROP TABLE IF EXISTS trip_notification;
DROP TABLE IF EXISTS business_trip;
DROP TABLE IF EXISTS trip_application;
ALTER TABLE department DROP FOREIGN KEY IF EXISTS fk_dept_manager;
DROP TABLE IF EXISTS employee;
DROP TABLE IF EXISTS department;

CREATE TABLE department (
    dept_id VARCHAR(20) PRIMARY KEY COMMENT '部门编号',
    dept_name VARCHAR(50) NOT NULL COMMENT '部门名称',
    dept_manager VARCHAR(20) COMMENT '部门负责人工号',
    UNIQUE KEY uk_dept_name (dept_name)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='部门表';

CREATE TABLE employee (
    emp_id VARCHAR(20) PRIMARY KEY COMMENT '工号',
    emp_name VARCHAR(50) NOT NULL COMMENT '姓名',
    emp_gender VARCHAR(10) NOT NULL COMMENT '性别',
    dept_id VARCHAR(20) COMMENT '部门编号',
    emp_position VARCHAR(50) NOT NULL COMMENT '职位',
    emp_id_card VARCHAR(18) COMMENT '身份证号',
    emp_salary_account VARCHAR(50) NOT NULL COMMENT '薪资账号',
    emp_business_card VARCHAR(50) COMMENT '公务卡号',
    emp_phone VARCHAR(20) COMMENT '联系电话',
    emp_address VARCHAR(200) COMMENT '家庭住址',
    emp_email VARCHAR(100) COMMENT '邮箱',
    FOREIGN KEY (dept_id) REFERENCES department(dept_id) ON DELETE SET NULL ON UPDATE CASCADE,
    UNIQUE KEY uk_id_card (emp_id_card)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='员工表';

ALTER TABLE department ADD CONSTRAINT fk_dept_manager FOREIGN KEY (dept_manager) REFERENCES employee(emp_id) ON DELETE SET NULL ON UPDATE CASCADE;

CREATE TABLE business_trip (
    trip_id VARCHAR(30) PRIMARY KEY COMMENT '出差编号',
    trip_location VARCHAR(100) NOT NULL COMMENT '出差地点',
    trip_start_time DATETIME NOT NULL COMMENT '出差开始时间',
    trip_end_time DATETIME NOT NULL COMMENT '出差结束时间',
    emp_id VARCHAR(20) NOT NULL COMMENT '出差人工号',
    trip_description TEXT COMMENT '任务描述',
    trip_status VARCHAR(20) NOT NULL DEFAULT '待确认' COMMENT '任务状态：待确认/进行中/已完成',
    FOREIGN KEY (emp_id) REFERENCES employee(emp_id) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='出差任务表';

CREATE TABLE trip_application (
    app_id VARCHAR(30) PRIMARY KEY COMMENT '申请编号',
    emp_id VARCHAR(20) NOT NULL COMMENT '申请人工号',
    app_location VARCHAR(100) NOT NULL COMMENT '出差地点',
    app_start_time DATETIME NOT NULL COMMENT '申请出差开始时间',
    app_end_time DATETIME NOT NULL COMMENT '申请出差结束时间',
    app_reason TEXT NOT NULL COMMENT '申请理由',
    app_status VARCHAR(20) NOT NULL DEFAULT '待审批' COMMENT '申请状态：待审批/已批准/已拒绝',
    app_opinion TEXT COMMENT '审批意见',
    app_approval_time DATETIME COMMENT '审批时间',
    app_submit_time DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '提交时间',
    FOREIGN KEY (emp_id) REFERENCES employee(emp_id) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='出差申请表';

CREATE TABLE trip_notification (
    notify_id VARCHAR(30) PRIMARY KEY COMMENT '通知编号',
    trip_id VARCHAR(30) NOT NULL COMMENT '出差编号',
    notify_content TEXT NOT NULL COMMENT '通知内容',
    notify_send_time DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '发送时间',
    notify_read_status TINYINT NOT NULL DEFAULT 0 COMMENT '阅读状态：0未阅读/1已阅读',
    FOREIGN KEY (trip_id) REFERENCES business_trip(trip_id) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='出差通知表';
