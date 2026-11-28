/*
 * A276797  Partial sums of A276794.
 * https://oeis.org/A276797
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{k=0..n} A276794(k); A276794(0) = 0, A276794(k+1) =
 *            t(k)*(2 - t(k)), t = tribonacci word 0,1,0,2,
 * Range:     u8 n <= 864, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *A276797_lens = NULL;
static size_t A276797_cnt = 0, A276797_cap = 0;

static void A276797_ensure(uint64_t target)
{
    while (A276797_cnt == 0 || A276797_lens[A276797_cnt - 1] <= target) {
        if (A276797_cnt == A276797_cap) {
            size_t nc = A276797_cap ? A276797_cap << 1 : 8;
            uint64_t *tmp = (uint64_t *)realloc(A276797_lens, nc * sizeof(uint64_t));
            if (!tmp) exit(1);
            A276797_lens = tmp;
            A276797_cap = nc;
        }
        if (A276797_cnt == 0) A276797_lens[A276797_cnt++] = 1;
        else if (A276797_cnt == 1) A276797_lens[A276797_cnt++] = 2;
        else if (A276797_cnt == 2) A276797_lens[A276797_cnt++] = 4;
        else {
            A276797_lens[A276797_cnt] = A276797_lens[A276797_cnt - 1]
                                      + A276797_lens[A276797_cnt - 2]
                                      + A276797_lens[A276797_cnt - 3];
            A276797_cnt++;
        }
    }
}

static int A276797_t(uint64_t pos)
{
    A276797_ensure(pos);
    size_t k = A276797_cnt - 1;
    while (k > 2) {
        uint64_t l1 = A276797_lens[k - 1];
        uint64_t l2 = A276797_lens[k - 2];
        if (pos < l1) {
            k -= 1;
        } else if (pos < l1 + l2) {
            pos -= l1;
            k -= 2;
        } else {
            pos -= l1 + l2;
            k -= 3;
        }
    }
    if (k == 0) return 0;
    if (k == 1) return pos == 0 ? 0 : 1;
    if (pos == 0) return 0;
    if (pos == 1) return 1;
    if (pos == 2) return 0;
    return 2;
}

seq_t a(idx_t n)
{
    uint64_t sum = 0;
    /* A276794(0)=0; for k>=1, A276794(k) = t(k-1)*(2-t(k-1)) */
    for (uint64_t k = 1; k <= (uint64_t)n; k++) {
        int t = A276797_t(k - 1);
        sum += (uint64_t)(t * (2 - t));
    }
    return (seq_t)sum;
}
