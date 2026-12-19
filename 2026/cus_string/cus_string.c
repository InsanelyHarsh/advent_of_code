#include "cus_string.h"
#include <stdlib.h>
#include <stdio.h>

char *strcpy(char *dest, const char *src) {
    char *original = dest;

    while ((*dest++ = *src++) != '\0');

    return original;
}

size_t strlen(const char *s) {
    if (s == NULL) return 0;

    size_t size = 0;
    while(s[size++] != '\0');

    return size-1;
}

char *strcat(char *dest, const char *src) {
    size_t dest_len = strlen(dest);
    size_t src_len = strlen(src);

    size_t idx = dest_len;
    size_t n = idx + src_len;

    while (idx < n) {
        dest[idx] = src[idx - dest_len];
        idx++;
    }

    dest[idx] = '\0';

    return dest;
}

char *strchr(const char *s, int c) {
    int n = strlen(s);
    for(int i=0;i<n;i++) {
        if(s[i] == c) {
            return (char*)(s+i);
        }
    }

    if (s[n] == c) return (char*)(s+n);

    return NULL;
}


char *strncat(char *dest, const char *src, size_t n) {
    size_t dest_len = strlen(dest);
    size_t src_len = strlen(src);

    size_t idx = dest_len;
    size_t end = idx+n;

    while (idx < end) {
        dest[idx] = src[idx - dest_len];
        idx++;
    }

    dest[idx] = '\0';

    return dest;
}

//Extract the initial token in stringp that is delimited by one of the bytes in delim.
char *strsep(char **stringp, const char *delim) {

}

//Calculate the length of the starting segment in the string s that consists entirely of bytes in accept.
//TODO: llm assisted fix
size_t strspn(const char *s, const char *accept) {
    size_t i = 0;

    // s[i] != '\0' guard: strchr also matches the terminator
    while (s[i] != '\0' && strchr(accept, s[i]) != NULL) {
        i++;
    }

    return i;
}


//Transforms src to the current locale and copies the first n bytes to dest.
size_t strxfrm(char *dest, const char *src, size_t n) {
    for(int i=0;i<n;i++) {
        dest[i] = src[i];
    }
}

int strcmp(const char *s1, const char *s2) {
    if (s1 == NULL || s2 == NULL) return 0;

    int i = 0;
    int j = 0;
    while(s1[i] != '\0' && s2[j] != '\0') {
        if (s1[i] == s2[j]) {
            i++;
            j++;
            continue;
        }

        if (s1[i] > s2[j]) return 1;
        else return -1;
    }

    //TODO: llm assisted fix
    // one (or both) strings ended: compare the terminator against the other char
    unsigned char c1 = (unsigned char)s1[i];
    unsigned char c2 = (unsigned char)s2[j];
    if (c1 > c2) return 1;
    if (c1 < c2) return -1;
    return 0;
}



int cal_str_hash(const char* str, const int n) {
    if (n == 0) return 0;

    const int q = 1000000007;
    const int d = 256;

    int ptr = 0;
    int hash = 0;
    hash += (str[0]-'0')%q;
    while(ptr<n) {
        hash += (hash*d + (str[ptr]-'0'))%q;
        ptr++;
    }

    return hash;
}

/*
(t(0,4)-txn[0]*d^(m-1))*d + txt[5]%q

*/
int cal_sub_str_hash(const char* str, const int n, size_t l, size_t r) {
    if (n == 0) return 0;

    const int q = 1000000007;
    const int d = 256;

    int ptr = l;
    int hash = 0;
    hash += (str[l]-'0')%q;
    while(ptr<r) {
        hash += (hash*d + (str[ptr]-'0'))%q;
        ptr++;
    }

    return hash;

}

// calculate hash str, populate hash
// int calculate_hash(const char* str, const int n, int* hash) {
//     if (n == 0) return 0;

//     if (hash == NULL) hash = malloc(sizeof(int)*n);

//     const int q = 1000000007;
//     const int d = 256;

//     int ptr = 0;
//     hash[ptr++] = (str[0]-'0')%q;
//     while(ptr<n) {
//         hash[ptr] = ((str[ptr-1]-'0')*d + (str[ptr]-'0'))%q;
//         ptr++;
//     }

// }

// string matching with rabin_karp
// using rolling hash
void rabin_karp(char* str, const char* match) {
    size_t n = strlen(str);
    size_t match_n = strlen(match);
    if (n == 0 || match_n == 0 || n < match_n) return;

    /*
    For a string s of length m, the simple hash is 
    hash(s) = (s[0] × d(m−1) + s[1] × d(m−2) + ... + s[m−1] × d0) % q

    d is the size of the input alphabet (commonly 256 for ASCII characters)
    q is a prime number used as modulus (commonly 101, 1000000007, etc.)

    hash(0) = s[0]%q
    hash(1) = (s[0]*d + s[1])%q
    hash(2) = (s[1]*d + s[2])%q
    */

    int match_hash = cal_str_hash(match, match_n);
    printf("match_hash: %d\n", match_hash);

    for(int ptr=match_n-1;ptr<n;ptr++) {
        //TODO: improve cal_sub_str_hash logic
        int cal_hash = cal_sub_str_hash(str, n, ptr-(match_n-1), ptr);
        printf("cal_hash(%ld, %d): %d\n", ptr-(match_n-1), ptr, cal_hash);
        if (cal_hash != match_hash) {
            continue;
        }

        // found match
        printf("found match\n");
        return;
    }

    printf("not found match\n");
}

// int main() {
//     // rabin_karp("Harsh", "ars");
//     char* buff = malloc(sizeof(char)*4);
//     char* src = "Harsh";

//     buff = strcpy(buff, src);
//     printf("buff: %s\n", buff);

//     free(buff);
//     return 0;
// }

// char* base_str;
// int ptr = 0;

// char *strtok(char *str, const char *delim) {
//     if (str != NULL) { //first call
//         base_str = str;
//         ptr = 0;

//         // find delim
//     }

//     int left = ptr;
//     while(base_str[left] != '\0') {
//         if (base_str[left] != delim) {
//             left++;
//         }

//         //return
        
//     }

//     ptr = left;
//     return NULL;
// }
