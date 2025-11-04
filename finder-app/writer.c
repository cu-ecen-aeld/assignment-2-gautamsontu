#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <syslog.h>

int main(int argc, char *argv[])
{
    // Open syslog for logging under the LOG_USER facility
    openlog(NULL, 0, LOG_USER);

    // Check for correct argument count
    if (argc != 3) {
        syslog(LOG_ERR, "Usage: %s <writefile> <writestr>", argv[0]);
        fprintf(stderr, "Error: Two arguments required: <writefile> <writestr>\n");
        closelog();
        return 1;
    }

    const char *writefile = argv[1];
    const char *writestr  = argv[2];

    // Log what we’re going to write
    syslog(LOG_DEBUG, "Writing \"%s\" to %s", writestr, writefile);

    // Open file for writing (overwrite mode)
    FILE *fp = fopen(writefile, "w");
    if (fp == NULL) {
        syslog(LOG_ERR, "Error opening file: %s", writefile);
        perror("Error");
        closelog();
        return 1;
    }

    // Write the string to file
    if (fprintf(fp, "%s", writestr) < 0) {
        syslog(LOG_ERR, "Error writing to file: %s", writefile);
        perror("Error");
        fclose(fp);
        closelog();
        return 1;
    }

    fclose(fp);
    closelog();
    return 0;
}
