/*
 * A274300  Arises in study of A000587.
 * https://oeis.org/A274300
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(0) = 1; a(n) = a(n-1) if A007814(A000587(24*a(n-1)+14)) > n+4,
 *            else a(n-1) + 2^(n-1). A000587(m) mod 2^(n+5) comes from a(m+2)
 *            = a(m+1) + Sum_{j>=0} C(m,j)*2^j*a(m-j), a(0) = 1, a(1) = -1,
 *            truncated to j < n+5 and run in uint64 arithmetic
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 18, u64 n <= 18, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 18 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A274300_comp_bell_mod(uint64_t M, unsigned K) {
    /* A000587(M) mod 2^K (K <= 64), returned as a uint64_t */
    uint64_t ring[64];
    uint64_t c[64];
    unsigned j;
    uint64_t m;
    for (j = 0; j < 64; j++) { ring[j] = 0; c[j] = 0; }
    ring[0] = 1;                 /* a(0) = 1 */
    ring[1] = (uint64_t)0 - 1;   /* a(1) = -1 */
    if (M == 0) return ring[0];
    if (M == 1) return ring[1];
    c[0] = 1;                    /* C(0,j) */
    for (m = 0; m + 2 <= M; m++) {
        uint64_t s = ring[(m + 1) & 63];
        uint64_t nv;
        for (j = 0; j < K; j++) {
            s += (c[j] << j) * ring[(m - j) & 63];
        }
        nv = s;
        ring[(m + 2) & 63] = nv;
        /* advance binomials C(m,j) -> C(m+1,j) */
        for (j = K - 1; j >= 1; j--) c[j] += c[j - 1];
    }
    return ring[M & 63];
}

static uint64_t A274300_vals[70];
static int A274300_have = 0;

seq_t a(idx_t n) {
    if (A274300_have == 0) {
        A274300_vals[0] = 1;
        A274300_have = 1;
    }
    while ((idx_t)A274300_have <= n) {
        unsigned i = (unsigned)A274300_have;
        uint64_t prev = A274300_vals[i - 1];
        unsigned K = i + 5;
        uint64_t v = A274300_comp_bell_mod(24 * prev + 14, K);
        uint64_t mask = (K >= 64) ? ~(uint64_t)0 : (((uint64_t)1 << K) - 1);
        if ((v & mask) == 0) A274300_vals[i] = prev;
        else A274300_vals[i] = prev + ((uint64_t)1 << (i - 1));
        A274300_have++;
    }
    return (seq_t)A274300_vals[n];
}
