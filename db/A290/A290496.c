/*
 * A290496  First differences of A001751.
 * https://oeis.org/A290496
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001751(n+1) - A001751(n), where A001751 lists the primes
 *            together with 2*primes in increasing order; computed with a
 *            sieve
 * Range:     u8 n <= 87, u16 n <= 87, u32 n <= 87, u64 n <= 87, u128 n <= 87,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 87 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

seq_t a(idx_t n) {
    uint64_t L = 64;
    for (;;) {
        char *comp = (char *)calloc((size_t)(L + 1), 1);
        if (!comp) return 0;
        comp[0] = 1;
        if (L >= 1) comp[1] = 1;
        for (uint64_t i = 2; i * i <= L; i++) {
            if (!comp[i]) {
                for (uint64_t j = i * i; j <= L; j += i) comp[j] = 1;
            }
        }
        uint64_t found = 0, first = 0;
        bool done = false;
        uint64_t res = 0;
        for (uint64_t v = 2; v <= L; v++) {
            bool in_seq = !comp[v];
            if (!in_seq && (v % 2 == 0) && !comp[v / 2] && v / 2 >= 2) in_seq = true;
            if (in_seq) {
                found++;
                if (found == (uint64_t)n) first = v;
                if (found == (uint64_t)n + 1) {
                    res = v - first;
                    done = true;
                    break;
                }
            }
        }
        free(comp);
        if (done) return (seq_t)res;
        L *= 2;
    }
}
