#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "database.h"
#include "certificate.h"

MYSQL* connectDatabase()
{
    MYSQL *conn;
    const char *dbPassword = getenv("CERT_DB_PASSWORD");

    conn = mysql_init(NULL);

    if (conn == NULL)
    {
        printf("MySQL initialization failed!\n");
        return NULL;
    }

    if (dbPassword == NULL || strlen(dbPassword) == 0)
    {
        printf("Database password not set!\n");
        printf("Set CERT_DB_PASSWORD before running the program.\n");
        mysql_close(conn);
        return NULL;
    }

    if (mysql_real_connect(
        conn,
        "localhost",
        "root",
        dbPassword,
        "certificatedb",
        3307,
        NULL,
        0
    ) == NULL)
    {
        printf("Database connection failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        return NULL;
    }

    printf("Database connected successfully!\n");

    return conn;
}

void closeDatabase(MYSQL *conn)
{
    if (conn != NULL)
    {
        mysql_close(conn);
        printf("Database connection closed.\n");
    }
}

int addStudent(MYSQL *conn)
{
    char name[100];
    char roll[30];
    char email[100];

    char escapedName[201];
    char escapedRoll[61];
    char escapedEmail[201];

    char query[600];

    do
    {
        printf("\nEnter Student Name: ");
        scanf(" %99[^\n]", name);

        if (strlen(name) == 0)
            printf("Name cannot be empty!\n");

    } while (strlen(name) == 0);

    do
    {
        printf("Enter Roll Number: ");
        scanf(" %29s", roll);

        if (strlen(roll) == 0)
            printf("Roll Number cannot be empty!\n");

    } while (strlen(roll) == 0);

    do
    {
        printf("Enter Email: ");
        scanf(" %99s", email);

        if (strchr(email, '@') == NULL ||
            strchr(email, '.') == NULL)
        {
            printf("Invalid email! Please enter a valid email.\n");
        }

    } while (strchr(email, '@') == NULL ||
             strchr(email, '.') == NULL);

    mysql_real_escape_string(conn, escapedName, name, strlen(name));
    mysql_real_escape_string(conn, escapedRoll, roll, strlen(roll));
    mysql_real_escape_string(conn, escapedEmail, email, strlen(email));

    snprintf(query, sizeof(query),
        "INSERT INTO students (student_name, roll_number, email) "
        "VALUES ('%s', '%s', '%s')",
        escapedName, escapedRoll, escapedEmail);

    if (mysql_query(conn, query) == 0)
    {
        printf("\nStudent added successfully!\n");
        return (int)mysql_insert_id(conn);
    }
    else
    {
        if (mysql_errno(conn) == 1062)
        {
            printf("\nRoll Number already exists!\n");
            printf("Please enter a different Roll Number.\n");
        }
        else
        {
            printf("\nDatabase Error: %s\n", mysql_error(conn));
        }

        return 0;
    }
}

void displayCertificateTypes(MYSQL *conn)
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    if (mysql_query(conn,
        "SELECT * FROM certificate_types ORDER BY type_id") != 0)
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    printf("\nAvailable Certificate Types:\n");

    while ((row = mysql_fetch_row(result)))
    {
        printf("%s. %s\n", row[0], row[1]);
    }

    mysql_free_result(result);
}

void deleteStudent(MYSQL *conn)
{
    char roll[30];
    char escapedRoll[61];
    char query[300];
    int confirm;

    MYSQL_RES *result;
    MYSQL_ROW row;

    printf("\nEnter Roll Number to delete: ");
    scanf("%29s", roll);

    mysql_real_escape_string(
        conn, escapedRoll, roll, strlen(roll));

    snprintf(query, sizeof(query),
        "SELECT COUNT(*) FROM certificates c "
        "JOIN students s ON c.student_id = s.student_id "
        "WHERE s.roll_number = '%s'",
        escapedRoll);

    if (mysql_query(conn, query) != 0)
    {
        printf("Database error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
        return;

    row = mysql_fetch_row(result);

    if (row != NULL && atoi(row[0]) > 0)
    {
        printf("\nCannot delete this student!\n");
        printf("This student has issued certificates.\n");
        printf("Certificate records must be preserved.\n");

        mysql_free_result(result);
        return;
    }

    mysql_free_result(result);

    printf("\nAre you sure you want to delete this student? ");
    printf("(1 = Yes, 0 = No): ");
    scanf("%d", &confirm);

    if (confirm != 1)
    {
        printf("Deletion cancelled.\n");
        return;
    }

    snprintf(query, sizeof(query),
        "DELETE FROM students WHERE roll_number = '%s'",
        escapedRoll);

    if (mysql_query(conn, query) == 0)
    {
        if (mysql_affected_rows(conn) > 0)
            printf("\nStudent deleted successfully!\n");
        else
            printf("\nNo student found with that roll number.\n");
    }
    else
    {
        printf("\nDeletion failed: %s\n", mysql_error(conn));
    }
}

void displayStudents(MYSQL *conn)
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    if (mysql_query(conn,
        "SELECT * FROM students ORDER BY student_id") != 0)
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    printf("\n========== STUDENT RECORDS ==========\n");

    if (mysql_num_rows(result) == 0)
        printf("No student records found.\n");

    while ((row = mysql_fetch_row(result)))
    {
        printf("\nStudent ID: %s", row[0]);
        printf("\nStudent Name: %s", row[1]);
        printf("\nRoll Number: %s", row[2]);
        printf("\nEmail: %s\n", row[3]);
    }

    mysql_free_result(result);
}

int selectCertificateType(MYSQL *conn)
{
    MYSQL_RES *result;
    MYSQL_ROW row;
    int choice;
    int selected = 0;

    if (mysql_query(conn,
        "SELECT type_id, type_name FROM certificate_types "
        "ORDER BY type_id") != 0)
    {
        printf("Error: %s\n", mysql_error(conn));
        return 0;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Error: %s\n", mysql_error(conn));
        return 0;
    }

    printf("\n------ SELECT CERTIFICATE TYPE ------\n");

    while ((row = mysql_fetch_row(result)))
        printf("%s. %s\n", row[0], row[1]);

    do
    {
        printf("\nEnter your choice (1-5): ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Please enter a number.\n");

            while (getchar() != '\n');

            choice = 0;
        }
        else if (choice < 1 || choice > 5)
        {
            printf("Invalid choice! Select between 1 and 5.\n");
        }

    } while (choice < 1 || choice > 5);

    selected = choice;

    mysql_free_result(result);

    return selected;
}

