/*
 * A259878  Gobel's sequence A003504 read mod 43.
 * https://oeis.org/A259878
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, fini, full
 * Formula:   a(n) = A003504(n+1) mod 43, where A003504: b(0)=b(1)=1, b(2)=2,
 *            b(k+1) = b(k)*(b(k)+k-1)/k for k >= 2 (computed mod 43 with
 *            modular inverses of k)
 * Range:     u8 n <= 42, u16 n <= 42, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 42 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A259878_inv43(uint64_t k) {
    uint64_t r = 1, b = k % 43, e = 41;
    while (e) {
        if (e & 1) r = r * b % 43;
        b = b * b % 43;
        e >>= 1;
    }
    return r;
}

seq_t a(idx_t n) {
    idx_t m = n + 1;
    if (m <= 1) return (seq_t)1;
    uint64_t v = 2;
    for (idx_t k = 2; k < m; k++) {
        if (k % 43 == 0) return (seq_t)0; /* undefined beyond here (sequence is finite) */
        uint64_t kk = (uint64_t)(k % 43);
        v = v * ((v + kk + 42) % 43) % 43 * A259878_inv43(kk) % 43;
    }
    return (seq_t)v;
}
