/*
 * A188974  Positions of 0 in A188973; complement of A188975.
 * https://oeis.org/A188974
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A188973, where A188973(1)=0,
 *            A188973(k^2)=A188973(k), and
 *            A188973(m)=1-A188973(m-floor(sqrt(m))) for non-squares m.
 *            Computed by sieving A188973 incrementally and recording the zero
 *            positions
 * Range:     u8 n <= 82, u16 n <= 82, u32 n <= 82, u64 n <= 82, u128 n <= 82,
 *            big any n
 * Validated: partial, pass, 82 terms through n = 82 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static unsigned char *A188974_v = 0;
static idx_t *A188974_z = 0;
static idx_t A188974_vcap = 0, A188974_zcap = 0;
static idx_t A188974_m = 0, A188974_s = 1, A188974_zc = 0;

seq_t a(idx_t n)
{
    while (A188974_zc < n) {
        idx_t m = A188974_m + 1;
        unsigned char val;
        if (m >= A188974_vcap) {
            idx_t nc = A188974_vcap ? A188974_vcap * 2 : 1024;
            A188974_v = (unsigned char *)realloc(A188974_v, (size_t)nc);
            A188974_vcap = nc;
        }
        while ((A188974_s + 1) * (A188974_s + 1) <= m) A188974_s++;
        if (m == 1) val = 0;
        else if (A188974_s * A188974_s == m) val = A188974_v[A188974_s];
        else val = (unsigned char)(1 - A188974_v[m - A188974_s]);
        A188974_v[m] = val;
        A188974_m = m;
        if (val == 0) {
            if (A188974_zc + 1 >= A188974_zcap) {
                idx_t nc = A188974_zcap ? A188974_zcap * 2 : 1024;
                A188974_z = (idx_t *)realloc(A188974_z, (size_t)nc * sizeof(idx_t));
                A188974_zcap = nc;
            }
            A188974_z[++A188974_zc] = m;
        }
    }
    return (seq_t)A188974_z[n];
}
