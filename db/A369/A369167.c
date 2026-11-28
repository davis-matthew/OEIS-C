/*
 * A369167  a(n) = A000688(n + A000688(n)).
 * https://oeis.org/A369167
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A000688(n + A000688(n)), where A000688(m) = Product_{p^e
 *            || m} partitions(e)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A369167_part[64];
static int A369167_init = 0;

static void A369167_init_cache(void) {
    if (A369167_init) return;
    for (int i = 0; i < 64; i++) A369167_part[i] = 0;
    A369167_part[0] = 1;
    for (int part = 1; part < 64; part++)
        for (int i = part; i < 64; i++)
            A369167_part[i] += A369167_part[i - part];
    A369167_init = 1;
}

static seq_t A000688_a(idx_t n) {
    A369167_init_cache();
    seq_t result = 1;
    idx_t temp = n;
    for (idx_t p = 2; p * p <= temp; p++) {
        int e = 0;
        while (temp % p == 0) {
            e++;
            temp /= p;
        }
        if (e > 0 && e < 64) result *= A369167_part[e];
    }
    return result;
}

seq_t a(idx_t n) {
    idx_t v = (idx_t)A000688_a(n);
    return A000688_a(n + v);
}
