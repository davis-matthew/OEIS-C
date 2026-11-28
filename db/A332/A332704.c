/*
 * A332704  Record indices of the ratio A280008(n) / A002375(n) (Goldbach
 *          conjecture related).
 * https://oeis.org/A332704
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   search; a(k) = k-th record index n>2 where A280008(n)/A002375(n)
 *            = g(n+1)/g(n)-1 is strictly below all earlier ones, g=A002375
 *            computed by bitset convolution
 * Range:     u8 n <= 5, u16 n <= 6, u32 n <= 7, u64 n <= 7, u128 n <= 7,
 *            big any n
 * Validated: partial, pass, 7 terms through n = 7 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t A332704_get64(const uint64_t *a, uint64_t pos) {
    uint64_t wi = pos >> 6, sh = pos & 63;
    uint64_t v = a[wi] >> sh;
    if (sh) v |= a[wi + 1] << (64 - sh);
    return v;
}

static long long A332704_g(const uint64_t *B, const uint64_t *R, uint64_t K, uint64_t m) {
    uint64_t h = (m - 1) / 2, s = K - m + 1, w;
    long long count = 0;
    for (w = 0; w * 64 <= h; w++) {
        uint64_t x = B[w] & A332704_get64(R, s + 64 * w);
        if (w * 64 + 63 > h) {
            uint64_t nb = h - w * 64 + 1;
            x &= (((uint64_t)1) << nb) - 1;
        }
        count += __builtin_popcountll(x);
    }
    return count;
}

static uint64_t A332704_rec[64];
static int A332704_cnt = 0;
static bool A332704_done = false;

static void A332704_build(void) {
    const uint64_t LIM = 300000;
    uint64_t K = LIM + 1, top = 2 * K + 1, i, j, W = K / 64 + 4, n;
    bool *comp = (bool *)calloc((size_t)(top + 1), sizeof(bool));
    uint64_t *B = (uint64_t *)calloc((size_t)W, sizeof(uint64_t));
    uint64_t *R = (uint64_t *)calloc((size_t)W, sizeof(uint64_t));
    long long gcur, gnext, bd = 0, bg = 1;
    if (!comp || !B || !R) { free(comp); free(B); free(R); return; }
    comp[0] = comp[1] = true;
    for (i = 2; i * i <= top; i++)
        if (!comp[i]) for (j = i * i; j <= top; j += i) comp[j] = true;
    for (i = 1; i <= K; i++)
        if (!comp[2 * i + 1]) {
            B[i >> 6] |= ((uint64_t)1) << (i & 63);
            j = K - i;
            R[j >> 6] |= ((uint64_t)1) << (j & 63);
        }
    gcur = A332704_g(B, R, K, 3);
    for (n = 3; n <= LIM; n++) {
        long long d;
        gnext = A332704_g(B, R, K, n + 1);
        d = gnext - gcur;
        if (n == 3 || d * bg < bd * gcur) {
            bd = d; bg = gcur;
            if (A332704_cnt < 64) A332704_rec[A332704_cnt++] = n;
        }
        gcur = gnext;
    }
    free(comp); free(B); free(R);
}

seq_t a(idx_t n) {
    if (!A332704_done) { A332704_build(); A332704_done = true; }
    if (n < 1 || (int)n > A332704_cnt) return 0;
    return (seq_t)A332704_rec[n - 1];
}
