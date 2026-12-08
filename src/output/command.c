#include "command.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *run_command_get_output(char *command) {
    FILE *fp = popen(command, "r");

    if (fp == NULL) {
        perror("Command failed to execute.");
        return NULL;
    }

    char *output = NULL;
    size_t output_size = 0;
    size_t capacity = 0;

    char buffer[1024];

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        /* printf("%s", buffer); */
        size_t len = strlen(buffer);

        if (output_size + len + 1 > capacity) {
            capacity = (output_size + len + 1) * 2;

            char *tmp = realloc(output, capacity);

            if (tmp == NULL) {
                free(output);
                pclose(fp);
                return NULL;
            }

            output = tmp;
        }

        memcpy(output + output_size, buffer, len);
        output_size += len;
        output[output_size] = '\0';
    }

    int status = pclose(fp);

    if (status != 0) {
        printf("Error closing process.");
    }
    if (output == NULL) {
        printf("Command output empty.");
    }
    return output;
}
