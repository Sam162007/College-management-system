/* STUDENT MODULE */

void loadStudents(void) {
    if (!executeSQL("SELECT id,name,phone,year,course_id FROM student"))
        return;

    MYSQL_RES *result = mysql_store_result(conn);
    if (!result) {
        printf("%s\n", mysql_error(conn));
        return;
    }

    studentCount = 0;
    MYSQL_ROW row;

    while ((row = mysql_fetch_row(result)) != NULL &&
           studentCount < MAX_RECORDS) {
        Student *s = &students[studentCount++];

        s->id = atoi(row[0]);
        strcpy(s->name, row[1] ? row[1] : "");
        strcpy(s->phone, row[2] ? row[2] : "");
        s->year = row[3] ? atoi(row[3]) : 0;
        s->course_id = row[4] ? atoi(row[4]) : 0;
    }

    mysql_free_result(result);
}

void viewStudents(void) {
    if (studentCount == 0) {
        printf("\nNo students found.\n");
        return;
    }

    printf("\n%-8s %-25s %-15s %-10s %-12s\n",
           "ID", "Student Name", "Phone", "Year", "Course ID");

    for (int i = 0; i < studentCount; i++) {
        Student s = students[i];

        printf("%-8d %-25s %-15s %-10d %-12d\n",
               s.id, s.name, s.phone, s.year, s.course_id);
    }
}

void searchStudent(void) {
    int id = readInt("Enter student ID: ");

    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id) {
            Student s = students[i];

            printf("\nStudent found!\n");
            printf("ID: %d\nName: %s\nPhone: %s\n",
                   s.id, s.name, s.phone);
            printf("Year: %d\nCourse ID: %d\n",
                   s.year, s.course_id);
            return;
        }
    }

    printf("Student not found.\n");
}

void addStudent(void) {
    if (studentCount >= MAX_RECORDS) {
        printf("Student storage is full.\n");
        return;
    }

    Student s;
    char name[101], phone[21], query[500];

    s.id = readInt("Enter student ID: ");

    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == s.id) {
            printf("Student ID already exists.\n");
            return;
        }
    }

    printf("Enter student name: ");
    readLine(s.name, sizeof(s.name));

    printf("Enter phone: ");
    readLine(s.phone, sizeof(s.phone));

    s.year = readInt("Enter year of study: ");
    s.course_id = readInt("Enter course ID: ");

    if (!courseExists(s.course_id)) {
        printf("Course ID does not exist. Add the course first.\n");
        return;
    }

    escapeSQL(name, s.name);
    escapeSQL(phone, s.phone);

    snprintf(query, sizeof(query),
        "INSERT INTO student VALUES(%d,'%s','%s',%d,%d)",
        s.id, name, phone, s.year, s.course_id);

    if (executeSQL(query)) {
        students[studentCount++] = s;
        printf("Student added successfully!\n");
    }
}

void updateStudent(void) {
    int id = readInt("Enter student ID to update: ");
    int index = -1;

    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    int choice, number;
    char value[101], escaped[202], query[500];
    Student *s = &students[index];

    do {
        printf("\n--- UPDATE STUDENT ---\n");
        printf("1. Name\n");
        printf("2. Phone\n");
        printf("3. Year\n");
        printf("4. Course ID\n");
        printf("0. Done\n");

        choice = readInt("Choose field: ");

        switch (choice) {
            case 1:
                printf("Enter new name: ");
                readLine(value, sizeof(value));
                escapeSQL(escaped, value);

                snprintf(query, sizeof(query),
                         "UPDATE student SET name='%s' WHERE id=%d",
                         escaped, id);

                if (executeSQL(query))
                    strcpy(s->name, value);
                break;

            case 2:
                printf("Enter new phone: ");
                readLine(value, sizeof(value));
                escapeSQL(escaped, value);

                snprintf(query, sizeof(query),
                         "UPDATE student SET phone='%s' WHERE id=%d",
                         escaped, id);

                if (executeSQL(query))
                    strcpy(s->phone, value);
                break;

            case 3:
                number = readInt("Enter new year: ");

                snprintf(query, sizeof(query),
                         "UPDATE student SET year=%d WHERE id=%d",
                         number, id);

                if (executeSQL(query))
                    s->year = number;
                break;

            case 4:
                number = readInt("Enter new course ID: ");

                if (!courseExists(number)) {
                    printf("Course ID does not exist.\n");
                    break;
                }

                snprintf(query, sizeof(query),
                         "UPDATE student SET course_id=%d WHERE id=%d",
                         number, id);

                if (executeSQL(query))
                    s->course_id = number;
                break;

            case 0:
                printf("Update menu closed.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 0);
}

void deleteStudent(void) {
    int id = readInt("Enter student ID to delete: ");
    char query[200];
    int found = 0;

    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id) {
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Student not found.\n");
        return;
    }

    snprintf(query, sizeof(query),
             "DELETE FROM student WHERE id=%d", id);

    if (executeSQL(query)) {
        for (int i = 0; i < studentCount; i++) {
            if (students[i].id == id) {
                for (int j = i; j < studentCount - 1; j++)
                    students[j] = students[j + 1];

                studentCount--;
                break;
            }
        }
        printf("Student deleted successfully!\n");
    }
}

void studentMenu(void) {
    int choice;

    do {
        printf("\n========== STUDENT SERVICES ==========\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student by ID\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("0. Back\n");

        choice = readInt("Enter choice: ");

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 0: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
}