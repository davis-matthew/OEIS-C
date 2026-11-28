/*
 * A038131  Second earliest sequence of 6 primes according to the rules
 *          stipulated in A005150.
 * https://oeis.org/A038131
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  fini, full, nonn, base
 * Formula:   a(1) = 120777781 (start of the second 6-term all-prime
 *            look-and-say run); a(n+1) = A045918(a(n)), the look-and-say step
 *            as in A005150
 * Range:     u8 none, u16 none, u32 n <= 1, u64 n <= 3, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 6 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static char *A038131_step(const char *prev) {
    size_t len = strlen(prev);
    char *next = (char *)malloc(len * 2 + 16);
    size_t pos = 0;
    size_t j = 0;
    while (prev[j] != '\0') {
        char d = prev[j];
        int count = 0;
        while (prev[j] == d) { count++; j++; }
        pos += (size_t)sprintf(next + pos, "%d%c", count, d);
    }
    next[pos] = '\0';
    return next;
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    char *cur = (char *)malloc(16);
    strcpy(cur, "120777781");
    for (idx_t i = 1; i < n; i++) {
        char *nx = A038131_step(cur);
        free(cur);
        cur = nx;
    }
    seq_t result = 0;
    for (size_t i = 0; cur[i] != '\0'; i++) {
        result = result * 10 + (seq_t)(cur[i] - '0');
    }
    free(cur);
    return result;
}