void addCertificate(MYSQL *conn, int studentId, int typeId)
{
    char description[500];
    char escapedDescription[1001];
    char query[1600];
    char certificateNumber[50];

    unsigned long long certificateId;

    printf("\nEnter Certificate Description: ");
    scanf(" %499[^\n]", description);

    mysql_real_escape_string(
        conn,
        escapedDescription,
        description,
        strlen(description)
    );

    snprintf(query, sizeof(query),
        "INSERT INTO certificates "
        "(student_id, type_id, description, issue_date) "
        "VALUES (%d, %d, '%s', CURDATE())",
        studentId, typeId, escapedDescription);

    if (mysql_query(conn, query) == 0)
    {
        certificateId = mysql_insert_id(conn);

        snprintf(certificateNumber, sizeof(certificateNumber),
                 "CERT-%04llu", certificateId);

        snprintf(query, sizeof(query),
            "UPDATE certificates SET certificate_number = '%s' "
            "WHERE certificate_id = %llu",
            certificateNumber, certificateId);

        if (mysql_query(conn, query) == 0)
        {
            printf("\nCertificate record added successfully!");
            printf("\nCertificate Number: %s\n", certificateNumber);
        }
        else
        {
            printf("\nCertificate number update failed: %s\n",
                   mysql_error(conn));
        }
    }
    else
    {
        printf("\nCertificate error: %s\n", mysql_error(conn));
    }
}

void displayCertificates(MYSQL *conn)
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    char query[] =
        "SELECT c.certificate_number, s.student_name, "
        "s.roll_number, ct.type_name, c.description, c.issue_date "
        "FROM certificates c "
        "JOIN students s ON c.student_id = s.student_id "
        "JOIN certificate_types ct ON c.type_id = ct.type_id "
        "ORDER BY c.certificate_id";

    if (mysql_query(conn, query) != 0)
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    printf("\n========== ALL CERTIFICATES ==========\n");

    if (mysql_num_rows(result) == 0)
        printf("No certificates found.\n");

    while ((row = mysql_fetch_row(result)))
    {
        printf("\nCertificate Number: %s", row[0]);
        printf("\nStudent Name: %s", row[1]);
        printf("\nRoll Number: %s", row[2]);
        printf("\nCertificate Type: %s", row[3]);
        printf("\nDescription: %s", row[4]);
        printf("\nIssue Date: %s\n", row[5]);

        printf("--------------------------------------\n");
    }

    mysql_free_result(result);
}

void generateCertificateFromDatabase(MYSQL *conn)
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    char certificateNumber[50];
    char escapedNumber[101];
    char query[1000];

    char outputFile[200];

    printf("\nEnter Certificate Number: ");
    scanf("%49s", certificateNumber);

    mysql_real_escape_string(
        conn,
        escapedNumber,
        certificateNumber,
        strlen(certificateNumber)
    );

    snprintf(query, sizeof(query),
        "SELECT c.certificate_number, s.student_name, "
        "ct.type_name, c.description, c.issue_date "
        "FROM certificates c "
        "JOIN students s ON c.student_id = s.student_id "
        "JOIN certificate_types ct ON c.type_id = ct.type_id "
        "WHERE c.certificate_number = '%s'",
        escapedNumber
    );

    if (mysql_query(conn, query) != 0)
    {
        printf("Database error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    row = mysql_fetch_row(result);

    if (row == NULL)
    {
        printf("\nCertificate not found!\n");
        mysql_free_result(result);
        return;
    }

    snprintf(outputFile, sizeof(outputFile),
        "certificates/certificate_%s.txt", row[0]);

    if (generateCertificateTXT(
        outputFile,
        row[1],
        row[0],
        row[2],
        row[4],
        row[3] ? row[3] : ""
    ))
    {
        printf("\nText certificate generated successfully!\n");
        printf("File saved at: %s\n", outputFile);
    }

    mysql_free_result(result);
}