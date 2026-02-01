/**
 * string.c - String utility implementation
 * 
 * Implements basic string comparison and manipulation functions.
 */

#include "string.h"

/**
 * Compare two null-terminated strings for equality.
 * Compares character by character until one string ends.
 */
int str_eq(const char* a, const char* b) {
    while (*a && *b) {
        if (*a != *b) return 0;
        a++; b++;
    }
    return *a == *b;
}
