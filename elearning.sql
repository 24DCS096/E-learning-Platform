-- Learnova E-Learning Platform database
-- MySQL 8.0+
CREATE DATABASE IF NOT EXISTS elearning
  CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
USE elearning;

CREATE TABLE IF NOT EXISTS users (
  user_id INT AUTO_INCREMENT PRIMARY KEY,
  full_name VARCHAR(120) NOT NULL,
  email VARCHAR(190) NOT NULL UNIQUE,
  password_hash VARCHAR(255) NOT NULL,
  role ENUM('student','instructor','admin') NOT NULL DEFAULT 'student',
  created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS courses (
  course_id INT AUTO_INCREMENT PRIMARY KEY,
  title VARCHAR(180) NOT NULL,
  category VARCHAR(80) NOT NULL,
  level ENUM('Beginner','Intermediate','Advanced','All levels') DEFAULT 'Beginner',
  description TEXT,
  price DECIMAL(10,2) NOT NULL DEFAULT 0.00,
  instructor_id INT NULL,
  status ENUM('active','draft','archived') NOT NULL DEFAULT 'active',
  created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  CONSTRAINT fk_course_instructor FOREIGN KEY (instructor_id)
    REFERENCES users(user_id) ON DELETE SET NULL
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS enrollments (
  enrollment_id INT AUTO_INCREMENT PRIMARY KEY,
  student_id INT NOT NULL,
  course_id INT NOT NULL,
  status ENUM('enrolled','in_progress','completed','cancelled') DEFAULT 'enrolled',
  progress_percent TINYINT UNSIGNED NOT NULL DEFAULT 0,
  enrolled_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  completed_at TIMESTAMP NULL,
  CONSTRAINT fk_enrollment_student FOREIGN KEY (student_id)
    REFERENCES users(user_id) ON DELETE CASCADE,
  CONSTRAINT fk_enrollment_course FOREIGN KEY (course_id)
    REFERENCES courses(course_id) ON DELETE CASCADE,
  CONSTRAINT uq_student_course UNIQUE (student_id, course_id),
  CONSTRAINT chk_progress CHECK (progress_percent <= 100)
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS lessons (
  lesson_id INT AUTO_INCREMENT PRIMARY KEY,
  course_id INT NOT NULL,
  title VARCHAR(180) NOT NULL,
  lesson_order INT NOT NULL,
  video_url VARCHAR(500),
  content TEXT,
  duration_minutes SMALLINT UNSIGNED DEFAULT 0,
  CONSTRAINT fk_lesson_course FOREIGN KEY (course_id)
    REFERENCES courses(course_id) ON DELETE CASCADE,
  CONSTRAINT uq_course_lesson_order UNIQUE (course_id, lesson_order)
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS reviews (
  review_id INT AUTO_INCREMENT PRIMARY KEY,
  student_id INT NOT NULL,
  course_id INT NOT NULL,
  rating TINYINT UNSIGNED NOT NULL,
  review_text TEXT,
  created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  CONSTRAINT fk_review_student FOREIGN KEY (student_id)
    REFERENCES users(user_id) ON DELETE CASCADE,
  CONSTRAINT fk_review_course FOREIGN KEY (course_id)
    REFERENCES courses(course_id) ON DELETE CASCADE,
  CONSTRAINT chk_rating CHECK (rating BETWEEN 1 AND 5),
  CONSTRAINT uq_student_review UNIQUE (student_id, course_id)
) ENGINE=InnoDB;

-- Sample course catalogue
INSERT INTO courses (title, category, level, description, price) VALUES
('Web Development (Full Stack)','Programming','Beginner','Build responsive websites with HTML, CSS, JavaScript and backend tools.',1999.00),
('Python Programming','Programming','Beginner','Learn Python fundamentals through practical coding exercises.',1499.00),
('Data Science with Python','Data Science','Intermediate','Explore data analysis, visualization and predictive models.',2499.00),
('Artificial Intelligence','Data Science','Intermediate','Understand machine learning concepts and AI applications.',2999.00),
('UI/UX Design','Design','All levels','Design user-friendly interfaces, wireframes and prototypes.',1799.00),
('Digital Marketing','Business','Beginner','Learn SEO, social media strategy and digital campaigns.',1299.00);
