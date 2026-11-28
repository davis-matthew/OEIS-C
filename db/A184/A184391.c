/*
 * A184391  a(n) = product of numbers from 1 to A007955(n).
 * https://oeis.org/A184391
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007955(n)! where A007955(n) = n^(tau(n)/2), tau = number
 *            of divisors
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 5, u64 n <= 5, u128 n <= 5,
 *            big any n
 * Validated: full, pass, 11 terms through n = 11 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A007955_mulchk(uint64_t *r, uint64_t x) {
    unsigned __int128 p = (unsigned __int128)(*r) * x;
    if (p >> 64) return 0;
    *r = (uint64_t)p;
    return 1;
}

/* returns 0 on overflow of uint64 */
static int A007955_val(idx_t n, uint64_t *out) {
    uint64_t count = 0;
    uint64_t root = 0;
    for (uint64_t i = 1; i <= n / i; i++) {
        if (n % i == 0) {
            count++;
            if (i == n / i) root = i; else count++;
        }
    }
    uint64_t base, e;
    if (count % 2 == 0) { base = (uint64_t)n; e = count / 2; }
    else { base = root; e = count; }
    uint64_t r = 1;
    for (uint64_t k = 0; k < e; k++) {
        if (!A007955_mulchk(&r, base)) return 0;
    }
    *out = r;
    return 1;
}

seq_t a(idx_t n) {
    uint64_t m;
    if (!A007955_val(n, &m)) return (seq_t)0;
    seq_t r = 1;
    for (uint64_t i = 2; i <= m; i++) {
        r *= (seq_t)i;
        if (r == 0) break; /* fixed-width overflow: stays 0 */
    }
    return r;
}
