/*
 * A141604  Triangle, read by rows, T(n,k) =
 *          round(A006720(n)/(A006720(n-k)*A006720(k))).
 * https://oeis.org/A141604
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, less, tabl
 * Formula:   T(n,k) = round(A006720(n)/(A006720(n-k)*A006720(k))), with
 *            A006720 the Somos-4 sequence: s(m) = (s(m-1)*s(m-3) +
 *            s(m-2)^2)/s(m-4), s(0)=s(1)=s(2)=s(3)=1; round-half-up computed
 *            as floor((2*N + D)/(2*D)); intermediates in exact multiprecision
 * Range:     u8 n <= 70, u16 n <= 126, u32 n <= 240, u64 n <= 477,
 *            u128 n <= 921, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static int A141604_len(const uint32_t *x, int cap)
{
    int l = cap;
    while (l > 0 && x[l - 1] == 0) l--;
    return l;
}

/* r = x*y (r must not alias x or y) */
static void A141604_mul(uint32_t *r, const uint32_t *x, const uint32_t *y, int cap)
{
    int lx = A141604_len(x, cap), ly = A141604_len(y, cap);
    int i, j;
    for (i = 0; i < cap; i++) r[i] = 0;
    for (i = 0; i < lx; i++) {
        uint64_t carry = 0;
        for (j = 0; j < ly; j++) {
            uint64_t t = (uint64_t)x[i] * y[j] + r[i + j] + carry;
            r[i + j] = (uint32_t)t;
            carry = t >> 32;
        }
        if (i + ly < cap) r[i + ly] = (uint32_t)carry;
    }
}

/* r = x + y (r may alias) */
static void A141604_add(uint32_t *r, const uint32_t *x, const uint32_t *y, int cap)
{
    uint64_t carry = 0;
    int i;
    for (i = 0; i < cap; i++) {
        uint64_t t = (uint64_t)x[i] + y[i] + carry;
        r[i] = (uint32_t)t;
        carry = t >> 32;
    }
}

static int A141604_cmp(const uint32_t *x, const uint32_t *y, int lim)
{
    int i;
    for (i = lim - 1; i >= 0; i--) {
        if (x[i] != y[i]) return x[i] < y[i] ? -1 : 1;
    }
    return 0;
}

static void A141604_sub(uint32_t *x, const uint32_t *y, int lim)
{
    int64_t borrow = 0;
    int i;
    for (i = 0; i < lim; i++) {
        int64_t t = (int64_t)x[i] - (int64_t)y[i] - borrow;
        if (t < 0) { t += ((int64_t)1 << 32); borrow = 1; } else borrow = 0;
        x[i] = (uint32_t)t;
    }
}

/* q = floor(x / y), rem = x mod y; y != 0 */
static void A141604_divmod(uint32_t *q, uint32_t *rem, const uint32_t *x,
                           const uint32_t *y, int cap)
{
    int lx = A141604_len(x, cap), ly = A141604_len(y, cap);
    int lim = ly + 2;
    int i, b;
    if (lim > cap) lim = cap;
    for (i = 0; i < cap; i++) { q[i] = 0; rem[i] = 0; }
    for (b = lx * 32 - 1; b >= 0; b--) {
        uint32_t c = (x[b >> 5] >> (b & 31)) & 1u;
        for (i = lim - 1; i > 0; i--) rem[i] = (rem[i] << 1) | (rem[i - 1] >> 31);
        rem[0] = (rem[0] << 1) | c;
        if (A141604_cmp(rem, y, lim) >= 0) {
            A141604_sub(rem, y, lim);
            q[b >> 5] |= (uint32_t)1 << (b & 31);
        }
    }
}

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;

    int cap = (int)(r * r / 8 + 16);
    int rows = (int)r + 4;
    uint32_t *S = (uint32_t *)calloc((size_t)rows * (size_t)cap, sizeof(uint32_t));
    uint32_t *t1 = (uint32_t *)calloc((size_t)cap, sizeof(uint32_t));
    uint32_t *t2 = (uint32_t *)calloc((size_t)cap, sizeof(uint32_t));
    uint32_t *num = (uint32_t *)calloc((size_t)cap, sizeof(uint32_t));
    uint32_t *q = (uint32_t *)calloc((size_t)cap, sizeof(uint32_t));
    uint32_t *rem = (uint32_t *)calloc((size_t)cap, sizeof(uint32_t));
    int m, i;

    for (m = 0; m < 4; m++) S[(size_t)m * cap] = 1;
    for (m = 4; m <= (int)r; m++) {
        A141604_mul(t1, S + (size_t)(m - 1) * cap, S + (size_t)(m - 3) * cap, cap);
        A141604_mul(t2, S + (size_t)(m - 2) * cap, S + (size_t)(m - 2) * cap, cap);
        A141604_add(num, t1, t2, cap);
        A141604_divmod(S + (size_t)m * cap, rem, num, S + (size_t)(m - 4) * cap, cap);
    }

    /* den = s(r-k)*s(k); result = floor((2*s(r) + den) / (2*den)) */
    A141604_mul(t2, S + (size_t)(r - k) * cap, S + (size_t)k * cap, cap);
    A141604_add(t1, S + (size_t)r * cap, S + (size_t)r * cap, cap);
    A141604_add(num, t1, t2, cap);
    A141604_add(t2, t2, t2, cap);
    A141604_divmod(q, rem, num, t2, cap);

    seq_t res = 0;
    for (i = A141604_len(q, cap) - 1; i >= 0; i--) {
        res = res * 65536ULL;
        res = res * 65536ULL;
        res += (seq_t)(uint64_t)q[i];
    }

    free(S); free(t1); free(t2); free(num); free(q); free(rem);
    return res;
}
