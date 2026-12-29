ASCII Certificate Generator

Project Description

The ASCII Certificate Generator is a C-based application that generates certificates using student and certificate information stored in a MySQL database.

It creates individual text certificates (".txt") using extended ASCII (CP437) characters for decorative double-line borders.

Features

1. Add Student
2. Display Certificate Types
3. Delete Student
4. Display All Students
5. Display All Certificates
6. Generate Certificate from Database
7. Exit

Certificate Types

- Achievement Certificate
- Participation Certificate
- Course Completion Certificate
- Appreciation Certificate
- Internship Certificate

Technologies Used

- C Programming
- MySQL Database
- MariaDB Connector/C
- Extended ASCII (CP437)

Database Configuration

- Host: "localhost"
- Username: "root"
- Database: "certificatedb"
- Port: "3307"

Password Configuration

The application reads the MySQL password from the "CERT_DB_PASSWORD" environment variable.

For Windows PowerShell, set it before running the application:

$env:CERT_DB_PASSWORD="your_mysql_password"

Replace the example with your own MySQL password. Never upload your actual password to GitHub.

Compilation

Open the project folder in the terminal and run:

gcc main.c database.c certificate.c -o CertificateGenerator.exe -I"C:/msys64/ucrt64/include/mariadb" -L"C:/msys64/ucrt64/lib" -lmariadb

Note: Adjust the include and library paths according to your MariaDB Connector/C installation.

Execution

Run the program using:

.\CertificateGenerator.exe

Generating Certificates

1. Run the application.
2. Select option 6.
3. Enter the certificate number.
4. The application retrieves certificate details from MySQL.
5. A text certificate is generated and saved inside the "certificates" folder.

Example:

"certificates/certificate_CERT-0001.txt"

Viewing Extended ASCII Borders

The certificates use CP437 extended ASCII characters.

To display the borders correctly in Windows Command Prompt, run:

chcp 437

Then display the certificate:

type certificates\certificate_CERT-0001.txt

Output

Each generated certificate contains:

- Certificate heading
- Student name
- Certificate type
- Description
- Unique certificate number
- Issue date
- Decorative double-line border

Author

Neha Gawand