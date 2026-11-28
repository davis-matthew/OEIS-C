/*
 * A278163  a(n) = the least k such that A131205(1+k) >= n; each n occurs
 *          A000123(n) times.
 * https://oeis.org/A278163
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that A131205(1+k) >= n, where A131205(1) = 1
 *            and A131205(m) = A131205(m-1) + A131205(floor(m/2)) +
 *            A131205(ceiling(m/2))
 * Range:     u8 n <= 255, u16 n <= 9669, u32 n <= 9669, u64 n <= 9669,
 *            u128 n <= 9669, big any n
 * Validated: full, pass, 9669 terms through n = 9669 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

#define A278163_CAP 512

static seq_t *A278163_tab = NULL;
static size_t A278163_len = 0;

static void A278163_extend(size_t m)
{
    if (A278163_tab == NULL) {
        A278163_tab = mem_new(seq_t, A278163_CAP);
        A278163_tab[1] = (seq_t)1;
        A278163_len = 1;
    }
    while (A278163_len < m && A278163_len + 1 < A278163_CAP) {
        size_t i = A278163_len + 1;
        A278163_tab[i] = A278163_tab[i - 1] + A278163_tab[i / 2] + A278163_tab[(i + 1) / 2];
        A278163_len = i;
    }
}

seq_t a(idx_t n)
{
    size_t m = 1;
    for (;;) {
        A278163_extend(m);
        if (A278163_tab[m] >= (seq_t)n) break;
        /* a wrap-around in a narrow seq_t means the true value exceeded n */
        if (m > 1 && A278163_tab[m] < A278163_tab[m - 1]) break;
        if (m + 1 >= A278163_CAP) break;
        m++;
    }
    return (seq_t)(m - 1);
}
