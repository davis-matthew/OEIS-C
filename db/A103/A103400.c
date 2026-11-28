/*
 * A103400  Semiprimes in A103380.
 * https://oeis.org/A103400
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   values of A103380 (a(n) = a(n-12) + a(n-13), a(1..13) = 1) that
 *            are semiprimes (A001358), listed as distinct values in
 *            increasing order; computed by generating A103380 and testing
 *            each distinct value
 * Range:     u8 n <= 12, u16 n <= 22, u32 n <= 31, u64 n <= 31, u128 n <= 31,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 31 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include "../utils/mem.h"

static int A103400_is_semiprime(seq_t num) {
    int count = 0;
    seq_t temp = num;
    if (temp < 2) return 0;
    while (temp % 2 == 0) {
        count++;
        temp /= 2;
        if (count > 2) return 0;
    }
    for (seq_t d = 3; d * d <= temp; d += 2) {
        while (temp % d == 0) {
            count++;
            temp /= d;
            if (count > 2) return 0;
        }
    }
    if (temp > 1) count++;
    return count == 2;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    seq_t *w = mem_new(seq_t, 13);
    if (w == (seq_t *)0) return 0;
    for (int k = 0; k < 13; ++k) w[k] = 1;

    seq_t result = 0;
    idx_t found = 0;
    seq_t last = 0;
    for (idx_t i = 1; ; ++i) {
        seq_t v;
        if (i <= 13) {
            v = 1;
        } else {
            int p = (int)(i % 13);
            int q = (int)((i + 1) % 13); /* index i-12 */
            seq_t s = w[p] + w[q];
            if (s < w[p]) break; /* overflow */
            w[p] = s;
            v = s;
        }
        if (v != last) {
            last = v;
            if (A103400_is_semiprime(v)) {
                found++;
                if (found == n) { result = v; break; }
            }
        }
    }
    mem_free(w);
    return result;
}
