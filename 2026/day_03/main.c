#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include "../map/map.h"


#define MIN(a, b) (((a) < (b)) ? (a) : (b))

/*
a   b

c   d

square: a-b == a-c
same row -> a&b c&d
same col -> a&c b&d

store tree positions in map


#include <fcntl.h>
#include <unistd.h>
open vs fopen

1. fgetc() / fgets() — read character by character or line by line.
2. fscanf() — read formatted data.
3. fread() — read blocks of bytes using the C standard I/O library.
4. read() — read bytes directly through the OS system-call interface.
5. mmap() — map a file into virtual memory and access it like an array in memory.
*/


int key_compar(const void* a, const void* b) {
    int* _a = (int*)a;
    int* _b = (int*)b;


    if(_a[0] == _b[0] && _a[1] == _b[1]) {
        // printf("a: (%d %d)  b: (%d %d)\n", _a[0], _a[1], _b[0], _b[1]);
        return 0;
    }

    return -1;
}

// true if (r, c) is stored in the map and holds a tree
static int is_tree(struct hash_map* map, int r, int c) {
    int key[2] = {r, c};
    char* v = get(map, key);
    return v != NULL && *v == '#';
}

int main(int argc, char** argv) {
    if (argc != 2) {
        fprintf(stdout, "filename missing");
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) return 1;

    const size_t buffer_size  = 4096;
    void* buffer = malloc(sizeof(char)*buffer_size);

    int row = 0;
    int col = 0;
    size_t grid_capacity = 141;
    char** grid = malloc(sizeof(char*)*grid_capacity);
    char* curr_line = malloc(sizeof(char)*buffer_size);
    int curr_idx=0;

    while(1) {
        ssize_t r = read(fd, buffer, buffer_size);
        if (r == -1) {
            perror("read");
            return -1;
        }
        if (r == 0) {break;}

        // populate curr_line until \n -> dump into grid
        for(ssize_t i=0;i<r;i++) {
            if (((char*)buffer)[i] == '\n') { // copy into grid;
                curr_line[curr_idx] = '\0'; // terminate before strlen/strcpy
                if (row >= grid_capacity) {
                    char** new_ptr = realloc(grid, sizeof(char*)*grid_capacity*2);
                    if (new_ptr == NULL) {
                        perror("invalid malloc");
                        return 1;
                    }

                    grid = new_ptr;
                    grid_capacity *= 2;
                }

                col = strlen(curr_line);
                grid[row] = malloc(strlen(curr_line) + 1);
                strcpy(grid[row], curr_line);

                row++;
                curr_idx=0;
                continue;
            }

            curr_line[curr_idx++] = ((char*)buffer)[i];
        }
    }
    close(fd);

    // last line without a trailing '\n'
    if (curr_idx > 0) {
        curr_line[curr_idx] = '\0';
        if (row >= grid_capacity) {
            char** new_ptr = realloc(grid, sizeof(char*)*(grid_capacity+1));
            if (new_ptr == NULL) {
                perror("invalid malloc");
                return 1;
            }
            grid = new_ptr;
            grid_capacity++;
        }
        col = strlen(curr_line);
        grid[row] = malloc(col + 1);
        strcpy(grid[row], curr_line);
        row++;
    }

    // value is a single grid cell (char), not an int
    struct hash_map map = new_map(sizeof(int)*2, sizeof(char), &key_compar);
    printf("row: %d col: %d\n", row, col);

    for(int r=0;r<row;r++) {
        for(int c=0;c<col;c++) {
            int map_key[2] = {r,c};
            store(&map, map_key, &grid[r][c]);
        }
    }

    // top-left (r, c), side s: corners (r, c+s), (r+s, c), (r+s, c+s)
    int res = 0;
    for(int r=0;r<row;r++) {
        for(int c=0;c<col;c++) {
            if (!is_tree(&map, r, c)) continue;

            int max_side = MIN(row-1-r, col-1-c);
            for(int s=1;s<=max_side;s++) {
                if (is_tree(&map, r, c+s) &&
                    is_tree(&map, r+s, c) &&
                    is_tree(&map, r+s, c+s)) {
                    res++;
                }
            }
        }
    }

    printf("result: %d\n", res);

    free_map(&map);
    for(int r=0;r<row;r++) free(grid[r]);
    free(grid);
    free(curr_line);
    free(buffer);
    return 0;
}
