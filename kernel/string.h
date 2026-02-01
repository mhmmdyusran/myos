#pragma once

/**
 * string.h - String utility functions
 * 
 * Provides basic string manipulation functions.
 */

/**
 * Compare two null-terminated strings for equality.
 * 
 * @param a First string pointer
 * @param b Second string pointer
 * @return 1 if strings are equal, 0 otherwise
 */
int str_eq(const char* a, const char* b);
