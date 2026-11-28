/*
 * A189287  Positions of 0 in A189215; complement of A189288.
 * https://oeis.org/A189287
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A189215, where A189215(1)=1,
 *            A189215(2)=0, A189215(n) = A189215(n/3) if 3|n, else 1 -
 *            A189215(n - floor(n/3)); computed by incremental scan
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static unsigned char *A189287_v = 0;
static idx_t *A189287_z = 0;
static idx_t A189287_vcap = 0, A189287_zcap = 0, A189287_cnt = 0, A189287_m = 0;

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (A189287_cnt < n) {
        idx_t m = A189287_m + 1;
        if (m >= A189287_vcap) {
            idx_t nc = A189287_vcap ? A189287_vcap * 2 : 1024;
            A189287_v = (unsigned char *)realloc(A189287_v, (size_t)nc);
            A189287_vcap = nc;
        }
        unsigned char val;
        if (m == 1) val = 1;
        else if (m == 2) val = 0;
        else if (m % 3 == 0) val = A189287_v[m / 3];
        else val = (unsigned char)(1 - A189287_v[m - m / 3]);
        A189287_v[m] = val;
        A189287_m = m;
        if (val == 0) {
            if (A189287_cnt >= A189287_zcap) {
                idx_t nc = A189287_zcap ? A189287_zcap * 2 : 512;
                A189287_z = (idx_t *)realloc(A189287_z, (size_t)nc * sizeof(idx_t));
                A189287_zcap = nc;
            }
            A189287_z[A189287_cnt++] = m;
        }
    }
    return (seq_t)A189287_z[n - 1];
}
