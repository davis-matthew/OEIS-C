/*
 * A351093  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A351091(i) = A351091(j), for all i, j >= 1.
 * https://oeis.org/A351093
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, look
 * Formula:   a(n) = restricted growth sequence transform of A351091, where
 *            A351091(n) = Product_{d | odd part of n} Product_{ternary digit
 *            k of d is 1} prime(k+1). Computed by exact exponent vectors per
 *            odd m, hashed, ranked by first occurrence
 * Range:     u8 n <= 1106, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint32_t *A351093_rk = 0;
static idx_t A351093_M = 0;

static void A351093_build(idx_t M)
{
    size_t K = (size_t)((M + 1) / 2);
    unsigned P = 0;
    idx_t t = M;
    while (t > 0) { ++P; t /= 3; }
    if (P == 0) P = 1;

    uint16_t *cnt = (uint16_t *)calloc(K * P, sizeof(uint16_t));
    uint32_t *rk = (uint32_t *)malloc(K * sizeof(uint32_t));
    size_t tsz = 16;
    while (tsz < 2 * K) tsz <<= 1;
    uint32_t *tab = (uint32_t *)calloc(tsz, sizeof(uint32_t));

    for (idx_t d = 1; d <= M; d += 2) {
        idx_t x = d;
        unsigned pos = 0;
        while (x > 0) {
            if (x % 3 == 1) {
                for (idx_t m = d; m <= M; m += 2 * d)
                    cnt[(size_t)((m - 1) / 2) * P + pos]++;
            }
            x /= 3;
            ++pos;
        }
    }

    uint32_t nextrank = 0;
    for (size_t k = 0; k < K; ++k) {
        const uint16_t *row = cnt + k * P;
        uint64_t h = 1469598103934665603ULL;
        for (unsigned i = 0; i < P; ++i) {
            h ^= row[i];
            h *= 1099511628211ULL;
        }
        h ^= h >> 29;
        size_t s = (size_t)(h & (tsz - 1));
        for (;;) {
            if (tab[s] == 0) {
                tab[s] = (uint32_t)(k + 1);
                rk[k] = ++nextrank;
                break;
            }
            size_t r = tab[s] - 1;
            const uint16_t *rr = cnt + r * P;
            bool eq = true;
            for (unsigned i = 0; i < P; ++i)
                if (rr[i] != row[i]) { eq = false; break; }
            if (eq) { rk[k] = rk[r]; break; }
            s = (s + 1) & (tsz - 1);
        }
    }

    free(cnt);
    free(tab);
    if (A351093_rk) free(A351093_rk);
    A351093_rk = rk;
    A351093_M = M;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    while ((n & 1) == 0)
        n >>= 1;
    if (n > A351093_M) {
        idx_t M = n;
        if (M < 2 * A351093_M) M = 2 * A351093_M;
        if (M < 1023) M = 1023;
        if ((M & 1) == 0) ++M;
        A351093_build(M);
    }
    return (seq_t)A351093_rk[(size_t)((n - 1) / 2)];
}
