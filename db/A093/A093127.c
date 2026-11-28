/*
 * A093127  Triangle read by rows: differences of Narayana numbers.
 * https://oeis.org/A093127
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn, tabf
 * Formula:   T(n,k) = Narayana(n-k+2,k+1) - Narayana(n-k+1,k) * where
 *            Narayana(m,k) = binomial(m,k)*binomial(m,k-1)/m * a(n) is
 *            obtained by reading the triangle by rows
 * Range:     u8 n <= 26, u16 n <= 75, u32 n <= 216, u64 n <= 715,
 *            u128 n <= 2232, big any n
 * Validated: full, pass, 2601 terms through n = 2600 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* number of entries up to and including row r   */
static inline seq_t cum_inc(idx_t r)
{
    idx_t m;
    if ((r & 1) == 0) {                /* r = 2m  */
        m = r >> 1;
        return (seq_t)(m + 1) * (seq_t)(m + 1);   /* (m+1)²    */
    } else {                           /* r = 2m+1  */
        m = (r - 1) >> 1;
        return (seq_t)(m + 1) * (seq_t)(m + 2);   /* (m+1)(m+2) */
    }
}

/* compute Narayana(m,k) safely using recurrence.
 * N(m,1) = 1. For k >= 2:
 *   N(m,k) = N(m,k-1) * (m-k+2)*(m-k+1) / (k*(k-1))
 * All intermediate arithmetic is done in unsigned __int128 to
 * avoid overflow while the final result fits in seq_t. */
#ifdef __cplusplus
typedef seq_t W128;          /* big: exact */
#else
typedef unsigned __int128 W128;   /* fixed widths: headroom for the u64 build */
#endif
/* (under big the old unsigned __int128 intermediates cut values past 2^128) */
/* in W128: a difference that fits in 64 bits can come from Narayana numbers
   that do not (the u64 build was off by one from a(832)) */
static inline W128 narayana(idx_t m, idx_t k)
{
    if (k == 0 || k > m)
        return 0;
    W128 N = 1;
    for (idx_t i = 2; i <= k; ++i) {
        W128 num = (W128)N;
        num *= (W128)(m - i + 2);
        num *= (W128)(m - i + 1);
        W128 den = (W128)i * (W128)(i - 1);
        N = num / den;                    /* exact integer division */
    }
    return N;
}

/* Main sequence function */
seq_t a(idx_t n)
{
    /* locate the row r that contains index n */
    idx_t r = 0;
    while (cum_inc(r) <= (seq_t)n)
        ++r;

    /* start index of this row (cumulative up to previous row) */
    seq_t prev = (r == 0) ? 0 : cum_inc(r - 1);

    /* column index k within the row (0‑based) */
    seq_t k_seq = (seq_t)n - prev;
    idx_t k = (idx_t)k_seq;

    /* compute the triangle entry T(r,k) */
    W128 t1 = narayana(r - k + 2, k + 1);
    W128 t2 = narayana(r - k + 1, k);
    return (seq_t)(t1 - t2);
}
