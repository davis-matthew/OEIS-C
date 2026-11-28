/*
 * A348366  a(n) = 2*a(n - A130312(n)) + (A072649(n) - A072649(n -
 *          A130312(n))) mod 2 for n > 1 with a(0) = 0, a(1) = 1.
 * https://oeis.org/A348366
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*a(n - A130312(n)) + (A072649(n) - A072649(n -
 *            A130312(n))) mod 2 for n > 1, a(0) = 0, a(1) = 1
 * Range:     u8 n <= 64, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 64 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A348366_F[94];
static int A348366_init = 0;

static void A348366_setup(void) {
    if (A348366_init) return;
    A348366_F[0] = 0;
    A348366_F[1] = 1;
    for (int i = 2; i < 94; i++) A348366_F[i] = A348366_F[i - 1] + A348366_F[i - 2];
    A348366_init = 1;
}

/* A072649: number of distinct Fibonacci numbers <= n */
static int A348366_k(uint64_t n) {
    int k = 0;
    for (int j = 2; j < 94 && A348366_F[j] <= n; j++) k++;
    return k;
}

static seq_t A348366_rec(uint64_t n) {
    if (n == 0) return (seq_t)0;
    if (n == 1) return (seq_t)1;
    int k = A348366_k(n);
    uint64_t d = A348366_F[k];
    uint64_t m = n - d;
    int km = A348366_k(m);
    seq_t r = A348366_rec(m);
    return (seq_t)2 * r + (seq_t)((k - km) & 1);
}

seq_t a(idx_t n) {
    A348366_setup();
    return A348366_rec((uint64_t)n);
}
