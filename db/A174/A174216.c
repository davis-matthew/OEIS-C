/*
 * A174216  a(1)=15; for n>1, a(n) = the smallest number k >a(n-1) such that
 *          2*A174214(k)= 3*(k-1).
 * https://oeis.org/A174216
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   search. a(1) = 15; for n > 1, a(n) is the next k > a(n-1) with
 *            2*A174214(k) = 3*(k-1). A174214 starts at a(9) = 14. Its
 *            recurrence is a(j) = a(j-1)+1 if gcd(a(j-1), j-1-(-1)^j) = 1,
 *            else a(j) = 2*j-4. Inside a run that starts at index i0,
 *            A174214(j) = j + c with c = i0 - 4. So the gcd test become...
 * Range:     u8 n <= 4, u16 n <= 12, u32 n <= 22, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *A174216_terms = NULL;
static idx_t     A174216_cnt = 0;
static idx_t     A174216_cap = 0;
static uint64_t  A174216_j;    /* current index of A174214 */
static uint64_t  A174216_i0;   /* index where the current run started */
static uint64_t  A174216_c;    /* A174214(j) = j + c within the run */
static int       A174216_inited = 0;

static uint64_t A174216_gcd(uint64_t x, uint64_t y)
{
    while (y) { uint64_t r = x % y; x = y; y = r; }
    return x;
}

static void A174216_push(uint64_t x)
{
    if (A174216_cnt >= A174216_cap) {
        idx_t nc = A174216_cap ? A174216_cap * 2 : 64;
        uint64_t *p = (uint64_t *)realloc(A174216_terms, (size_t)nc * sizeof(uint64_t));
        if (!p) abort();
        A174216_terms = p;
        A174216_cap = nc;
    }
    A174216_terms[A174216_cnt++] = x;
}

/* advance A174214 from index j-1 to j */
static void A174216_step(void)
{
    uint64_t j = A174216_j + 1;
    uint64_t t = j - A174216_i0;
    uint64_t g;
    if (j & 1) g = A174216_gcd(A174216_c - 1, t + 5);
    else       g = A174216_gcd(A174216_c + 1, t + 1);
    if (g != 1) {
        A174216_i0 = j;
        A174216_c = j - 4;
    }
    A174216_j = j;
}

seq_t a(idx_t n)
{
    if (!A174216_inited) {
        A174216_j = 9;
        A174216_i0 = 9;
        A174216_c = 5;          /* A174214(9) = 14 = 9 + 5 */
        while (A174216_j < 15) A174216_step();
        A174216_push(15);
        A174216_inited = 1;
    }
    while (A174216_cnt < n) {
        for (;;) {
            A174216_step();
            /* 2*(j+c) == 3*(j-1)  <=>  j == 2c+3 */
            if (A174216_j == 2 * A174216_c + 3) {
                A174216_push(A174216_j);
                break;
            }
        }
    }
    return (seq_t)A174216_terms[n - 1];
}
