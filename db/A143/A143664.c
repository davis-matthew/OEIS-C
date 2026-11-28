/*
 * A143664  A141619 sorted and with duplicates removed.
 * https://oeis.org/A143664
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th smallest distinct value among A141619(1..69), the
 *            terms listed in the OEIS data of A141619 (3*(k+1)/2 for odd k <=
 *            69, i.e. 3..105, and prime(k/2) for even k <= 68, i.e. 2..139);
 *            computed by generating, sorting and deduplicating those 69
 *            values
 * Range:     u8 n <= 68, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define A143664_SRC_TERMS 69

static uint64_t A143664_vals[A143664_SRC_TERMS];
static int A143664_cnt = 0;
static bool A143664_ready = false;

static uint64_t A143664_nth_prime_small(int k)
{
    int found = 0;
    uint64_t c = 1;
    while (found < k) {
        c++;
        bool p = true;
        for (uint64_t d = 2; d * d <= c; d++)
            if (c % d == 0) { p = false; break; }
        if (p) found++;
    }
    return c;
}

static int A143664_cmp(const void *x, const void *y)
{
    uint64_t u = *(const uint64_t *)x, v = *(const uint64_t *)y;
    return (u > v) - (u < v);
}

static void A143664_init(void)
{
    uint64_t tmp[A143664_SRC_TERMS];
    for (int k = 1; k <= A143664_SRC_TERMS; k++) {
        if (k & 1) tmp[k - 1] = (uint64_t)(3 * (k + 1) / 2);
        else       tmp[k - 1] = A143664_nth_prime_small(k / 2);
    }
    qsort(tmp, A143664_SRC_TERMS, sizeof(uint64_t), A143664_cmp);
    A143664_cnt = 0;
    for (int i = 0; i < A143664_SRC_TERMS; i++)
        if (A143664_cnt == 0 || A143664_vals[A143664_cnt - 1] != tmp[i])
            A143664_vals[A143664_cnt++] = tmp[i];
    A143664_ready = true;
}

seq_t a(idx_t n)
{
    if (!A143664_ready) A143664_init();
    if (n < 1 || n > (idx_t)A143664_cnt) return (seq_t)0;
    return (seq_t)A143664_vals[n - 1];
}
