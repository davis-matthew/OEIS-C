/*
 * A306978  Numbers with record number of iterations of x -> A306938(x)
 *          required to reach 1 (A306944).
 * https://oeis.org/A306978
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   search, not a closed form. Walk the tree of preimages of x ->
 *            A306938(x) backwards from 1 (y has preimage 3y, and, when 3 | y,
 *            also the x with floor(x*sqrt(3)) = y if 3 does not divide x).
 *            Find every number <= X that reaches 1, keep the smallest number
 *            at each depth (= A306944 value), and take a(...
 * Range:     u8 n <= 8, u16 n <= 17, u32 n <= 32, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 32 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A306978_MAXD 4096
#define A306978_STK 65536

static uint64_t A306978_mins[A306978_MAXD];
static bool A306978_has[A306978_MAXD];
static uint64_t A306978_recs[A306978_MAXD];
static int A306978_nrec = 0;
static uint64_t A306978_X = 0;

static uint64_t A306978_sv[A306978_STK];
static int A306978_sd[A306978_STK];

static uint64_t A306978_isqrt128(unsigned __int128 v)
{
    if (v < 2) return (uint64_t)v;
    unsigned __int128 r = v;
    unsigned __int128 y = (r + v / r) / 2;
    while (y < r) {
        r = y;
        y = (r + v / r) / 2;
    }
    return (uint64_t)r;
}

static void A306978_build(uint64_t X)
{
    int d, sp = 0, maxd = -1;
    unsigned __int128 lim = (unsigned __int128)3 * X * X;
    for (d = 0; d < A306978_MAXD; d++) A306978_has[d] = false;

    A306978_sv[sp] = 1; A306978_sd[sp] = 0; sp++;
    while (sp > 0) {
        sp--;
        uint64_t v = A306978_sv[sp];
        int dv = A306978_sd[sp];
        if (dv >= A306978_MAXD - 1) continue;
        if (v <= X) {
            if (!A306978_has[dv] || v < A306978_mins[dv]) {
                A306978_mins[dv] = v;
                A306978_has[dv] = true;
            }
            if (dv > maxd) maxd = dv;
        }
        /* preimage 3v */
        {
            uint64_t c = v * 3;
            if ((unsigned __int128)c * c <= lim && sp < A306978_STK) {
                A306978_sv[sp] = c; A306978_sd[sp] = dv + 1; sp++;
            }
        }
        /* preimage x with floor(x*sqrt3) = v, x not divisible by 3 */
        if (v % 3 == 0) {
            unsigned __int128 yy = (unsigned __int128)v * v;
            uint64_t x = A306978_isqrt128(yy / 3);
            while ((unsigned __int128)3 * x * x < yy) x++;
            unsigned __int128 t = (unsigned __int128)3 * x * x;
            unsigned __int128 y1 = (unsigned __int128)(v + 1) * (v + 1);
            if (t < y1 && x % 3 != 0 && x > 1 &&
                (unsigned __int128)x * x <= lim && sp < A306978_STK) {
                A306978_sv[sp] = x; A306978_sd[sp] = dv + 1; sp++;
            }
        }
    }

    /* records: mins[d] smaller than all mins at greater depths */
    A306978_nrec = 0;
    {
        static uint64_t suf[A306978_MAXD + 1];
        bool sufhas = false;
        uint64_t cur = 0;
        for (d = maxd; d >= 0; d--) {
            suf[d + 1] = cur;
            if (A306978_has[d] && (!sufhas || A306978_mins[d] < cur)) {
                cur = A306978_mins[d];
                sufhas = true;
            }
        }
        sufhas = false;
        /* recompute ascending using a flag of whether suffix has any element */
        {
            static bool sh[A306978_MAXD + 1];
            bool any = false;
            for (d = maxd; d >= 0; d--) {
                sh[d + 1] = any;
                if (A306978_has[d]) any = true;
            }
            for (d = 0; d <= maxd; d++) {
                if (!A306978_has[d]) continue;
                if (!sh[d + 1] || A306978_mins[d] < suf[d + 1])
                    A306978_recs[A306978_nrec++] = A306978_mins[d];
            }
        }
    }
}

seq_t a(idx_t n)
{
    if (A306978_X == 0) {
        A306978_X = 64;
        A306978_build(A306978_X);
    }
    while ((idx_t)A306978_nrec < n) {
        if (A306978_X > ((uint64_t)1 << 58)) return (seq_t)0;
        A306978_X *= 4;
        A306978_build(A306978_X);
    }
    return (seq_t)A306978_recs[n - 1];
}
