/*
 * A398539  Square array T(n, m) read by antidiagonals downwards: T(n, m) is
 *          the m-th n-Knödel number, for n >= 1 and m >= 1.
 * https://oeis.org/A398539
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, nonn, changed
 * Formula:   T(n,m) = m-th composite k > n with lambda(k) | k - n (Carmichael lambda),
 *            read by antidiagonals s = n + m, n = 1..s-1
 * Range:     u8 none, u16 n <= 120, u32 n <= 11325, u64 n <= 11325,
 *            u128 n <= 11325, big any n
 * Validated: full, pass, 11325 terms through n = 11325 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* For every composite k <= L the rows n < k with n == k (mod lambda(k)) and
   n <= R get k appended (k ascending, so rows come out sorted).  L and R are
   doubled until the wanted row holds m entries. */
static uint32_t **row = NULL, *rcnt = NULL, *rcap = NULL;
static uint64_t L = 0, R = 0;

static uint64_t gcd64(uint64_t x, uint64_t y) { while (y) { uint64_t t = x % y; x = y; y = t; } return x; }

static void build(uint64_t NL, uint64_t NR)
{
    if (row) { for (uint64_t i = 0; i <= R; i++) free(row[i]); free(row); free(rcnt); free(rcap); }
    row = (uint32_t **)calloc(NR + 1, sizeof(uint32_t *));
    rcnt = (uint32_t *)calloc(NR + 1, sizeof(uint32_t));
    rcap = (uint32_t *)calloc(NR + 1, sizeof(uint32_t));
    uint32_t *spf = (uint32_t *)calloc(NL + 1, sizeof(uint32_t));
    uint32_t *lam = (uint32_t *)calloc(NL + 1, sizeof(uint32_t));
    for (uint64_t i = 2; i <= NL; i++)
        if (!spf[i]) for (uint64_t j = i; j <= NL; j += i) if (!spf[j]) spf[j] = (uint32_t)i;
    lam[1] = 1;
    for (uint64_t k = 2; k <= NL; k++) {
        uint64_t p = spf[k], q = 1, e = 0, r = k;
        while (r % p == 0) { r /= p; q *= p; e++; }
        uint64_t lp = (p == 2) ? (e == 1 ? 1 : e == 2 ? 2 : q / 4) : q / p * (p - 1);
        uint64_t lr = lam[r];
        lam[k] = (uint32_t)(lp / gcd64(lp, lr) * lr);
        if (spf[k] == k) continue;                 /* prime */
        uint64_t l = lam[k], n0 = k % l ? k % l : l;
        for (uint64_t n = n0; n <= NR && n < k; n += l) {
            if (rcnt[n] == rcap[n]) {
                rcap[n] = rcap[n] ? 2 * rcap[n] : 16;
                row[n] = (uint32_t *)realloc(row[n], rcap[n] * sizeof(uint32_t));
            }
            row[n][rcnt[n]++] = (uint32_t)k;
        }
    }
    free(spf); free(lam);
    L = NL; R = NR;
}

seq_t a(idx_t idx)
{
    uint64_t z = (uint64_t)idx - 1, s = 2;
    while (z >= s - 1) { z -= s - 1; s++; }
    uint64_t n = z + 1, m = s - n;
    if (n > R || !row) build(L ? L : 1 << 16, n < 2 * R ? 2 * R : (n < 64 ? 64 : n));
    while (rcnt[n] < m) build(2 * L, R);
    return (seq_t)row[n][m - 1];
}
