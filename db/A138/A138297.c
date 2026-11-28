/*
 * A138297  Rows of triangle A138060 converge to this sequence.
 * https://oeis.org/A138297
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th term of the fixed point of the morphism 1->1,2;
 *            2->3; 3->4; 4->1 (limit of rows of A138060), starting from 1
 * Range:     u8 n <= 106, u16 n <= 106, u32 n <= 106, u64 n <= 106,
 *            u128 n <= 106, big any n
 * Validated: partial, pass, 106 terms through n = 106 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *fp_arr = NULL;
static uint64_t fp_len = 0, fp_cap = 0, fp_rd = 0;

static void fp_push(unsigned char v)
{
    if (fp_len >= fp_cap) {
        uint64_t nc = fp_cap ? fp_cap * 2 : 64;
        fp_arr = (unsigned char *)realloc(fp_arr, (size_t)nc);
        fp_cap = nc;
    }
    fp_arr[fp_len++] = v;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    if (fp_arr == NULL) {
        fp_push(1);
        fp_push(2);
        fp_rd = 1;
    }
    while (fp_len < (uint64_t)n) {
        unsigned char v = fp_arr[fp_rd++];
        if (v == 1) {
            fp_push(1);
            fp_push(2);
        } else if (v == 2) {
            fp_push(3);
        } else if (v == 3) {
            fp_push(4);
        } else {
            fp_push(1);
        }
    }
    return (seq_t)fp_arr[n - 1];
}
