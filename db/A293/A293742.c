/*
 * A293742  Number of sets of nonempty words with a total of n letters over
 *          ternary alphabet such that within each prefix of a word every
 *          letter of the alphabet is at least as frequent as the subsequent
 *          alphabet letter.
 * https://oeis.org/A293742
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f.: Product_{j>=1} (1+x^j)^A001006(j), A001006 = Motzkin
 *            numbers (a(0)=a(1)=1, a(n)=a(n-1)+Sum_{k=0..n-2} a(k)a(n-2-k))
 * Range:     u8 n <= 6, u16 n <= 12, u32 n <= 22, u64 n <= 43, u128 n <= 84,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A293742_gcd(seq_t x, seq_t y) {
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    seq_t *M = mem_new(seq_t, N + 2);
    seq_t *f = mem_new(seq_t, N + 1);
    seq_t *C = mem_new(seq_t, N + 2);
    M[0] = 1;
    if (N >= 1) M[1] = 1;
    for (size_t i = 2; i <= N; i++) {
        seq_t s = 0;
        for (size_t k = 0; k + 2 <= i; k++) s = s + M[k] * M[i - 2 - k];
        M[i] = M[i - 1] + s;
    }
    f[0] = 1;
    for (size_t j = 1; j <= N; j++) {
        seq_t m = M[j];
        size_t K = N / j;
        C[0] = 1;
        for (size_t k = 1; k <= K; k++) {
            if ((seq_t)k > m) {
                C[k] = 0;
                continue;
            }
            seq_t prev = C[k - 1];
            if (prev == 0) { C[k] = 0; continue; }
            seq_t kk = (seq_t)k;
            seq_t g = A293742_gcd(prev, kk);
            seq_t p2 = prev / g;
            seq_t k2 = kk / g;
            seq_t t = (m - kk + 1) / k2;
            C[k] = p2 * t;
        }
        for (size_t s = N; s >= j; s--) {
            seq_t acc = f[s];
            for (size_t k = 1; k * j <= s; k++) {
                if (C[k] == 0) break;
                acc = acc + f[s - k * j] * C[k];
            }
            f[s] = acc;
        }
    }
    seq_t res = f[N];
    mem_free(M);
    mem_free(f);
    mem_free(C);
    return res;
}
