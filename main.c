#include <stdio.h>
#include "database.h"

int main()
{
    MYSQL *conn;
    int choice;

    conn = connectDatabase();

    if (conn == NULL)
    {
        printf("Connection failed!\n");
        return 1;
    }

    do
    {
        printf("\n========== CERTIFICATE GENERATOR ==========\n");
        printf("\n1. Add Student");
        printf("\n2. Display Certificate Types");
        printf("\n3. Delete Student");
        printf("\n4. Display All Students");
        printf("\n5. Display All Certificates");
        printf("\n6. Generate Certificate from Database");
        printf("\n7. Exit");
        

        printf("\n\nEnter your choice: ");
        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input! Please enter a number.\n");

            while (getchar() != '\n');

            choice = 0;
            continue;
        }
    

        switch (choice)
        {
            case 1:
            {
                int studentId;
                int typeId;

                studentId = addStudent(conn);

                if (studentId != 0)
                {
                    typeId = selectCertificateType(conn);

                    if (typeId != 0)
                    {
                        addCertificate(conn, studentId, typeId);
                    }
                }
                break;
            }

            case 2:
                displayCertificateTypes(conn);
                break;

            case 3:
                deleteStudent(conn);
                break;

            case 4:
                displayStudents(conn);
                break;

            case 5:
                displayCertificates(conn);
                break;

            case 6:
                 generateCertificateFromDatabase(conn);
                 break;

            case 7:
                printf("\nExiting Certificate Generator...\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 7);

    closeDatabase(conn);

    return 0;
}