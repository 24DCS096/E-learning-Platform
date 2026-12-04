/*
  Learnova E-Learning Platform - C++ console backend
  Database: MySQL (schema provided in elearning.sql)

  Build on Ubuntu/Debian:
    sudo apt install g++ default-libmysqlclient-dev
    g++ elearning.cpp -o elearning $(mysql_config --cflags --libs)

  Before running:
    1. Execute elearning.sql in MySQL.
    2. Set DB_USER / DB_PASSWORD below to your MySQL credentials.
    3. Run: ./elearning

  This console backend demonstrates course listing and student enrollment.
  The static website files are a separate front-end; connect them to an HTTP
  API (for example, a C++ REST server) to make browser actions persistent.
*/
#include <iostream>
#include <string>
#include <limits>
#include <mysql/mysql.h>

const char* DB_HOST = "localhost";
const char* DB_USER = "root";
const char* DB_PASSWORD = "YOUR_MYSQL_PASSWORD";
const char* DB_NAME = "elearning";

bool executeQuery(MYSQL* connection, const std::string& query) {
    if (mysql_query(connection, query.c_str()) != 0) {
        std::cerr << "Database error: " << mysql_error(connection) << '\n';
        return false;
    }
    return true;
}

void listCourses(MYSQL* connection) {
    const std::string query =
        "SELECT course_id, title, category, level, price FROM courses "
        "WHERE status='active' ORDER BY course_id";
    if (!executeQuery(connection, query)) return;

    MYSQL_RES* result = mysql_store_result(connection);
    if (!result) {
        std::cerr << "Could not read courses: " << mysql_error(connection) << '\n';
        return;
    }

    std::cout << "\n--- AVAILABLE COURSES ---\n";
    MYSQL_ROW row;
    while ((row = mysql_fetch_row(result))) {
        std::cout << "ID: " << row[0] << " | " << row[1]
                  << " | Category: " << row[2]
                  << " | Level: " << row[3]
                  << " | Price: " << row[4] << '\n';
    }
    mysql_free_result(result);
}

void registerStudent(MYSQL* connection) {
    std::string name, email, password, courseId;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Student name: ";
    std::getline(std::cin, name);
    std::cout << "Email: ";
    std::getline(std::cin, email);
    std::cout << "Password (demo only; use password hashing in production): ";
    std::getline(std::cin, password);
    std::cout << "Course ID: ";
    std::getline(std::cin, courseId);

    if (name.empty() || email.empty() || password.empty() || courseId.empty()) {
        std::cout << "All fields are required.\n";
        return;
    }

    // Escape user input before placing it in SQL strings.
    auto escape = [connection](const std::string& value) {
        std::string safe(value.size() * 2 + 1, '\0');
        unsigned long length = mysql_real_escape_string(
            connection, &safe[0], value.c_str(),
            static_cast<unsigned long>(value.size()));
        safe.resize(length);
        return safe;
    };

    const std::string safeName = escape(name);
    const std::string safeEmail = escape(email);
    const std::string safePassword = escape(password);
    const std::string safeCourseId = escape(courseId);

    std::string userQuery =
        "INSERT INTO users (full_name,email,password_hash,role) VALUES ('" +
        safeName + "','" + safeEmail + "','" + safePassword + "','student')";

    if (!executeQuery(connection, userQuery)) {
        std::cout << "Could not create student. The email may already be registered.\n";
        return;
    }

    const unsigned long long studentId = mysql_insert_id(connection);
    std::string enrollmentQuery =
        "INSERT INTO enrollments (student_id,course_id,status) VALUES (" +
        std::to_string(studentId) + "," + safeCourseId + ",'enrolled')";

    if (executeQuery(connection, enrollmentQuery)) {
        std::cout << "Student registered and enrolled successfully. Student ID: "
                  << studentId << '\n';
    } else {
        std::cout << "Student created, but enrollment failed. Check the course ID.\n";
    }
}

void listEnrollments(MYSQL* connection) {
    const std::string query =
        "SELECT u.full_name, c.title, e.enrolled_at, e.status "
        "FROM enrollments e JOIN users u ON e.student_id=u.user_id "
        "JOIN courses c ON e.course_id=c.course_id ORDER BY e.enrolled_at DESC";
    if (!executeQuery(connection, query)) return;

    MYSQL_RES* result = mysql_store_result(connection);
    if (!result) {
        std::cerr << "Could not read enrollments: " << mysql_error(connection) << '\n';
        return;
    }

    std::cout << "\n--- STUDENT ENROLLMENTS ---\n";
    MYSQL_ROW row;
    while ((row = mysql_fetch_row(result))) {
        std::cout << row[0] << " | " << row[1] << " | "
                  << (row[2] ? row[2] : "N/A") << " | "
                  << row[3] << '\n';
    }
    mysql_free_result(result);
}

int main() {
    MYSQL* connection = mysql_init(nullptr);
    if (!connection) {
        std::cerr << "Could not initialize MySQL client.\n";
        return 1;
    }

    if (!mysql_real_connect(connection, DB_HOST, DB_USER, DB_PASSWORD,
                            DB_NAME, 3306, nullptr, 0)) {
        std::cerr << "Connection failed: " << mysql_error(connection) << '\n';
        mysql_close(connection);
        return 1;
    }

    std::cout << "====================================\n"
              << "       LEARNOVA E-LEARNING SYSTEM\n"
              << "====================================\n";

    int choice = 0;
    do {
        std::cout << "\n1. View courses\n2. Register student and enroll\n"
                  << "3. View enrollments\n0. Exit\nChoose: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            choice = -1;
        }

        switch (choice) {
            case 1: listCourses(connection); break;
            case 2: registerStudent(connection); break;
            case 3: listEnrollments(connection); break;
            case 0: std::cout << "Goodbye!\n"; break;
            default: std::cout << "Invalid option. Try again.\n";
        }
    } while (choice != 0);

    mysql_close(connection);
    return 0;
}
