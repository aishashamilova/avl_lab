#include "avlset.h"
#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <string.h>

int main(void) {
    AvlSet *set = avlset_create();

    if (!set) {
        fputs("avlset_create failed\n", stderr);
        return EXIT_FAILURE;
    }
    char cmd[32];

    int status = EXIT_SUCCESS;
    while (scanf("%31s", cmd) == 1) {
        int32_t key;
        int32_t result;

        if (scanf("%" SCNd32, &key) != 1) {
            status = EXIT_FAILURE;
            break;
        }

        if (strcmp(cmd, "INSERT") == 0) {
            avlset_insert(set, key);
        } else if (strcmp(cmd, "DELETE") == 0) {
            avlset_delete(set, key);
        } else if (strcmp(cmd, "EXISTS") == 0) {
            if (avlset_exists(set, key)) {
                puts("true");
            } else {
                puts("false");
            }
        } else if (strcmp(cmd, "NEXT") == 0) {
            if (avlset_next(set, key, &result)) {
                printf("%" PRId32 "\n", result);
            } else {
                puts("none");
            }
        } else if (strcmp(cmd, "PREV") == 0) {
            if (avlset_prev(set, key, &result)) {
                printf("%" PRId32 "\n", result);
            } else {
                puts("none");
            }
        }
    }
    avlset_destroy(set);
    return status;
}