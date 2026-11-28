/*
 * A323901  a(n) = A002487(A163511(n)).
 * https://oeis.org/A323901
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A002487(A163511(n)); A163511(0)=1, A163511(n) = p(r) *
 *            Prod_{m=1..r} p(m)^A163510(n,m), r = A000120(n); A002487(0)=0,
 *            A002487(1)=1, A002487(2k)=A002487(k),
 *            A002487(2k+1)=A002487(k)+A002487(k+1)
 * Range:     u8 n <= 34, u16 n <= 258, u32 n <= 8206, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const uint32_t A323901_primes[32] = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53,
    59, 61, 67, 71, 73, 79, 83, 89, 97, 101, 103, 107, 109, 113, 127, 131
};

static seq_t A323901_A163511(idx_t n)
{
    if (n == 0) return (seq_t)1;
    unsigned cnt = 0;
    unsigned prev = 0;
    unsigned bitpos = 1;
    idx_t tmp = n;
    unsigned pos[64];
    while (tmp) {
        if (tmp & 1) pos[cnt++] = bitpos;
        ++bitpos;
        tmp >>= 1;
    }
    seq_t result = (seq_t)A323901_primes[cnt - 1];
    for (unsigned i = 0; i < cnt; ++i) {
        unsigned exp = pos[i] - prev - 1;
        for (unsigned e = 0; e < exp; ++e) result *= (seq_t)A323901_primes[i];
        prev = pos[i];
    }
    return result;
}

static seq_t A323901_stern(seq_t x)
{
    seq_t p = 1, q = 0;
    while (x > 0) {
        if ((x & 1) != 0) q += p;
        else p += q;
        x >>= 1;
    }
    return q;
}

seq_t a(idx_t n)
{
    return A323901_stern(A323901_A163511(n));
}
