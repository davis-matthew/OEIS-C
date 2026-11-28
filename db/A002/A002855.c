/*
 * A002855  {m + n: m in A002382, n in A002381}.
 * https://oeis.org/A002855
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th smallest distinct value of m + k, m in A002382
 *            ((p^2-49)/120, p prime ≡ ±2 mod 5, p>5), k in A002381
 *            ((p^2-1)/120, p=1 or prime ≡ ±1 mod 5); computed by sieve and
 *            sumset marking
 * Range:     u8 n <= 167, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n) {
    uint64_t X = 2 * (uint64_t)n + 200;
    for (;;) {
        uint64_t L = 1;
        while (L * L <= 120 * X + 200) L++;
        L += 2;
        bool *comp = (bool *)malloc(L + 1);
        memset(comp, 0, L + 1);
        for (uint64_t i = 2; i * i <= L; i++)
            if (!comp[i])
                for (uint64_t j = i * i; j <= L; j += i) comp[j] = true;

        uint64_t *A = (uint64_t *)malloc((L + 2) * sizeof(uint64_t));
        uint64_t *B = (uint64_t *)malloc((L + 2) * sizeof(uint64_t));
        size_t na = 0, nb = 0;
        B[nb++] = 0; /* p = 1 for A002381 */
        for (uint64_t p = 7; p <= L; p++) {
            if (comp[p]) continue;
            uint64_t r = p % 5;
            if (r == 1 || r == 4) {
                uint64_t v = (p * p - 1) / 120;
                if (v <= X) B[nb++] = v;
            } else if (r == 2 || r == 3) {
                uint64_t v = (p * p - 49) / 120;
                if (v <= X) A[na++] = v;
            }
        }
        unsigned char *mark = (unsigned char *)malloc(X + 1);
        memset(mark, 0, X + 1);
        for (size_t i = 0; i < na; i++)
            for (size_t j = 0; j < nb; j++) {
                uint64_t s = A[i] + B[j];
                if (s <= X) mark[s] = 1;
            }
        uint64_t count = 0;
        seq_t result = 0;
        bool found = false;
        for (uint64_t v = 0; v <= X; v++) {
            if (mark[v]) {
                count++;
                if (count == (uint64_t)n) {
                    result = (seq_t)v;
                    found = true;
                    break;
                }
            }
        }
        free(comp);
        free(A);
        free(B);
        free(mark);
        if (found) return result;
        X *= 2;
    }
}
