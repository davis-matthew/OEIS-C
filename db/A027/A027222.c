/*
 * A027222  a(n) = greatest number in row n of array T given by A026747.
 * https://oeis.org/A027222
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = max_{0<=k<=n} T(n,k), T = A026747: T(n,0)=T(n,n)=1; for
 *            n>=2, 1<=k<=n-1: T(n,k)=T(n-1,k-1)+T(n-2,k-1)+T(n-1,k) if n even
 *            and k<=n/2, else T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 8, u16 n <= 15, u32 n <= 30, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 30 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A027222_P1 = NULL;   /* row R   */
static seq_t *A027222_P2 = NULL;   /* row R-1 */
static idx_t A027222_R = 0;
static bool A027222_init = false;
static seq_t A027222_last = 1;     /* max of row R */

static void A027222_reset(void)
{
    if (A027222_init) {
        mem_free(A027222_P1);
        mem_free(A027222_P2);
    }
    A027222_P1 = mem_new(seq_t, 2);
    A027222_P2 = mem_new(seq_t, 1);
    A027222_P1[0] = 1;
    A027222_P1[1] = 1;
    A027222_P2[0] = 1;
    A027222_R = 1;
    A027222_last = 1;
    A027222_init = true;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    if (!A027222_init || n < A027222_R) A027222_reset();
    while (A027222_R < n) {
        idx_t m = A027222_R + 1;
        seq_t *cur = mem_new(seq_t, (size_t)(m + 1));
        cur[0] = 1;
        cur[m] = 1;
        seq_t mx = 1;
        for (idx_t k = 1; k + 1 <= m; ++k) {
            seq_t v;
            if ((m & 1) == 0 && k <= m / 2)
                v = A027222_P1[k - 1] + A027222_P2[k - 1] + A027222_P1[k];
            else
                v = A027222_P1[k - 1] + A027222_P1[k];
            cur[k] = v;
            if (v > mx) mx = v;
        }
        mem_free(A027222_P2);
        A027222_P2 = A027222_P1;
        A027222_P1 = cur;
        A027222_R = m;
        A027222_last = mx;
    }
    return A027222_last;
}
