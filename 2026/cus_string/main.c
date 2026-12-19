#include <stdio.h>
#include "cus_string.h"
#include <assert.h>

void log_res_char(char* res) {
    printf("res: %s\n", res);
}

void log_res_int(int res) {
    printf("res: %d\n", res);
}

int main() {
    assert(strlen("Foo") == 3);
    assert(strlen("") == 0);

    assert(strcmp("", "") == 0);
    assert(strcmp("Dragon", "") == 1);
    assert(strcmp(" ", "") == 1);
    assert(strcmp(" ", "  ") == -1);
    assert(strcmp(" ", "T") == -1);

    char* src = "This is souce!";
    char* dest = calloc(256, sizeof(char));
    dest = strcat(dest, src);

    assert(strcmp(src, dest) == 0);

    char* strchr_res = strchr(src, (int)'C');
    assert(strchr_res == NULL);
    strchr_res = strchr(src, (int)'T');
    assert(*strchr_res == (int)'T');
    strchr_res = strchr(src, (int)' ');
    assert(*strchr_res == (int)(' '));

    assert(strspn("Harsh", "Harsh") == 5);
    assert(strspn("Harsh", "") == 0);
    assert(strspn("Harsh", "Ha") == 2);
    assert(strspn("Harsh", "H") == 1);
    assert(strspn("Harsh", "h") == 0);
    assert(strspn("Harsh", "ah") == 0);
    assert(strspn("", "foo") == 0);
    assert(strspn("", "") == 0);
    assert(strspn("aabaa", "aaaa") == 2);

}