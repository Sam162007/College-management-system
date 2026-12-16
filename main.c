
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

#define MAX_RECORDS 200

MYSQL *conn;

/* Structures */
typedef struct {
    int id, dept_id, age;
    char name[51], address[101], post[31], phone[11];
    double salary;
} Employee;

typedef struct {
    int id, duration_months, teacher_id;
    char name[51];
    double fees;
} Course;

typedef struct {
    int id, year, course_id;
    char name[51], phone[11];
} Student;

/* Shared arrays */
Employee employees[MAX_RECORDS];
Course courses[MAX_RECORDS];
Student students[MAX_RECORDS];

int employeeCount = 0;
int courseCount = 0;
int studentCount = 0;

/* Function declarations */
void clearInput(void);
void readLine(char *buffer, int size);
int readInt(const char *message);
double readDouble(const char *message);
int executeSQL(const char *query);
void escapeSQL(char *destination, const char *source);

void connectDB(void);
void loadEmployees(void);
void loadCourses(void);
void loadStudents(void);

int employeeExists(int id);
int courseExists(int id);

void employeeMenu(void);
void courseMenu(void);
void studentMenu(void);

/* Shared input functions */
void clearInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}
void readLine(char *buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}
int readInt(const char *message) {
    int value;
    printf("%s", message);

    while (scanf("%d", &value) != 1) {
        printf("Invalid input. Enter a number: ");
        clearInput();
    }

    clearInput();
    return value;
}
double readDouble(const char *message) {
    double value;
    printf("%s", message);

    while (scanf("%lf", &value) != 1) {
        printf("Invalid input. Enter a number: ");
        clearInput();
    }
    clearInput();
    return value;
}
/* Escape strings before placing them in SQL queries */
void escapeSQL(char *destination, const char *source) {
    mysql_real_escape_string(conn, destination, source,
                             (unsigned long)strlen(source));
}
/* Execute SQL and display errors */
int executeSQL(const char *query) {
    if (mysql_query(conn, query) != 0) {
        printf("Database error: %s\n", mysql_error(conn));
        return 0;
    }
    return 1;
}
/* Database connection */
void connectDB(void) {
    conn = mysql_init(NULL);

    if (conn == NULL) {
        printf("MySQL initialization failed.\n");
        exit(1);
    }

    if (mysql_real_connect(conn, "127.0.0.1",
                           "collegeuser", "college123",
                           "college", 3306, NULL, 0) == NULL) {
        printf("Connection failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        exit(1);
    }

    printf("\nConnected to College database successfully!\n");
}
/* Include service files in this exact order */
#include "employee.c"
#include "course.c"
#include "student.c"

/* Main Administration menu */
int main(void) {
    int choice;

    connectDB();

    loadEmployees();
    loadCourses();
    loadStudents();

    do {
        printf("\n========== COLLEGE MANAGEMENT SYSTEM ==========\n");
        printf("1. Employee Services\n");
        printf("2. Course Services\n");
        printf("3. Student Services\n");
        printf("0. Exit\n");

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:
                employeeMenu();
                break;

            case 2:
                courseMenu();
                break;

            case 3:
                studentMenu();
                break;

            case 0:
                printf("\nThank you for using the system!\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice != 0);

    mysql_close(conn);
    return 0;
}
