/*
 * A060309  A001067 appears to count the periodic points for a certain map. If
 *          so, then this is the sequence of the numbers of orbits of length
 *          n.
 * https://oeis.org/A060309
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/n) * |Sum_{d|n} mu(d) * A001067(n/d)| for n != 2, a(2)
 *            = 0, where A001067(k) = (-1)^(k-1) *
 *            numerator(|Bernoulli(2k)|/(2k)) is signed
 * Range:     u8 n <= 7, u16 n <= 11, u32 n <= 14, u64 n <= 20, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   bit_length_u64, is_prime_u64, mobius_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/bit_length_u64.h"
#include "../utils/is_prime_u64.h"
#include "../utils/mobius_idx.h"

static void A001067_add_limbs(uint32_t *a, size_t cap, const uint32_t *b, size_t lb) {
    uint64_t carry = 0;
    size_t i;
    for (i = 0; i < cap && (i < lb || carry); i++) {
        uint64_t v = (uint64_t)a[i] + carry + (i < lb ? b[i] : 0);
        a[i] = (uint32_t)v;
        carry = v >> 32;
    }
}

static size_t A001067_shr_limbs(uint32_t *dst, const uint32_t *src, size_t len, uint64_t s) {
    size_t limb = (size_t)(s / 32), i, out;
    unsigned bit = (unsigned)(s % 32);
    if (limb >= len) return 0;
    out = len - limb;
    for (i = 0; i < out; i++) {
        uint64_t v = (uint64_t)src[i + limb] >> bit;
        if (bit && i + limb + 1 < len)
            v |= ((uint64_t)src[i + limb + 1] << (32 - bit));
        dst[i] = (uint32_t)v;
    }
    while (out > 0 && dst[out - 1] == 0) out--;
    return out;
}

static uint32_t **A001067_tl = NULL;
static size_t *A001067_tlen = NULL;
static idx_t A001067_tN = 0;

static void A001067_build(idx_t N) {
    idx_t j, k;
    uint64_t bits = 0;
    if (A001067_tl) {
        for (j = 1; j <= A001067_tN; j++) free(A001067_tl[j]);
        free(A001067_tl);
        free(A001067_tlen);
    }
    A001067_tl = (uint32_t **)calloc(N + 1, sizeof(uint32_t *));
    A001067_tlen = (size_t *)calloc(N + 1, sizeof(size_t));
    for (j = 1; j <= N; j++) {
        bits += (uint64_t)bit_length_u64(2 * j - 1) + (uint64_t)bit_length_u64(2 * j);
        A001067_tl[j] = (uint32_t *)calloc(bits / 32 + 4, sizeof(uint32_t));
    }
    A001067_tl[1][0] = 1;
    A001067_tlen[1] = 1;
    for (j = 2; j <= N; j++) {
        uint64_t carry = 0, m = j - 1;
        size_t i, L = A001067_tlen[j - 1];
        for (i = 0; i < L; i++) {
            uint64_t v = m * A001067_tl[j - 1][i] + carry;
            A001067_tl[j][i] = (uint32_t)v;
            carry = v >> 32;
        }
        while (carry) { A001067_tl[j][L++] = (uint32_t)carry; carry >>= 32; }
        A001067_tlen[j] = L;
    }
    for (k = 2; k <= N; k++) {
        for (j = k; j <= N; j++) {
            uint64_t a = j - k, b = j - k + 2, carry = 0;
            const uint32_t *P = A001067_tl[j - 1];
            uint32_t *Q = A001067_tl[j];
            size_t lp = A001067_tlen[j - 1], lq = A001067_tlen[j];
            size_t L = lp > lq ? lp : lq, i;
            for (i = 0; i < L; i++) {
                uint64_t v = carry;
                if (a && i < lp) v += a * P[i];
                if (i < lq) v += b * Q[i];
                Q[i] = (uint32_t)v;
                carry = v >> 32;
            }
            while (carry) { Q[L++] = (uint32_t)carry; carry >>= 32; }
            A001067_tlen[j] = L;
        }
    }
    A001067_tN = N;
}

/* magnitude of A001067(n) as 32-bit limbs; returns length, *out owned by caller */
static size_t A001067_mag(idx_t n, uint32_t **out) {
    uint64_t m = 2 * n, d, cnt = 0;
    size_t xcap, xl, yl, fcap, i;
    uint32_t *X, *Y, *F, *tmp;
    uint64_t y0, f0, M, inv, e;
    int it;

    if (n > A001067_tN) {
        idx_t N = A001067_tN + A001067_tN / 2;
        if (N < n) N = n;
        if (N < 16) N = 16;
        A001067_build(N);
    }

    for (d = 1; d <= m; d++)
        if (m % d == 0 && is_prime_u64(d + 1)) {
            uint64_t p = d + 1, t = m;
            cnt++;
            while (t % p == 0) { cnt++; t /= p; }
        }

    xcap = A001067_tlen[n] + (size_t)cnt + 4;
    X = (uint32_t *)calloc(xcap, sizeof(uint32_t));
    memcpy(X, A001067_tl[n], A001067_tlen[n] * sizeof(uint32_t));
    xl = A001067_tlen[n];
    for (d = 1; d <= m; d++)
        if (m % d == 0 && is_prime_u64(d + 1)) {
            uint64_t p = d + 1, t = m, c = 1;
            while (t % p == 0) { c++; t /= p; }
            while (c--) {
                uint64_t carry = 0;
                for (i = 0; i < xl; i++) {
                    uint64_t w = p * X[i] + carry;
                    X[i] = (uint32_t)w;
                    carry = w >> 32;
                }
                while (carry) { X[xl++] = (uint32_t)carry; carry >>= 32; }
            }
        }

    Y = (uint32_t *)calloc(xl + 2, sizeof(uint32_t));
    yl = A001067_shr_limbs(Y, X, xl, m);

    fcap = yl + 3;
    F = (uint32_t *)calloc(fcap, sizeof(uint32_t));
    tmp = (uint32_t *)calloc(yl + 2, sizeof(uint32_t));
    {
        uint64_t s;
        for (s = m; s < (uint64_t)yl * 32; s += m) {
            size_t tlg = A001067_shr_limbs(tmp, Y, yl, s);
            if (tlg == 0) break;
            A001067_add_limbs(F, fcap, tmp, tlg);
        }
    }

    y0 = (yl > 0 ? Y[0] : 0) | ((uint64_t)(yl > 1 ? Y[1] : 0) << 32);
    f0 = (uint64_t)F[0] | ((uint64_t)F[1] << 32);
    M = m >= 64 ? ~(uint64_t)0 : (((uint64_t)1 << m) - 1);
    inv = M;
    for (it = 0; it < 6; it++) inv *= 2 - M * inv;
    e = y0 * inv - f0;
    {
        uint32_t ev[2];
        ev[0] = (uint32_t)e;
        ev[1] = (uint32_t)(e >> 32);
        A001067_add_limbs(F, fcap, ev, 2);
    }

    free(X);
    free(Y);
    free(tmp);
    {
        size_t fl = fcap;
        while (fl > 0 && F[fl - 1] == 0) fl--;
        *out = F;
        return fl;
    }
}

