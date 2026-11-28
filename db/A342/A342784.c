/*
 * A342784  Positions of words in A342753 having 1st digit 1 and last digit 0.
 * https://oeis.org/A342784
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k with 3 | k (word k starts with 1) whose chain k ->
 *            child(k) ends at word 1 (last digit 0); computed by a linear
 *            scan with memoized chain endings
 * Range:     u8 n <= 56, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A342784_end3 = NULL;
static idx_t *A342784_res = NULL;
static size_t A342784_cnt = 0, A342784_rescap = 0, A342784_cap = 0;
static idx_t A342784_last = 0;

static idx_t A342784_child(idx_t m)
{
    idx_t a = m - 1;
    idx_t t = a / 3;
    return (m % 3 == 0) ? t : a - t;
}

seq_t a(idx_t n)
{
    while (A342784_cnt < (size_t)n) {
        idx_t m = A342784_last + 1;
        if ((size_t)m >= A342784_cap) {
            size_t nc = A342784_cap ? A342784_cap * 2 : 1024;
            unsigned char *tmp = (unsigned char *)realloc(A342784_end3, nc);
            if (!tmp) exit(EXIT_FAILURE);
            A342784_end3 = tmp;
            A342784_cap = nc;
        }
        if (m == 1) A342784_end3[m] = 0;
        else if (m == 3) A342784_end3[m] = 1;
        else A342784_end3[m] = A342784_end3[A342784_child(m)];
        A342784_last = m;
        if (m % 3 == 0 && !A342784_end3[m]) {
            if (A342784_cnt >= A342784_rescap) {
                size_t nr = A342784_rescap ? A342784_rescap * 2 : 256;
                idx_t *t2 = (idx_t *)realloc(A342784_res, nr * sizeof(idx_t));
                if (!t2) exit(EXIT_FAILURE);
                A342784_res = t2;
                A342784_rescap = nr;
            }
            A342784_res[A342784_cnt++] = m;
        }
    }
    return (seq_t)A342784_res[n - 1];
}
