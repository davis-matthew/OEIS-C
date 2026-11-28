/*
 * A165196  Partial sums of A165195.
 * https://oeis.org/A165196
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-1} Bell(popcount(k XOR (k>>1))), i.e. partial
 *            sums of A165195 with A165195(k+1) = A000110(A005811(k))
 * Range:     u8 n <= 37, u16 n <= 341, u32 n <= 4096, u64 n <= 4096,
 *            u128 n <= 4096, big any n
 * Validated: full, pass, 4096 terms through n = 4096 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A165196_bell = 0;

static void A165196_init(void)
{
    seq_t *r, *nr;
    int i, j;
    if (A165196_bell) return;
    A165196_bell = mem_new(seq_t, 70);
    r = mem_new(seq_t, 70);
    nr = mem_new(seq_t, 70);
    A165196_bell[0] = 1;
    r[0] = 1;
    for (i = 1; i <= 65; i++) {
        nr[0] = r[i - 1];
        for (j = 1; j <= i; j++) nr[j] = nr[j - 1] + r[j - 1];
        for (j = 0; j <= i; j++) r[j] = nr[j];
        A165196_bell[i] = nr[0];
    }
    mem_free(r);
    mem_free(nr);
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    uint64_t k, cnt;
    if (n == 0) return 0;
    A165196_init();
    cnt = (uint64_t)n;
    for (k = 0; k < cnt; k++) {
        uint64_t g = k ^ (k >> 1);
        int p = 0;
        while (g) { g &= g - 1; p++; }
        s += A165196_bell[p];
    }
    return s;
}
