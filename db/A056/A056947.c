/*
 * A056947  Theta series of nonexistent Niemeier lattice of Coxeter number 1.
 * https://oeis.org/A056947
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A029828(n) - 48936*A000594(n))/691, a(0) = 1; computed
 *            as 94*s - 70*t + 566*((s - t)/691) with s = sigma_11(n), t =
 *            tau(n)
 * Range:     u8 n <= 1, u16 n <= 1, u32 n <= 4, u64 n <= 37, u128 n <= 2104,
 *            big any n
 * Validated: full, pass, 20001 terms through n = 20000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A000594_T = 0;
static idx_t A000594_cap = 0;

static void A000594_build(idx_t N) {
    seq_t *R = mem_new(seq_t, (size_t)N);
    seq_t *S = mem_new(seq_t, (size_t)N);
    idx_t cnt = 0, m, i, k, step;
    idx_t *tri, *wt;
    int *neg;
    if (A000594_T) mem_free(A000594_T);
    while (cnt * (cnt + 1) / 2 < N) cnt++;
    tri = (idx_t *)malloc(sizeof(idx_t) * (cnt + 1));
    wt = (idx_t *)malloc(sizeof(idx_t) * (cnt + 1));
    neg = (int *)malloc(sizeof(int) * (cnt + 1));
    for (m = 0; m < cnt; m++) {
        tri[m] = m * (m + 1) / 2;
        wt[m] = 2 * m + 1;
        neg[m] = (int)(m & 1);
        if (neg[m]) R[tri[m]] -= wt[m];
        else R[tri[m]] += wt[m];
    }
    for (step = 0; step < 7; step++) {
        for (i = 0; i < N; i++) S[i] = 0;
        for (i = 0; i < N; i++) {
            if (R[i] == 0) continue;
            for (k = 0; k < cnt && i + tri[k] < N; k++) {
                if (neg[k]) S[i + tri[k]] -= R[i] * wt[k];
                else S[i + tri[k]] += R[i] * wt[k];
            }
        }
        { seq_t *t = R; R = S; S = t; }
    }
    free(tri);
    free(wt);
    free(neg);
    mem_free(S);
    A000594_T = R;
    A000594_cap = N;
}

static seq_t A000594_a(idx_t n) {
    if (n > A000594_cap) {
        idx_t N = 2 * A000594_cap;
        if (N < 64) N = 64;
        if (N < n) N = n;
        A000594_build(N);
    }
    return A000594_T[n - 1];
}

static seq_t sigma11_local(idx_t n) {
    idx_t temp = n;
    seq_t sigma_v = (seq_t)1;
    for (idx_t p = 2; p <= temp / p; ++p) {
        if (temp % p == 0) {
            idx_t e = 0;
            while (temp % p == 0) {
                temp /= p;
                ++e;
            }
            seq_t p_pow = (seq_t)1;
            for (idx_t i = 0; i < 11; ++i) p_pow *= (seq_t)p;
            seq_t sum = (seq_t)0;
            seq_t term = (seq_t)1;
            for (idx_t k = 0; k <= e; ++k) {
                sum += term;
                term *= p_pow;
            }
            sigma_v *= sum;
        }
    }
    if (temp > 1) {
        seq_t p_pow = (seq_t)1;
        for (idx_t i = 0; i < 11; ++i) p_pow *= (seq_t)temp;
        sigma_v *= ((seq_t)1 + p_pow);
    }
    return sigma_v;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    seq_t s = sigma11_local(n);
    seq_t t = A000594_a(n);
    seq_t q = (s - t) / (seq_t)691;
    return (seq_t)94 * s + (seq_t)566 * q - (seq_t)70 * t;
}
