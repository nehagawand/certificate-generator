#include <stdio.h>
#include <string.h>
#include "certificate.h"

#define WIDTH 58

/* Extended ASCII CP437 border codes */
#define TOP_LEFT       201
#define TOP_RIGHT      187
#define BOTTOM_LEFT    200
#define BOTTOM_RIGHT   188
#define MIDDLE_LEFT    204
#define MIDDLE_RIGHT   185
#define HORIZONTAL     205
#define VERTICAL       186

/* ASCII codes */
#define SPACE          32
#define NEWLINE        10

/* Function to print horizontal borders */
void writeBorder(FILE *fp, int left, int middle, int right)
{
    int i;

    fputc(left, fp);

    for (i = 0; i < WIDTH; i++)
        fputc(middle, fp);

    fputc(right, fp);
    fputc(NEWLINE, fp);
}

/* Function to print an empty bordered line */
void writeBlankLine(FILE *fp)
{
    int i;

    fputc(VERTICAL, fp);

    for (i = 0; i < WIDTH; i++)
        fputc(SPACE, fp);

    fputc(VERTICAL, fp);
    fputc(NEWLINE, fp);
}

/* Function to print centered text */
void writeCentered(FILE *fp, const char *text)
{
    int length;
    int leftSpaces;
    int rightSpaces;
    int i;

    length = (int)strlen(text);

    if (length > WIDTH)
        length = WIDTH;

    leftSpaces = (WIDTH - length) / 2;
    rightSpaces = WIDTH - length - leftSpaces;

    fputc(VERTICAL, fp);

    for (i = 0; i < leftSpaces; i++)
        fputc(SPACE, fp);

    for (i = 0; i < length; i++)
        fputc(text[i], fp);

    for (i = 0; i < rightSpaces; i++)
        fputc(SPACE, fp);

    fputc(VERTICAL, fp);
    fputc(NEWLINE, fp);
}

/* Function to print long text in multiple centered lines */
void writeCenteredWrapped(FILE *fp, const char *text)
{
    char line[WIDTH + 1];
    int len = 0;
    int i = 0;
    int wordLen;
    int j;

    while (text[i] != '\0')
    {
        while (text[i] == ' ')
            i++;

        if (text[i] == '\0')
            break;

        wordLen = 0;

        while (text[i + wordLen] != '\0' &&
               text[i + wordLen] != ' ')
        {
            wordLen++;
        }

        if (len > 0 && len + 1 + wordLen > WIDTH)
        {
            line[len] = '\0';
            writeCentered(fp, line);
            len = 0;
        }

        if (len > 0)
            line[len++] = ' ';

        for (j = 0; j < wordLen; j++)
        {
            if (len == WIDTH)
            {
                line[len] = '\0';
                writeCentered(fp, line);
                len = 0;
            }

            line[len++] = text[i + j];
        }

        i += wordLen;
    }

    if (len > 0)
    {
        line[len] = '\0';
        writeCentered(fp, line);
    }
}

/* Main function to generate ASCII certificate */
int generateCertificateTXT(
    const char *outputFile,
    const char *studentName,
    const char *certificateNumber,
    const char *certificateType,
    const char *issueDate,
    const char *description)
{
    FILE *fp;
    char text[300];

    fp = fopen(outputFile, "w");

    if (fp == NULL)
    {
        printf("\nUnable to create certificate file!\n");
        return 0;
    }

    /* Top decorative border */
    writeBorder(fp, TOP_LEFT, HORIZONTAL, TOP_RIGHT);

    writeBlankLine(fp);

    writeCentered(fp, "CERTIFICATE");
    writeCentered(fp, "OF RECOGNITION");

    writeBlankLine(fp);

    /* Middle separator */
    writeBorder(fp, MIDDLE_LEFT, HORIZONTAL, MIDDLE_RIGHT);

    writeBlankLine(fp);

    writeCentered(fp,
        "This certificate is proudly presented to");

    writeBlankLine(fp);

    writeCenteredWrapped(fp, studentName);

    writeBlankLine(fp);

    writeCentered(fp,
        "For the following achievement:");

    writeBlankLine(fp);

    writeCenteredWrapped(fp, certificateType);

    writeBlankLine(fp);

    /* Description */
    snprintf(text, sizeof(text),
        "Description: %s",
        description != NULL ? description : "");

    writeCenteredWrapped(fp, text);

    writeBlankLine(fp);

    /* Certificate number */
    snprintf(text, sizeof(text),
        "Certificate Number: %s",
        certificateNumber);

    writeCenteredWrapped(fp, text);

    /* Issue date */
    snprintf(text, sizeof(text),
        "Issue Date: %s",
        issueDate);

    writeCenteredWrapped(fp, text);

    writeBlankLine(fp);

    writeCentered(fp, "Congratulations!");

    writeBlankLine(fp);

    /* Bottom decorative border */
    writeBorder(fp, BOTTOM_LEFT, HORIZONTAL, BOTTOM_RIGHT);

    fclose(fp);

    printf("\nASCII certificate generated successfully!\n");

    return 1;
}