CREATE DATABASE IF NOT EXISTS certificatedb;

USE certificatedb;

-- 1. Students Table
CREATE TABLE IF NOT EXISTS students (
    student_id INT AUTO_INCREMENT PRIMARY KEY,
    student_name VARCHAR(100) NOT NULL,
    roll_number VARCHAR(30) UNIQUE,
    email VARCHAR(100)
);

-- 2. Certificate Types Table
CREATE TABLE IF NOT EXISTS certificate_types (
    type_id INT AUTO_INCREMENT PRIMARY KEY,
    type_name VARCHAR(100) NOT NULL UNIQUE
);

-- 3. Certificates Table
CREATE TABLE IF NOT EXISTS certificates (
    certificate_id INT AUTO_INCREMENT PRIMARY KEY,
    certificate_number VARCHAR(50) UNIQUE NULL,
    student_id INT NOT NULL,
    type_id INT NOT NULL,
    description TEXT,
    issue_date DATE NOT NULL,

    FOREIGN KEY (student_id)
        REFERENCES students(student_id),

    FOREIGN KEY (type_id)
        REFERENCES certificate_types(type_id)
);

-- 4. Insert Default Certificate Types
INSERT IGNORE INTO certificate_types (type_name)
VALUES
('Achievement Certificate'),
('Participation Certificate'),
('Course Completion Certificate'),
('Appreciation Certificate'),
('Internship Certificate');

-- 5. Verify Database Tables
SHOW TABLES;

-- 6. Verify Certificate Types
SELECT * FROM certificate_types
ORDER BY type_id;