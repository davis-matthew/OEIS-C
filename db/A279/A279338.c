/*
 * A279338  a(1) = 1, for n > 1, if A079559(n) = 0, a(n) = 2*a(A256992(n)),
 *          otherwise a(n) = A003961(a(A256992(n))).
 * https://oeis.org/A279338
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(1) = 1; for n > 1, if n is in A055938 then a(n) =
 *            2*a(A256992(n)), otherwise a(n) = A003961(a(A256992(n)))
 * Range:     u8 n <= 72, u16 n <= 766, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static idx_t A279338_f(idx_t k) {
    idx_t p = 0, t = k;
    while (t) { p += t & 1; t >>= 1; }
    return 2 * k - p;
}

/* Returns position of n; sets *inA005187 true if n = 2k - popcount(k). */
static idx_t A279338_pos(idx_t n, bool *inA005187) {
    idx_t k = n / 2;
    if (k < 1) k = 1;
    while (A279338_f(k) < n) k++;
    if (A279338_f(k) == n) { *inA005187 = true; return k; }
    *inA005187 = false;
    return n - (k - 1);
}

seq_t a(idx_t n) {
    char ops[160];
    int cnt = 0;
    while (n > 1) {
        bool inA;
        idx_t m = A279338_pos(n, &inA);
        ops[cnt++] = inA ? 1 : 0;   /* 1: A003961 shift, 0: multiply by 2 */
        n = m;
    }
    int e[200];
    int len = 1;
    for (int i = 0; i < 200; i++) e[i] = 0;
    for (int j = cnt - 1; j >= 0; j--) {
        if (ops[j] == 0) {
            e[0]++;
        } else {
            for (int i = len; i >= 1; i--) e[i] = e[i - 1];
            e[0] = 0;
            len++;
        }
    }
    uint64_t primes[200];
    int pc = 0;
    for (uint64_t c = 2; pc < len; c++) {
        bool ok = true;
        for (int i = 0; i < pc && primes[i] * primes[i] <= c; i++)
            if (c % primes[i] == 0) { ok = false; break; }
        if (ok) primes[pc++] = c;
    }
    seq_t r = 1;
    for (int i = 0; i < len; i++)
        for (int j = 0; j < e[i]; j++)
            r *= (seq_t)primes[i];
    return r;
}
