#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

void swap(void* ptr, void* ptr2, size_t n) { //n: size of single element stored
    void* temp = malloc(n);
    memcpy(temp, ptr, n);
    memcpy(ptr, ptr2, n);
    memcpy(ptr2, temp, n);
}

void reverse(void* ptr, size_t k, size_t n) {
    int l = 0;
    int r = n-1;
    while(l<r) {
        char* l_ptr = (char*)ptr+k*l;
        char* r_ptr = (char*)ptr+k*r;
        swap(l_ptr, r_ptr, k);        
        l++;
        r--;
    }
}

void decimalToOctal(unsigned int decimal) {
    if (decimal == 0) {
        return;
    }

    int octal[32]; // Stores octal digits
    int i = 0;

    while (decimal) {
        octal[i] = decimal % 8; //store rem
        decimal /= 8;
        i++;
    }

    reverse(octal, sizeof(int), i);
}

void bksp(char* a, size_t n) { // remove last char
    a[n - 1] = '\0';
}

//replace val with rep_val
void replace(char* a, char val, char rep_val) {
    for(int i=0;a[i] != '\0';i++) {
        if(a[i] != val) {
            continue;
        }
        a[i] = rep_val;
    }
}

void multiply(char* a) {
    // char to int, multiple and convert back
    // 
}

void divide(char* a) {

}

// void foo() {
//     // char** adj_graph = malloc(sizeof(char*));
//     char* nodes[9] = {
//         "1", "*6", "8", "0->5", "/3", "oct", "bksp", "1->9", "*7",
//         // "[1]", "[*6]", "[8]", "[0->5]", "[/3]", "[oct]", "[bksp]", "[1->9]", "[*7]",
//     };

//     char* curr_ops[3]; //storing current ops
//     int ptr=0;

//     for(int i=0;i<9;i++) {
//         ptr = 0;
//         for(int j=0;j<9;j++) {
//             for(int k=0;k<9;k++) {
//                 if(i == 3) {
//                     // solve & clear last element
//                 }
//             }
//         }
//     }
// }

int main(int argc, char** argv) {
    if (argc != 2) {
        perror("invalid input");
        return;
    }

    int fd = open(argv+1, O_RDONLY); 
    if (fd < 0) {
        perror(fd);
        return -1;
    }

    void* buff = malloc(sizeof(char)*4096);
    size_t r = read(fd, buff, 4096);
    if (r == 0) {
        return 1;
    }


    /*
    read input
    split [ops]
    store ops (making undirected graph)
    traverse graph find all the solution with max 3 traversal 
    */
    char temp[] = "Hello";
    // char num[] = "9000";

    // bksp(temp, 5);
    replace(temp, 'l', 'X');

    printf("temp: %s \n", temp);
    unsigned int num = 9;
    decimalToOctal(num);
    // printf("num: %d \n", decimalToOctal(num));
    return 0;
}