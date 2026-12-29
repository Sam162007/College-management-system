
/* EMPLOYEE MODULE */

int employeeExists(int id) {
    for (int i = 0; i < employeeCount; i++) {
        if (employees[i].id == id)
            return 1;
    }
    return 0;
}

void loadEmployees(void) {
    if (!executeSQL("SELECT id,name,dept_id,address,post,age,salary,phone FROM employee"))
        return;

    MYSQL_RES *result = mysql_store_result(conn);
    if (!result) {
        printf("%s\n", mysql_error(conn));
        return;
    }

    employeeCount = 0;
    MYSQL_ROW row;

    while ((row = mysql_fetch_row(result)) != NULL &&
           employeeCount < MAX_RECORDS) {
        Employee *e = &employees[employeeCount++];

        e->id = atoi(row[0]);
        strcpy(e->name, row[1] ? row[1] : "");
        e->dept_id = row[2] ? atoi(row[2]) : 0;
        strcpy(e->address, row[3] ? row[3] : "");
        strcpy(e->post, row[4] ? row[4] : "");
        e->age = row[5] ? atoi(row[5]) : 0;
        e->salary = row[6] ? atof(row[6]) : 0;
        strcpy(e->phone, row[7] ? row[7] : "");
    }

    mysql_free_result(result);
}

void viewEmployees(void) {
    if (employeeCount == 0) {
        printf("\nNo employees found.\n");
        return;
    }

    printf("\n%-6s %-20s %-8s %-15s %-12s %-5s %-12s %-12s\n",
           "ID", "Name", "Dept", "Address", "Post",
           "Age", "Salary", "Phone");

    for (int i = 0; i < employeeCount; i++) {
        Employee e = employees[i];

        printf("%-6d %-20s %-8d %-15s %-12s %-5d %-12.2f %-12s\n",
               e.id, e.name, e.dept_id, e.address, e.post,
               e.age, e.salary, e.phone);
    }
}

void searchEmployee(void) {
    int id = readInt("Enter employee ID: ");

    for (int i = 0; i < employeeCount; i++) {
        if (employees[i].id == id) {
            Employee e = employees[i];

            printf("\nEmployee found!\n");
            printf("ID: %d\nName: %s\nDepartment ID: %d\n",
                   e.id, e.name, e.dept_id);
            printf("Address: %s\nPost: %s\nAge: %d\n",
                   e.address, e.post, e.age);
            printf("Salary: %.2f\nPhone: %s\n",
                   e.salary, e.phone);
            return;
        }
    }

    printf("Employee not found.\n");
}

void addEmployee(void) {
    if (employeeCount >= MAX_RECORDS) {
        printf("Employee storage is full.\n");
        return;
    }

    Employee e;
    char name[101], address[201], post[61], phone[21];
    char query[1000];

    e.id = readInt("Enter employee ID: ");

    if (employeeExists(e.id)) {
        printf("Employee ID already exists.\n");
        return;
    }

    printf("Enter employee name: ");
    readLine(e.name, sizeof(e.name));

    e.dept_id = readInt("Enter department ID: ");

    printf("Enter address: ");
    readLine(e.address, sizeof(e.address));

    printf("Enter post: ");
    readLine(e.post, sizeof(e.post));

    e.age = readInt("Enter age: ");
    e.salary = readDouble("Enter salary: ");

    printf("Enter phone: ");
    readLine(e.phone, sizeof(e.phone));

    escapeSQL(name, e.name);
    escapeSQL(address, e.address);
    escapeSQL(post, e.post);
    escapeSQL(phone, e.phone);

    snprintf(query, sizeof(query),
        "INSERT INTO employee VALUES(%d,'%s',%d,'%s','%s',%d,%.2f,'%s')",
        e.id, name, e.dept_id, address, post,
        e.age, e.salary, phone);

    if (executeSQL(query)) {
        employees[employeeCount++] = e;
        printf("Employee added successfully!\n");
    }
}

