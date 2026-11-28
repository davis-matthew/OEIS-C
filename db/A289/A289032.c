/*
 * A289032  Decimal expansion of the limiting ratio of consecutive terms of
 *          A288236.
 * https://oeis.org/A289032
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, cons, easy
 * Formula:   a(n) = n-th decimal digit of 1/x0, where x0 is the smallest
 *            positive root of Sum_{k>=0} floor((k+1)*r)*(-x)^k = 0, r =
 *            -4/5+sqrt(6); floor((k+1)*r) = floor((isqrt(150*(k+1)^2) -
 *            4(k+1))/5). x0 is found by bisection in multi-limb fixed point
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

#define RT_LMAX 128
#define RT_NMAX 6000

static uint32_t rt_c[RT_NMAX];
static uint32_t rt_X[RT_LMAX + 2];
static int rt_W = 0;
static int rt_cap = 0;

static uint32_t rt_ck(uint64_t m) {
    uint64_t v = 150ULL * m * m;
    uint64_t s = (uint64_t)sqrt((double)v);
    while (s * s > v) s--;
    while ((s + 1) * (s + 1) <= v) s++;
    return (uint32_t)((s - 4 * m) / 5);
}

static void rt_mulfix(uint32_t *out, const uint32_t *a, const uint32_t *b, int LN, int W) {
    uint32_t prod[2 * RT_LMAX + 8];
    for (int i = 0; i < 2 * LN; i++) prod[i] = 0;
    for (int i = 0; i < LN; i++) {
        uint64_t carry = 0;
        for (int j = 0; j < LN; j++) {
            uint64_t t = (uint64_t)a[i] * b[j] + prod[i + j] + carry;
            prod[i + j] = (uint32_t)t;
            carry = t >> 32;
        }
        prod[i + LN] = (uint32_t)carry;
    }
    for (int j = 0; j < LN; j++) out[j] = prod[W + j];
}

/* returns 1 if f(x) > 0 (nonneg), else 0 */
static int rt_sign(const uint32_t *x, int W, int N) {
    int LN = W + 1;
    uint32_t hm[RT_LMAX + 2], t[RT_LMAX + 2], nm[RT_LMAX + 2];
    int hs = 0;
    for (int i = 0; i < LN; i++) hm[i] = 0;
    hm[W] = rt_c[N - 1];
    for (int k = N - 2; k >= 0; k--) {
        rt_mulfix(t, x, hm, LN, W);
        uint32_t ck = rt_c[k];
        if (hs == 0) {
            /* ck - t */
            int ge;
            if (t[W] != ck) ge = (ck > t[W]);
            else {
                ge = 1;
                for (int i = W - 1; i >= 0; i--) if (t[i] != 0) { ge = 0; break; }
            }
            if (ge) {
                int64_t borrow = 0;
                for (int i = 0; i < LN; i++) {
                    int64_t cv = (i == W) ? (int64_t)ck : 0;
                    int64_t d = cv - (int64_t)t[i] - borrow;
                    if (d < 0) { d += ((int64_t)1 << 32); borrow = 1; } else borrow = 0;
                    nm[i] = (uint32_t)d;
                }
                hs = 0;
            } else {
                int64_t borrow = 0;
                for (int i = 0; i < LN; i++) {
                    int64_t cv = (i == W) ? (int64_t)ck : 0;
                    int64_t d = (int64_t)t[i] - cv - borrow;
                    if (d < 0) { d += ((int64_t)1 << 32); borrow = 1; } else borrow = 0;
                    nm[i] = (uint32_t)d;
                }
                hs = 1;
            }
        } else {
            uint64_t carry = 0;
            for (int i = 0; i < LN; i++) {
                uint64_t cv = (i == W) ? ck : 0;
                uint64_t s = cv + t[i] + carry;
                nm[i] = (uint32_t)s;
                carry = s >> 32;
            }
            hs = 0;
        }
        for (int i = 0; i < LN; i++) hm[i] = nm[i];
    }
    return hs == 0;
}