seq_t a(idx_t n) {
    idx_t d, nd = 0, j;
    uint32_t **T;
    size_t *L, cap = 0, i;
    int *sg;
    uint32_t *Pos, *Neg, *R, *S;
    int cmp = 0;
    seq_t v = 0;

    if (n == 2) return 0;

    for (d = 1; d <= n; d++) if (n % d == 0) nd++;
    T = (uint32_t **)calloc(nd + 1, sizeof(uint32_t *));
    L = (size_t *)calloc(nd + 1, sizeof(size_t));
    sg = (int *)calloc(nd + 1, sizeof(int));
    nd = 0;
    for (d = 1; d <= n; d++) {
        int mu;
        idx_t k;
        if (n % d != 0) continue;
        mu = mobius_idx(d);
        if (mu == 0) continue;
        k = n / d;
        L[nd] = A001067_mag(k, &T[nd]);
        sg[nd] = mu * ((k % 2 == 1) ? 1 : -1);
        if (L[nd] > cap) cap = L[nd];
        nd++;
    }
    cap += 4;
    Pos = (uint32_t *)calloc(cap, sizeof(uint32_t));
    Neg = (uint32_t *)calloc(cap, sizeof(uint32_t));
    for (j = 0; j < nd; j++) {
        if (sg[j] > 0) A001067_add_limbs(Pos, cap, T[j], L[j]);
        else A001067_add_limbs(Neg, cap, T[j], L[j]);
        free(T[j]);
    }
    free(T); free(L); free(sg);

    for (i = cap; i-- > 0;) {
        if (Pos[i] != Neg[i]) { cmp = Pos[i] > Neg[i] ? 1 : -1; break; }
    }
    if (cmp >= 0) { R = Pos; S = Neg; } else { R = Neg; S = Pos; }
    {
        int64_t borrow = 0;
        for (i = 0; i < cap; i++) {
            int64_t t = (int64_t)R[i] - (int64_t)S[i] - borrow;
            if (t < 0) { t += ((int64_t)1 << 32); borrow = 1; } else borrow = 0;
            R[i] = (uint32_t)t;
        }
    }
    {
        unsigned __int128 rem = 0;
        for (i = cap; i-- > 0;) {
            unsigned __int128 cur = (rem << 32) | R[i];
            R[i] = (uint32_t)(cur / n);
            rem = cur % n;
        }
    }
    {
        size_t fl = cap;
        while (fl > 0 && R[fl - 1] == 0) fl--;
        for (i = fl; i-- > 0;) {
            v = v * 65536 + (seq_t)(int)(R[i] >> 16);
            v = v * 65536 + (seq_t)(int)(R[i] & 0xffff);
        }
    }
    free(Pos);
    free(Neg);
    return v;
}
