/*
 * A160553  Numbers n not of the form 7k+4 such that A000041(49n+47) == 0 (mod
 *          343).
 * https://oeis.org/A160553
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th number m (m >= 0 not of the form 7k+4) with
 *            A000041(49m+47) == 0 (mod 343); found by a sieve using Euler's
 *            pentagonal recurrence mod 343
 * Range:     u8 n <= 31, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static int32_t *A160553_p = NULL;
static size_t A160553_cap = 0, A160553_len = 0;
static uint64_t *A160553_t = NULL;
static size_t A160553_tcap = 0, A160553_tcnt = 0;
static uint64_t A160553_m = 0;

static void A160553_ensure(size_t need)
{
    size_t m;
    if (need > A160553_cap) {
        size_t cap = A160553_cap ? A160553_cap : 1024;
        while (cap < need) cap *= 2;
        A160553_p = (int32_t *)realloc(A160553_p, cap * sizeof(int32_t));
        A160553_cap = cap;
    }
    while (A160553_len < need) {
        long long s = 0;
        m = A160553_len;
        if (m == 0) {
            s = 1;
        } else {
            size_t k;
            for (k = 1;; k++) {
                size_t g1 = k * (3 * k - 1) / 2;
                size_t g2 = g1 + k;
                if (g1 > m) break;
                if (k & 1) {
                    s += A160553_p[m - g1];
                    if (g2 <= m) s += A160553_p[m - g2];
                } else {
                    s -= A160553_p[m - g1];
                    if (g2 <= m) s -= A160553_p[m - g2];
                }
            }
        }
        s %= 343;
        if (s < 0) s += 343;
        A160553_p[m] = (int32_t)s;
        A160553_len++;
    }
}

seq_t a(idx_t n)
{
    size_t want = (size_t)n;
    while (A160553_tcnt < want) {
        uint64_t m = A160553_m++;
        if (m % 7 == 4) continue;
        A160553_ensure((size_t)(49 * m + 48));
        if (A160553_p[49 * m + 47] == 0) {
            if (A160553_tcnt == A160553_tcap) {
                A160553_tcap = A160553_tcap ? A160553_tcap * 2 : 64;
                A160553_t = (uint64_t *)realloc(A160553_t, A160553_tcap * sizeof(uint64_t));
            }
            A160553_t[A160553_tcnt++] = m;
        }
    }
    return (seq_t)A160553_t[want - 1];
}
