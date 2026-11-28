/*
 * A185641  Least k such that A098591(k) = n or 0 if no such k exists.
 * https://oeis.org/A185641
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, fini, full
 * Formula:   a(n) = least k >= 1 such that A098591(k) = n, else 0; computed
 *            by sieving primes up to 30*30000 and scanning k
 * Range:     u8 none, u16 n <= 255, u32 n <= 255, u64 n <= 255, u128 n <= 255,
 *            big any n
 * Validated: full, pass, 256 terms through n = 255 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A185641_KMAX 30000u
#define A185641_LIM (30u * (A185641_KMAX + 1u))

static unsigned char A185641_comp[A185641_LIM + 1];
static unsigned short A185641_first[256];
static bool A185641_ready = false;

static void A185641_init(void)
{
    static const unsigned offs[8] = {1, 7, 11, 13, 17, 19, 23, 29};
    unsigned i, j, k;
    A185641_comp[0] = 1;
    A185641_comp[1] = 1;
    for (i = 2; (unsigned long)i * i <= A185641_LIM; ++i) {
        if (!A185641_comp[i]) {
            for (j = i * i; j <= A185641_LIM; j += i)
                A185641_comp[j] = 1;
        }
    }
    for (i = 0; i < 256; ++i)
        A185641_first[i] = 0;
    for (k = 1; k <= A185641_KMAX; ++k) {
        unsigned v = 0;
        for (j = 0; j < 8; ++j)
            if (!A185641_comp[30u * k + offs[j]])
                v |= (1u << j);
        if (A185641_first[v] == 0)
            A185641_first[v] = (unsigned short)k;
    }
    A185641_ready = true;
}

seq_t a(idx_t n)
{
    if (!A185641_ready)
        A185641_init();
    if (n > 255)
        return 0;
    return (seq_t)A185641_first[(unsigned)n];
}
