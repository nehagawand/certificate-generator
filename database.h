#ifndef DATABASE_H
#define DATABASE_H

#include <mysql.h>

MYSQL* connectDatabase();
void closeDatabase(MYSQL *conn);
int addStudent(MYSQL *conn);
void displayCertificateTypes(MYSQL *conn);
int selectCertificateType(MYSQL *conn);
void deleteStudent(MYSQL *conn);
void displayStudents(MYSQL *conn);
void addCertificate(MYSQL *conn, int studentId, int typeId);
void displayCertificates(MYSQL *conn);
void generateCertificateFromDatabase(MYSQL *conn);
#endif