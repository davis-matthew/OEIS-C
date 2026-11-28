/*
 * A190842  Integers in (1+A190803)/3.
 * https://oeis.org/A190842
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th integer y with 3y-1 in A190803, i.e. y in A190803 or
 *            (y even and 3y/2 in A190803); computed by sieve-style generation
 *            of A190803 with a doubling limit
 * Range:     u8 n <= 74, u16 n <= 74, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 74 terms through n = 74 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    unsigned long long L = 256;
    if (n == 0) return (seq_t)0;
    for (;;) {
        unsigned char *arr = (unsigned char *)calloc((size_t)L + 1, 1);
        unsigned long long x, y, cnt = 0, lim = 2 * L / 3;
        if (!arr) return (seq_t)0;
        arr[1] = 1;
        for (x = 1; x <= L; x++) {
            if (!arr[x]) continue;
            if (2 * x - 1 <= L) arr[2 * x - 1] = 1;
            if (3 * x - 1 <= L) arr[3 * x - 1] = 1;
        }
        for (y = 1; y <= lim; y++) {
            if (arr[y] || ((y & 1ULL) == 0 && arr[3 * y / 2])) {
                cnt++;
                if (cnt == (unsigned long long)n) {
                    free(arr);
                    return (seq_t)y;
                }
            }
        }
        free(arr);
        L *= 2;
    }
}
