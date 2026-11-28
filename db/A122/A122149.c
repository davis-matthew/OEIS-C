/*
 * A122149  Period of A002067 mod n.
 * https://oeis.org/A122149
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   period of A002067(k) mod n, where A002067: a(k) = Sum_{j=0..k-1}
 *            binomial(2k,2j)*a(j)*a(k-j-1), a(0) = 1; computed by brute force
 *            with a Pascal row mod n and period detection on the tail
 * Range:     u8 n <= 24, u16 n <= 24, u32 n <= 24, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    seq_t M = (seq_t)n;
    if (n <= 1) return 1;
    size_t N = 256;
    for (;;) {
        seq_t *val = mem_new(seq_t, N);
        seq_t *row = mem_new(seq_t, 2 * N + 2);
        size_t r = 0;
        row[0] = (seq_t)1 % M;
        val[0] = (seq_t)1 % M;
        for (size_t m = 1; m < N; m++) {
            while (r < 2 * m) {
                r++;
                row[r] = (seq_t)1 % M;
                for (size_t j = r - 1; j >= 1; j--) {
                    row[j] = (row[j] + row[j - 1]) % M;
                }
            }
            seq_t s = 0;
            for (size_t k = 0; k < m; k++) {
                seq_t t = (row[2 * k] * val[k]) % M;
                t = (t * val[m - 1 - k]) % M;
                s = (s + t) % M;
            }
            val[m] = s;
        }
        size_t found = 0;
        for (size_t p = 1; p <= N / 4; p++) {
            int ok = 1;
            for (size_t k = N / 2; k + p < N; k++) {
                if (val[k] != val[k + p]) { ok = 0; break; }
            }
            if (ok) { found = p; break; }
        }
        mem_free(val);
        mem_free(row);
        if (found) return (seq_t)found;
        N *= 2;
    }
}
