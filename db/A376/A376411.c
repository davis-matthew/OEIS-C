/*
 * A376411  a(n) is the number of terms less than A276086(n) in the range of
 *          A276086, where A276086 is the primorial base exp-function.
 * https://oeis.org/A376411
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A377982(A276086(n)) - 1, where A276086(n) = Prod
 *            prime(k+1)^d_k for the primorial-base digits d_k of n, and
 *            A377982(N) = #{m<=N with no divisor p^p} by inclusion-exclusion
 *            over primes p with p^p <= N
 * Range:     u8 n <= 16, u16 n <= 58, u32 n <= 416, u64 n <= 419,
 *            u128 n <= 419, big any n
 * Validated: full, pass, 420 terms through n = 419 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

static idx_t A376411_prime(idx_t k)
{
    idx_t c = 1;
    idx_t cnt = 0;
    while (cnt < k) {
        c++;
        bool ok = true;
        for (idx_t d = 2; d * d <= c; d++)
            if (c % d == 0) { ok = false; break; }
        if (ok) cnt++;
    }
    return c;
}

static void A376411_dfs(const seq_t *f, size_t cnt, size_t start, seq_t N,
                        seq_t prod, int bits, seq_t *pos, seq_t *neg)
{
    for (size_t j = start; j < cnt; ++j) {
        if (prod > N / f[j]) continue;
        seq_t np = prod * f[j];
        if ((bits + 1) & 1) *neg += N / np;
        else                *pos += N / np;
        A376411_dfs(f, cnt, j + 1, N, np, bits + 1, pos, neg);
    }
}

seq_t a(idx_t n)
{
    /* A276086(n) */
    seq_t N = 1;
    idx_t m = n;
    for (idx_t k = 1; m > 0; ++k) {
        idx_t p = A376411_prime(k);
        idx_t d = m % p;
        m /= p;
        for (idx_t i = 0; i < d; ++i) N *= (seq_t)p;
    }

    /* primes with p^p <= N */
    seq_t f[64];
    size_t cnt = 0;
    for (idx_t p = 2; cnt < 64; ++p) {
        bool pr = true;
        for (idx_t d = 2; d * d <= p; d++)
            if (p % d == 0) { pr = false; break; }
        if (!pr) continue;
        seq_t r = 1;
        bool over = false;
        for (idx_t i = 0; i < p; ++i) {
            if (r > N / (seq_t)p) { over = true; break; }
            r *= (seq_t)p;
        }
        if (over) break;
        f[cnt++] = r;
    }

    seq_t pos = 0, neg = 0;
    A376411_dfs(f, cnt, 0, N, (seq_t)1, 0, &pos, &neg);
    return N + pos - neg - 1;
}
