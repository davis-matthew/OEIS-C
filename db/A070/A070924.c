/*
 * A070924  Where A070871 sets a new record.
 * https://oeis.org/A070924
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position k of the n-th strict record of A070871(k) =
 *            A002487(k)*A002487(k+1); found by a scan using the Calkin-Wilf
 *            recurrence s(k+2) = s(k+1)*(2*floor(s(k)/s(k+1))+1) - s(k), with
 *            s(1) = s(2) = 1
 * Range:     u8 n <= 17, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

#define A070924_MAX 512

static idx_t A070924_rec[A070924_MAX];
static idx_t A070924_cnt = 0;
static idx_t A070924_pos = 1;
static seq_t A070924_s0 = 1, A070924_s1 = 1; /* s(pos), s(pos+1) */
static seq_t A070924_best = 0;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (n > A070924_MAX) n = A070924_MAX;
    while (A070924_cnt < n)
    {
        seq_t p = A070924_s0 * A070924_s1;
        if (p > A070924_best)
        {
            A070924_best = p;
            A070924_rec[A070924_cnt++] = A070924_pos;
        }
        seq_t nxt = A070924_s1 * (2 * (A070924_s0 / A070924_s1) + 1) - A070924_s0;
        A070924_s0 = A070924_s1;
        A070924_s1 = nxt;
        A070924_pos++;
    }
    return (seq_t)A070924_rec[n - 1];
}
