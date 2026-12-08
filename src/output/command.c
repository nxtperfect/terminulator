#include "command.h"
#include <stdio.h>

char *run_command_get_output(char *buffer, char *command) {
    FILE *fp = popen(command, "r");

    if (fp == NULL) {
        perror("Command failed to execute.");
        return buffer;
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        printf("%s", buffer);
    }

    pclose(fp);
    return buffer;
}
