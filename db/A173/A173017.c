/*
 * A173017  A006987(a(n)) = A081181(n).
 * https://oeis.org/A173017
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of A081181(n) = C(floor((3n+1)/2)+1,
 *            floor((n+1)/2)+1) in A006987; computed by counting: the
 *            triangular numbers C(m,2) <= V (m >= 4) are counted directly
 *            with an integer square root, and the binomials C(m,k), k >= 3, m
 *            >= 2k, <= V that are not triangular are listed, sorted, and
 *            co...
 * Range:     u8 n <= 10, u16 n <= 22, u32 n <= 40, u64 n <= 40, u128 n <= 40,
 *            big any n
 * Validated: partial, pass, 39 terms through n = 40 (2026-11-21)
 * Helpers:   gcd, gcd_u128, is_square, is_square_u128, isqrt_seq, isqrt_u128,
 *            mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/gcd.h"
#include "../utils/gcd_u128.h"
#include "../utils/is_square.h"
#include "../utils/is_square_u128.h"
#include "../utils/isqrt_seq.h"
#include "../utils/isqrt_u128.h"

#define A173017_DEF(NAME, SORT, T, ISSQ, ISQRT, GCD)                          \
static void SORT(T *x, size_t cnt)                                            \
{                                                                             \
    T *tmp = mem_new(T, cnt ? cnt : 1);                                       \
    T *src = x, *dst = tmp, *t;                                               \
    size_t w, i, lo, mid, hi, p, q, r;                                        \
    for (w = 1; w < cnt; w *= 2) {                                            \
        for (lo = 0; lo < cnt; lo += 2 * w) {                                 \
            mid = lo + w; if (mid > cnt) mid = cnt;                           \
            hi = lo + 2 * w; if (hi > cnt) hi = cnt;                          \
            p = lo; q = mid; r = lo;                                          \
            while (p < mid && q < hi) {                                       \
                if (src[q] < src[p]) dst[r++] = src[q++];                     \
                else dst[r++] = src[p++];                                     \
            }                                                                 \
            while (p < mid) dst[r++] = src[p++];                              \
            while (q < hi) dst[r++] = src[q++];                               \
        }                                                                     \
        t = src; src = dst; dst = t;                                          \
    }                                                                         \
    if (src != x) {                                                           \
        for (i = 0; i < cnt; i++) x[i] = src[i];                              \
    }                                                                         \
    mem_free(tmp);                                                            \
}                                                                             \
static T NAME(idx_t n)                                                        \
{                                                                             \
    idx_t M = (3 * n + 1) / 2 + 1;                                            \
    idx_t K = (n + 1) / 2 + 1;                                                \
    idx_t i2, k, m;                                                           \
    T V, s, result, c, d, g, last;                                            \
    size_t cap = 1024, cnt = 0, i;                                            \
    T *e;                                                                     \
    V = 1;                                                                    \
    for (i2 = 1; i2 <= K; i2++) {                                             \
        V = V * (T)(M - K + i2);                                              \
        V = V / (T)i2;                                                        \
    }                                                                         \
    s = ISQRT(V * 8 + 1);                                                     \
    result = (s + 1) / 2 - 3;                                                 \
    e = mem_new(T, cap);                                                      \
    for (k = 3;; k++) {                                                       \
        c = 1;                                                                \
        for (i2 = 1; i2 <= k; i2++) {                                         \
            c = c * (T)(k + i2);                                              \
            c = c / (T)i2;                                                    \
        }                                                                     \
        if (c > V) break;                                                     \
        m = 2 * k;                                                            \
        for (;;) {                                                            \
            if (!ISSQ(c * 8 + 1)) {                                           \
                if (cnt >= cap) {                                             \
                    cap *= 2;                                                 \
                    e = mem_resize(T, e, cap);                                \
                }                                                             \
                e[cnt++] = c;                                                 \
            }                                                                 \
            d = (T)(m + 1 - k);                                               \
            g = GCD(c, d);                                                    \
            c = (c / g) * ((T)(m + 1) / (d / g));                             \
            m++;                                                              \
            if (c > V) break;                                                 \
        }                                                                     \
    }                                                                         \
    SORT(e, cnt);                                                             \
    last = 0;                                                                 \
    for (i = 0; i < cnt; i++) {                                               \
        if (i == 0 || e[i] != last) {                                         \
            result = result + 1;                                              \
            last = e[i];                                                      \
        }                                                                     \
    }                                                                         \
    mem_free(e);                                                              \
    return result;                                                            \
}

typedef unsigned __int128 a173017_u128;

A173017_DEF(a173017_wide, a173017_sort_wide, a173017_u128,
            is_square_u128, isqrt_u128, gcd_u128)
A173017_DEF(a173017_seq, a173017_sort_seq, seq_t,
            is_square, isqrt_seq, gcd)

static seq_t a173017_u128_to_seq(a173017_u128 u)
{
    seq_t r = 0;
    int k;
    for (k = 3; k >= 0; k--) {
        r = r * 65536ULL;
        r = r * 65536ULL;
        r += (seq_t)(uint64_t)(uint32_t)(u >> (32 * k));
    }
    return r;
}

seq_t a(idx_t n) {
    if (n <= 80)
        return a173017_u128_to_seq(a173017_wide(n));
    return a173017_seq(n);
}
