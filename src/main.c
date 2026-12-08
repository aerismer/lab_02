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
        int32_t x, y, result;

        if (strcmp(cmd, "KTH") == 0) {
            uint32_t k;

            if (scanf("%" SCNu32, &k) != 1)
                break;
            if (avlset_kth(set, k, &result))
                printf("%" PRId32 "\n", result);
            else
                puts("none");
            continue;
        }

        if (scanf("%" SCNd32, &x) != 1)
            break;

        if (strcmp(cmd, "INSERT") == 0) {
            avlset_insert(set, x);
        } else if (strcmp(cmd, "DELETE") == 0) {
            avlset_delete(set, x);
        } else if (strcmp(cmd, "EXISTS") == 0) {
            puts(avlset_exists(set, x) ? "true" : "false");
        } else if (strcmp(cmd, "NEXT") == 0 || strcmp(cmd, "PREV") == 0) {
            bool found = cmd[0] == 'N' ? avlset_next(set, x, &result)
                                       : avlset_prev(set, x, &result);

            if (found)
                printf("%" PRId32 "\n", result);
            else
                puts("none");
        } else if (strcmp(cmd, "RANK") == 0) {
            printf("%" PRIu32 "\n", avlset_rank(set, x));
        } else {
            /* Остальные команды принимают две границы диапазона. */
            if (scanf("%" SCNd32, &y) != 1)
                break;
            if (strcmp(cmd, "RANGE_COUNT") == 0)
                printf("%" PRIu32 "\n", avlset_range_count(set, x, y));
            else if (strcmp(cmd, "RANGE_SUM") == 0)
                printf("%" PRId64 "\n", avlset_range_sum(set, x, y));
            else if (strcmp(cmd, "DELETE_RANGE") == 0)
                avlset_delete_range(set, x, y);
        }
    }
    avlset_destroy(set);
    return status;
}