static void rt_compute(int cap) {
    int bits = cap * 34 / 10 + 96;
    int W = bits / 32 + 1;
    if (W > RT_LMAX - 2) W = RT_LMAX - 2;
    int N = W * 40 + 16;
    if (N > RT_NMAX) N = RT_NMAX;
    for (int k = 0; k < N; k++) rt_c[k] = rt_ck((uint64_t)k + 1);
    int LN = W + 1;
    uint32_t lo[RT_LMAX + 2], hi[RT_LMAX + 2], mid[RT_LMAX + 2];
    for (int i = 0; i < LN; i++) { lo[i] = 0; hi[i] = 0; }
    lo[W - 1] = 0x90000000u;
    hi[W - 1] = 0x92000000u;
    for (int it = 0; it < 32 * W; it++) {
        uint64_t carry = 0;
        for (int i = 0; i < LN; i++) {
            uint64_t s = (uint64_t)lo[i] + hi[i] + carry;
            mid[i] = (uint32_t)s;
            carry = s >> 32;
        }
        for (int i = 0; i < LN; i++) {
            uint32_t nxt = (i + 1 < LN) ? mid[i + 1] : 0;
            mid[i] = (mid[i] >> 1) | (nxt << 31);
        }
        if (rt_sign(mid, W, N)) { for (int i = 0; i < LN; i++) lo[i] = mid[i]; }
        else { for (int i = 0; i < LN; i++) hi[i] = mid[i]; }
    }
    for (int i = 0; i < LN; i++) rt_X[i] = lo[i];
    rt_W = W;
    rt_cap = cap;
}

seq_t a(idx_t n) {
    int m = (int)n;
    if (m < 1) return (seq_t)0;
    if (m > 1000) m = 1000;
    if (rt_W == 0 || m > rt_cap) rt_compute(m < 100 ? 100 : m);
    int W = rt_W;
    int NL = 2 * W + 4;
    uint32_t num[2 * RT_LMAX + 8], R[2 * RT_LMAX + 10], Q[2 * RT_LMAX + 8], Xe[2 * RT_LMAX + 10];
    for (int i = 0; i < NL; i++) { num[i] = 0; Q[i] = 0; }
    for (int i = 0; i < NL + 1; i++) { R[i] = 0; Xe[i] = 0; }
    num[0] = 1;
    for (int e = 1; e < m; e++) {
        uint64_t carry = 0;
        for (int i = 0; i < NL; i++) {
            uint64_t t = (uint64_t)num[i] * 10 + carry;
            num[i] = (uint32_t)t;
            carry = t >> 32;
        }
    }
    /* shift left by W limbs */
    for (int i = NL - 1; i >= 0; i--) num[i] = (i >= W) ? num[i - W] : 0;
    for (int i = 0; i <= W; i++) Xe[i] = rt_X[i];
    for (int bit = NL * 32 - 1; bit >= 0; bit--) {
        uint32_t inb = (num[bit >> 5] >> (bit & 31)) & 1u;
        for (int i = NL; i >= 1; i--) R[i] = (R[i] << 1) | (R[i - 1] >> 31);
        R[0] = (R[0] << 1) | inb;
        int ge = 1;
        for (int i = NL; i >= 0; i--) {
            if (R[i] != Xe[i]) { ge = (R[i] > Xe[i]); break; }
        }
        if (ge) {
            int64_t borrow = 0;
            for (int i = 0; i <= NL; i++) {
                int64_t d = (int64_t)R[i] - (int64_t)Xe[i] - borrow;
                if (d < 0) { d += ((int64_t)1 << 32); borrow = 1; } else borrow = 0;
                R[i] = (uint32_t)d;
            }
            Q[bit >> 5] |= (1u << (bit & 31));
        }
    }
    uint64_t rem = 0;
    for (int i = NL - 1; i >= 0; i--) {
        rem = ((rem << 32) | Q[i]) % 10;
    }
    return (seq_t)rem;
}
