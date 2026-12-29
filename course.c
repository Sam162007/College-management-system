
/* COURSE MODULE */

int courseExists(int id) {
    for (int i = 0; i < courseCount; i++) {
        if (courses[i].id == id)
            return 1;
    }
    return 0;
}

void loadCourses(void) {
    if (!executeSQL("SELECT id,name,duration_months,fees,teacher_id FROM course"))
        return;

    MYSQL_RES *result = mysql_store_result(conn);
    if (!result) {
        printf("%s\n", mysql_error(conn));
        return;
    }

    courseCount = 0;
    MYSQL_ROW row;

    while ((row = mysql_fetch_row(result)) != NULL &&
           courseCount < MAX_RECORDS) {
        Course *c = &courses[courseCount++];

        c->id = atoi(row[0]);
        strcpy(c->name, row[1] ? row[1] : "");
        c->duration_months = row[2] ? atoi(row[2]) : 0;
        c->fees = row[3] ? atof(row[3]) : 0;
        c->teacher_id = row[4] ? atoi(row[4]) : 0;
    }

    mysql_free_result(result);
}

void viewCourses(void) {
    if (courseCount == 0) {
        printf("\nNo courses found.\n");
        return;
    }

    printf("\n%-8s %-25s %-15s %-12s %-12s\n",
           "ID", "Course Name", "Duration", "Fees", "Teacher ID");

    for (int i = 0; i < courseCount; i++) {
        Course c = courses[i];

        printf("%-8d %-25s %-15d %-12.2f %-12d\n",
               c.id, c.name, c.duration_months,
               c.fees, c.teacher_id);
    }
}

void searchCourse(void) {
    int id = readInt("Enter course ID: ");

    for (int i = 0; i < courseCount; i++) {
        if (courses[i].id == id) {
            Course c = courses[i];

            printf("\nCourse found!\n");
            printf("ID: %d\nName: %s\nDuration: %d months\n",
                   c.id, c.name, c.duration_months);
            printf("Fees: %.2f\nTeacher ID: %d\n",
                   c.fees, c.teacher_id);
            return;
        }
    }

    printf("Course not found.\n");
}

void addCourse(void) {
    if (courseCount >= MAX_RECORDS) {
        printf("Course storage is full.\n");
        return;
    }

    Course c;
    char name[101], query[500];

    c.id = readInt("Enter course ID: ");

    if (courseExists(c.id)) {
        printf("Course ID already exists.\n");
        return;
    }

    printf("Enter course name: ");
    readLine(c.name, sizeof(c.name));

    c.duration_months = readInt("Enter duration in months: ");
    c.fees = readDouble("Enter course fees: ");
    c.teacher_id = readInt("Enter teacher employee ID: ");

    if (!employeeExists(c.teacher_id)) {
        printf("Teacher employee ID does not exist. Add the employee first.\n");
        return;
    }

    escapeSQL(name, c.name);

    snprintf(query, sizeof(query),
        "INSERT INTO course VALUES(%d,'%s',%d,%.2f,%d)",
        c.id, name, c.duration_months, c.fees, c.teacher_id);

    if (executeSQL(query)) {
        courses[courseCount++] = c;
        printf("Course added successfully!\n");
    }
}

void updateCourse(void) {
    int id = readInt("Enter course ID to update: ");
    int index = -1;

    for (int i = 0; i < courseCount; i++) {
        if (courses[i].id == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Course not found.\n");
        return;
    }

    int choice, number;
    double amount;
    char value[101], escaped[202], query[500];
    Course *c = &courses[index];

    do {
        printf("\n--- UPDATE COURSE ---\n");
        printf("1. Course Name\n");
        printf("2. Duration\n");
        printf("3. Fees\n");
        printf("4. Teacher ID\n");
        printf("0. Done\n");

        choice = readInt("Choose field: ");

        switch (choice) {
            case 1:
                printf("Enter new course name: ");
                readLine(value, sizeof(value));
                escapeSQL(escaped, value);

                snprintf(query, sizeof(query),
                         "UPDATE course SET name='%s' WHERE id=%d",
                         escaped, id);

                if (executeSQL(query))
                    strcpy(c->name, value);
                break;

            case 2:
                number = readInt("Enter new duration in months: ");

                snprintf(query, sizeof(query),
                         "UPDATE course SET duration_months=%d WHERE id=%d",
                         number, id);

                if (executeSQL(query))
                    c->duration_months = number;
                break;

            case 3:
                amount = readDouble("Enter new fees: ");

                snprintf(query, sizeof(query),
                         "UPDATE course SET fees=%.2f WHERE id=%d",
                         amount, id);

                if (executeSQL(query))
                    c->fees = amount;
                break;

            case 4:
                number = readInt("Enter new teacher employee ID: ");

                if (!employeeExists(number)) {
                    printf("Teacher employee ID does not exist.\n");
                    break;
                }

                snprintf(query, sizeof(query),
                         "UPDATE course SET teacher_id=%d WHERE id=%d",
                         number, id);

                if (executeSQL(query))
                    c->teacher_id = number;
                break;

            case 0:
                printf("Update menu closed.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 0);
}

void deleteCourse(void) {
    int id = readInt("Enter course ID to delete: ");
    char query[200];

    if (!courseExists(id)) {
        printf("Course not found.\n");
        return;
    }

    snprintf(query, sizeof(query),
             "DELETE FROM course WHERE id=%d", id);

    if (executeSQL(query)) {
        for (int i = 0; i < courseCount; i++) {
            if (courses[i].id == id) {
                for (int j = i; j < courseCount - 1; j++)
                    courses[j] = courses[j + 1];

                courseCount--;
                break;
            }
        }
        printf("Course deleted successfully!\n");
    }
}

void courseMenu(void) {
    int choice;

    do {
        printf("\n========== COURSE SERVICES ==========\n");
        printf("1. Add Course\n");
        printf("2. View All Courses\n");
        printf("3. Search Course by ID\n");
        printf("4. Update Course\n");
        printf("5. Delete Course\n");
        printf("0. Back\n");

        choice = readInt("Enter choice: ");

        switch (choice) {
            case 1: addCourse(); break;
            case 2: viewCourses(); break;
            case 3: searchCourse(); break;
            case 4: updateCourse(); break;
            case 5: deleteCourse(); break;
            case 0: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
}
 