void updateEmployee(void) {
    int id = readInt("Enter employee ID to update: ");
    int index = -1;

    for (int i = 0; i < employeeCount; i++) {
        if (employees[i].id == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Employee not found.\n");
        return;
    }

    int choice;
    char value[201], escaped[402], query[600];
    Employee *e = &employees[index];

    do {
        printf("\n--- UPDATE EMPLOYEE ---\n");
        printf("1. Name\n2. Department ID\n3. Address\n");
        printf("4. Post\n5. Age\n6. Salary\n7. Phone\n");
        printf("0. Done\n");

        choice = readInt("Choose field: ");

        switch (choice) {
            case 1:
                printf("Enter new name: ");
                readLine(value, sizeof(value));
                escapeSQL(escaped, value);
                snprintf(query, sizeof(query),
                         "UPDATE employee SET name='%s' WHERE id=%d",
                         escaped, id);
                if (executeSQL(query))
                    strcpy(e->name, value);
                break;

            case 2: {
    int number = readInt("Enter new department ID: ");

    snprintf(query, sizeof(query),
             "UPDATE employee SET dept_id=%d WHERE id=%d",
             number, id);

    if (executeSQL(query))
        e->dept_id = number;
    break;
}

            case 3:
                printf("Enter new address: ");
                readLine(value, sizeof(value));
                escapeSQL(escaped, value);
                snprintf(query, sizeof(query),
                         "UPDATE employee SET address='%s' WHERE id=%d",
                         escaped, id);
                if (executeSQL(query))
                    strcpy(e->address, value);
                break;

            case 4:
                printf("Enter new post: ");
                readLine(value, sizeof(value));
                escapeSQL(escaped, value);
                snprintf(query, sizeof(query),
                         "UPDATE employee SET post='%s' WHERE id=%d",
                         escaped, id);
                if (executeSQL(query))
                    strcpy(e->post, value);
                break;

            case 5:
                e->age = readInt("Enter new age: ");
                snprintf(query, sizeof(query),
                         "UPDATE employee SET age=%d WHERE id=%d",
                         e->age, id);
                executeSQL(query);
                break;

            case 6:
                e->salary = readDouble("Enter new salary: ");
                snprintf(query, sizeof(query),
                         "UPDATE employee SET salary=%.2f WHERE id=%d",
                         e->salary, id);
                executeSQL(query);
                break;

            case 7:
                printf("Enter new phone: ");
                readLine(value, sizeof(value));
                escapeSQL(escaped, value);
                snprintf(query, sizeof(query),
                         "UPDATE employee SET phone='%s' WHERE id=%d",
                         escaped, id);
                if (executeSQL(query))
                    strcpy(e->phone, value);
                break;

            case 0:
                printf("Update menu closed.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 0);
}

void deleteEmployee(void) {
    int id = readInt("Enter employee ID to delete: ");
    char query[200];

    if (!employeeExists(id)) {
        printf("Employee not found.\n");
        return;
    }

    snprintf(query, sizeof(query),
             "DELETE FROM employee WHERE id=%d", id);

    if (executeSQL(query)) {
        for (int i = 0; i < employeeCount; i++) {
            if (employees[i].id == id) {
                for (int j = i; j < employeeCount - 1; j++)
                    employees[j] = employees[j + 1];

                employeeCount--;
                break;
            }
        }
        printf("Employee deleted successfully!\n");
    }
}

void employeeMenu(void) {
    int choice;

    do {
        printf("\n========== EMPLOYEE SERVICES ==========\n");
        printf("1. Add Employee\n");
        printf("2. View All Employees\n");
        printf("3. Search Employee by ID\n");
        printf("4. Update Employee\n");
        printf("5. Delete Employee\n");
        printf("0. Back\n");

        choice = readInt("Enter choice: ");

        switch (choice) {
            case 1: addEmployee(); break;
            case 2: viewEmployees(); break;
            case 3: searchEmployee(); break;
            case 4: updateEmployee(); break;
            case 5: deleteEmployee(); break;
            case 0: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
}
