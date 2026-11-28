/*
 * A039974  An example of a d-perfect sequence.
 * https://oeis.org/A039974
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = ((-1)^(n+1)*A006318(n-1)) mod 3, with A006318 computed
 *            mod 3 by S(0) = 1, S(m) = S(m-1) + Sum_{k=0..m-1} S(k)*S(m-1-k)
 *            (all taken mod 3)
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A039974_tab = NULL;
static idx_t A039974_cnt = 0;   /* number of valid entries */
static idx_t A039974_cap = 0;

seq_t a(idx_t n) {
    idx_t m = n - 1;
    if (m >= A039974_cap) {
        idx_t nc = (m + 1) * 2 + 16;
        unsigned char *p = (unsigned char *)malloc((size_t)nc);
        for (idx_t i = 0; i < A039974_cnt; i++) p[i] = A039974_tab[i];
        free(A039974_tab);
        A039974_tab = p;
        A039974_cap = nc;
    }
    if (A039974_cnt == 0) {
        A039974_tab[0] = 1;
        A039974_cnt = 1;
    }
    for (idx_t j = A039974_cnt; j <= m; j++) {
        uint64_t s = A039974_tab[j - 1];
        for (idx_t k = 0; k < j; k++)
            s += (uint64_t)A039974_tab[k] * A039974_tab[j - 1 - k];
        A039974_tab[j] = (unsigned char)(s % 3);
    }
    if (m + 1 > A039974_cnt) A039974_cnt = m + 1;
    unsigned v = A039974_tab[m];
    if ((n & 1) == 0) v = (3 - v) % 3;
    return (seq_t)v;
}
