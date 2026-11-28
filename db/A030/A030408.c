/*
 * A030408  Length of n-th run of digit 1 in A030401.
 * https://oeis.org/A030408
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = length of the n-th maximal run of digit 1 in the base-4
 *            digits of 1,3,5,7,... concatenated (A030401); computed by
 *            scanning the digit stream
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint32_t *A030408_runs = 0;
static uint64_t A030408_cnt = 0, A030408_cap = 0;
static uint64_t A030408_cur = 0;      /* current open run length */
static uint64_t A030408_next = 1;     /* next odd number to expand */

static void A030408_push(uint32_t v)
{
    if (A030408_cnt == A030408_cap) {
        uint64_t nc = A030408_cap ? A030408_cap * 2 : 1024;
        uint32_t *p = (uint32_t *)realloc(A030408_runs, nc * sizeof(uint32_t));
        if (!p) abort();
        A030408_runs = p;
        A030408_cap = nc;
    }
    A030408_runs[A030408_cnt++] = v;
}

seq_t a(idx_t n)
{
    while (A030408_cnt < (uint64_t)n) {
        uint64_t m = A030408_next;
        A030408_next += 2;
        int sh = 0;
        while (sh < 62 && (m >> (sh + 2)) != 0) sh += 2;
        for (; sh >= 0; sh -= 2) {
            unsigned d = (unsigned)((m >> sh) & 3);
            if (d == 1) {
                A030408_cur++;
            } else if (A030408_cur) {
                A030408_push((uint32_t)A030408_cur);
                A030408_cur = 0;
            }
        }
    }
    return (seq_t)A030408_runs[n - 1];
}
