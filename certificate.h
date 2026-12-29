#ifndef CERTIFICATE_H
#define CERTIFICATE_H

int generateCertificateTXT(
    const char *outputFile,
    const char *studentName,
    const char *certificateNumber,
    const char *certificateType,
    const char *issueDate,
    const char *description
);

#endif