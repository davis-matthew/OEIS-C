/*
 * A346592  Numbers k such that A006577(k^2) sets a new record.
 * https://oeis.org/A346592
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search over k >= 2: a(n) = n-th k at which A006577(k^2) is
 *            larger than A006577(j^2) for every 1 <= j < k. Collatz step
 *            counts are computed natively with a 16-step jump table and
 *            memoized for even k via A006577((2m)^2) = A006577(m^2) + 2
 * Range:     u8 n <= 14, u16 n <= 29, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 44 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define A346592_B 16
#define A346592_TS (1u << A346592_B)

static unsigned char A346592_c[A346592_TS];
static uint64_t A346592_d[A346592_TS];
static unsigned __int128 A346592_p3[A346592_B + 1];
static bool A346592_init = false;

static uint16_t *A346592_S = NULL;   /* S[k] = A006577(k^2) */
static size_t A346592_Scap = 0;
static idx_t A346592_done = 1;       /* S filled for 1..done */
static unsigned A346592_best = 0;

static idx_t *A346592_rec = NULL;
static size_t A346592_rcnt = 0, A346592_rcap = 0;

static void A346592_setup(void)
{
    unsigned l, j;
    A346592_p3[0] = 1;
    for (j = 1; j <= A346592_B; j++) A346592_p3[j] = A346592_p3[j - 1] * 3;
    for (l = 0; l < A346592_TS; l++) {
        uint64_t x = l;
        unsigned c = 0;
        for (j = 0; j < A346592_B; j++) {
            if (x & 1) { x = (3 * x + 1) / 2; c++; }
            else x >>= 1;
        }
        A346592_c[l] = (unsigned char)c;
        A346592_d[l] = x;
    }
    A346592_Scap = 1024;
    A346592_S = (uint16_t *)malloc(A346592_Scap * sizeof(uint16_t));
    A346592_S[0] = 0;
    A346592_S[1] = 0;
    A346592_init = true;
}

/* A006577(k^2) for odd k, natively in 128 bits */
static unsigned A346592_steps_sq(idx_t k)
{
    unsigned __int128 x = (unsigned __int128)k * k;
    unsigned s = 0;
    while (x > (unsigned __int128)A346592_TS) {
        unsigned l = (unsigned)(x & (A346592_TS - 1));
        unsigned c = A346592_c[l];
        x = A346592_p3[c] * (x >> A346592_B) + A346592_d[l];
        s += A346592_B + c;
    }
    while (x != 1) {
        if (x & 1) x = 3 * x + 1;
        else x >>= 1;
        s++;
    }
    return s;
}

seq_t a(idx_t n)
{
    if (!A346592_init) A346592_setup();
    while (A346592_rcnt < n) {
        idx_t k = A346592_done + 1;
        unsigned s;
        if ((size_t)k >= A346592_Scap) {
            A346592_Scap *= 2;
            A346592_S = (uint16_t *)realloc(A346592_S, A346592_Scap * sizeof(uint16_t));
        }
        if ((k & 1) == 0) s = (unsigned)A346592_S[k / 2] + 2;
        else s = A346592_steps_sq(k);
        A346592_S[k] = (uint16_t)s;
        A346592_done = k;
        if (s > A346592_best) {
            A346592_best = s;
            if (A346592_rcnt >= A346592_rcap) {
                A346592_rcap = A346592_rcap ? 2 * A346592_rcap : 64;
                A346592_rec = (idx_t *)realloc(A346592_rec, A346592_rcap * sizeof(idx_t));
            }
            A346592_rec[A346592_rcnt++] = k;
        }
    }
    return (seq_t)A346592_rec[n - 1];
}
