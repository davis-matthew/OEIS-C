/*
 * A178992  Ordered list in decimal notation of the subwords (with leading
 *          zeros omitted) appearing in the infinite Fibonacci word A005614
 *          (0->1 & 1->10).
 * https://oeis.org/A178992
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, nice, base
 * Formula:   a(1)=0; then the values with binary length L=1,2,3,... (1<=...)
 *            are the distinct length-L factors starting with 1 of the
 *            Fibonacci word A005614, listed in increasing order. This is
 *            computed via the Sturmian rotation coding by u=(sqrt(5)-1)/2,
 *            using exact Fibonacci-convergent integer arithmetic
 * Range:     u8 n <= 27, u16 n <= 93, u32 n <= 343, u64 n <= 1015,
 *            u128 n <= 1015, big any n
 * Validated: full, pass, 1015 terms through n = 1015 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

#define A178992_P 102334155ULL
#define A178992_Q 165580141ULL

/* A005614(d), d >= 0 */
static int A178992_fw(uint64_t d) {
    return (int)(((d + 2) * A178992_P) / A178992_Q - ((d + 1) * A178992_P) / A178992_Q);
}

/* bit i of the factor whose rotation-start is just above -k*u, with d = i-k */
static int A178992_bit(uint64_t i, uint64_t k) {
    if (i == k) return 0;
    if (i > k) return A178992_fw(i - k - 1);
    uint64_t e = k - i;
    if (e == 1) return 1;
    return A178992_fw(e - 2);
}

static uint64_t A178992_key(uint64_t k) {
    if (k == 0) return 0;
    return A178992_Q - (k * A178992_P) % A178992_Q;
}

seq_t a(idx_t n) {
    if (n <= 1) return (seq_t)0;
    uint64_t r = (uint64_t)n - 2;
    uint64_t L = 1;
    uint64_t zc = 1; /* number of factors of length L starting with 0 */
    for (;; L++) {
        if (L >= 2 && A178992_fw(L - 2) == 0) zc++;
        uint64_t c = L + 1 - zc;
        if (r < c) break;
        r -= c;
    }
    uint64_t j = zc + r; /* index among sorted points */
    uint64_t sel = 0;
    for (uint64_t k = 0; k <= L; k++) {
        uint64_t kk = A178992_key(k);
        uint64_t less = 0;
        for (uint64_t t = 0; t <= L; t++) {
            if (A178992_key(t) < kk) less++;
        }
        if (less == j) { sel = k; break; }
    }
    seq_t v = 0;
    for (uint64_t i = 0; i < L; i++) {
        v = v * 2 + (seq_t)A178992_bit(i, sel);
    }
    return v;
}
