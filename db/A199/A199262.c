/*
 * A199262  Smallest m such that A199238(m) = n.
 * https://oeis.org/A199262
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   search — a(n) = smallest m with m mod A000120(m) = n; for each
 *            popcount k > n, a DP over bit positions finds the smallest m
 *            with popcount k and m == n (mod k)
 * Range:     u8 n <= 7, u16 n <= 15, u32 n <= 31, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 32 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static seq_t A199262_best_for_k(idx_t n, int k, bool *found)
{
    int Lmax = 2 * k + 8;
    int W = k + 1;
    unsigned char *f = (unsigned char *)calloc((size_t)(Lmax + 1) * W * k, 1);
    int *p2 = (int *)malloc(sizeof(int) * (Lmax + 1));
    seq_t res = 0;
    *found = false;
    if (!f || !p2) { free(f); free(p2); return res; }
    p2[0] = 1 % k;
    for (int i = 1; i <= Lmax; i++) p2[i] = (p2[i - 1] * 2) % k;
    f[0] = 1; /* f[0][0][0] */
    for (int i = 0; i < Lmax; i++) {
        for (int c = 0; c <= k; c++) {
            for (int r = 0; r < k; r++) {
                unsigned char v = f[((size_t)i * W + c) * k + r];
                if (!v) continue;
                f[((size_t)(i + 1) * W + c) * k + r] = 1;
                if (c < k) {
                    int nr = (r + p2[i]) % k;
                    f[((size_t)(i + 1) * W + c + 1) * k + nr] = 1;
                }
            }
        }
    }
    int target = (int)(n % (idx_t)k);
    for (int L = k; L <= Lmax; L++) {
        int r = ((target - p2[L - 1]) % k + k) % k;
        int c = k - 1;
        if (!f[((size_t)(L - 1) * W + c) * k + r]) continue;
        seq_t m = (seq_t)1;
        m <<= (L - 1);
        for (int i = L - 2; i >= 0; i--) {
            if (f[((size_t)i * W + c) * k + r]) continue;
            seq_t bit = (seq_t)1;
            bit <<= i;
            m |= bit;
            c--;
            r = ((r - p2[i]) % k + k) % k;
        }
        res = m;
        *found = true;
        break;
    }
    free(f);
    free(p2);
    return res;
}

static unsigned A199262_bitlen(seq_t x)
{
    unsigned b = 0;
    while (x != 0) { x >>= 1; b++; }
    return b;
}

seq_t a(idx_t n)
{
    seq_t best = 0;
    bool have = false;
    for (idx_t k = n + 1; ; k++) {
        if (have && (idx_t)A199262_bitlen(best) <= k) break;
        bool ok;
        seq_t m = A199262_best_for_k(n, (int)k, &ok);
        if (ok && (!have || m < best)) { best = m; have = true; }
        if (!have && k > n + 4000) break;
    }
    return best;
}
