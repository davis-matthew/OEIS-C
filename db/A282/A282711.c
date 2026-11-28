/*
 * A282711  a(n) is the number of terms of A003052 that are <= n.
 * https://oeis.org/A282711
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of self numbers (A003052) <= n; computed by
 *            sieving m + digitsum(m) up to n and counting survivors
 * Range:     u8 n <= 92, u16 n <= 92, u32 n <= 92, u64 n <= 92, u128 n <= 92,
 *            big any n
 * Validated: partial, pass, 92 terms through n = 92 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n) {
    if (n == 0) return 0;
    size_t N = (size_t)n;
    bool *mark = (bool *)malloc((N + 1) * sizeof(bool));
    if (mark == NULL) return 0;
    for (size_t i = 0; i <= N; i++) mark[i] = false;
    for (size_t m = 1; m <= N; m++) {
        size_t t = m;
        size_t ds = 0;
        while (t > 0) {
            ds += t % 10;
            t /= 10;
        }
        size_t k = m + ds;
        if (k <= N) mark[k] = true;
    }
    uint64_t count = 0;
    for (size_t k = 1; k <= N; k++) {
        if (!mark[k]) count++;
    }
    free(mark);
    return (seq_t)count;
}
