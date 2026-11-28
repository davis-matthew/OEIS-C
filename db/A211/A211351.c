/*
 * A211351  Refined triangle A091867: T(n,k) is the number of noncrossing
 *          partitions of an n-set that are of type k (k-th integer partition,
 *          defined by A194602).
 * https://oeis.org/A211351
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabf, nonn
 * Formula:   row r lists the partitions of r in A194602 order, which is
 *            lexicographic order on the parts written in nondecreasing order.
 *            For a partition with k parts and multiplicities m_i, Kreweras'
 *            formula gives T(r,lambda) = r! / ((r-k+1)! * Prod_i m_i!) =
 *            C(r,k-1) * ((k-1)!/Prod_{i!=j} m_i! / (m_j-1)!) / m_j
 * Range:     u8 n <= 49, u16 n <= 271, u32 n <= 271, u64 n <= 271,
 *            u128 n <= 271, big any n
 * Validated: full, pass, 271 terms through n = 271 (2026-11-26)
 * Helpers:   binomial, gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/binomial.h"
#include "../utils/gcd.h"

#define NC_MAXR 120
/* nc_q[m][p] = number of partitions of m with all parts >= p */
static long long nc_q[NC_MAXR + 1][NC_MAXR + 2];
static bool nc_init = false;

static void nc_build(void)
{
    for (int p = 0; p <= NC_MAXR + 1; p++) nc_q[0][p] = 1;
    for (int m = 1; m <= NC_MAXR; m++) {
        for (int p = 1; p <= NC_MAXR + 1; p++) {
            long long s = 0;
            for (int f = p; f <= m; f++) s += nc_q[m - f][f];
            nc_q[m][p] = s;
        }
        nc_q[m][0] = nc_q[m][1];
    }
    nc_init = true;
}

seq_t a(idx_t n)
{
    if (!nc_init) nc_build();
    long long i = (long long)(n - 1);
    int r = 1;
    while (r < NC_MAXR && i >= nc_q[r][1]) {
        i -= nc_q[r][1];
        r++;
    }
    int mult[NC_MAXR + 1];
    for (int j = 0; j <= NC_MAXR; j++) mult[j] = 0;
    int rem = r, minp = 1, k = 0;
    while (rem > 0) {
        for (int f = minp; f <= rem; f++) {
            long long c = nc_q[rem - f][f];
            if (i < c) {
                mult[f]++;
                k++;
                rem -= f;
                minp = f;
                break;
            }
            i -= c;
        }
    }
    int j0 = 0;
    for (int f = 1; f <= r; f++)
        if (mult[f] > 0) { j0 = f; break; }
    int mm = mult[j0];
    mult[j0]--;
    /* multinomial (k-1)! / prod of adjusted multiplicities */
    seq_t M = 1;
    idx_t total = (idx_t)(k - 1);
    for (int f = 1; f <= r; f++) {
        if (mult[f] > 0) {
            M *= binomial(total, (idx_t)mult[f]);
            total -= (idx_t)mult[f];
        }
    }
    seq_t C = binomial((idx_t)r, (idx_t)(k - 1));
    seq_t d = (seq_t)mm;
    while (d > 1) {
        seq_t g = gcd(M, d);
        if (g > 1) { M /= g; d /= g; continue; }
        g = gcd(C, d);
        if (g > 1) { C /= g; d /= g; continue; }
        break; /* unreachable: d divides M*C */
    }
    return M * C;
}
