/*
 * A022484  Number of 1's in n-th term of A022482.
 * https://oeis.org/A022484
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = number of 1's in A022482(n), where A022482(1) = 2 and
 *            A022482(k+1) describes A022482(k) read from the right (run
 *            count, then digit)
 * Range:     u8 n <= 20, u16 n <= 39, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    char *prev = (char *)malloc(2);
    if (!prev) return 0;
    prev[0] = '2';
    prev[1] = '\0';
    size_t prev_len = 1;

    for (idx_t i = 2; i <= n; ++i) {
        char *curr = (char *)malloc(prev_len * 2 + 32);
        if (!curr) { free(prev); return 0; }
        size_t out = 0;
        size_t pos = prev_len;
        while (pos > 0) {
            char d = prev[pos - 1];
            size_t cnt = 1;
            pos--;
            while (pos > 0 && prev[pos - 1] == d) { cnt++; pos--; }
            char tmp[24];
            size_t l = 0;
            while (cnt) { tmp[l++] = (char)('0' + cnt % 10); cnt /= 10; }
            while (l) curr[out++] = tmp[--l];
            curr[out++] = d;
        }
        curr[out] = '\0';
        free(prev);
        prev = curr;
        prev_len = out;
    }

    unsigned long long ones = 0;
    for (size_t k = 0; k < prev_len; ++k)
        if (prev[k] == '1') ones++;
    free(prev);
    return (seq_t)ones;
}
