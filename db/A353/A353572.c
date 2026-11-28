/*
 * A353572  Shifted variant of A342002: a(n) = A353571(A276086(n)), where
 *          A353571(x) = A003415(A003961(x)) / A003557(A003961(x)) and A276086
 *          is the primorial base exp-function.
 * https://oeis.org/A353572
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = rad(s) * Sum_k d_k/prime(k+2), where d_k are the digits
 *            of n in primorial base (d_k < prime(k+1)) and s = Product
 *            prime(k+2)^d_k; i.e. a(n) = A353571(A276086(n))
 * Range:     u8 n <= 37, u16 n <= 2557, u32 n <= 11550, u64 n <= 11550,
 *            u128 n <= 11550, big any n
 * Validated: full, pass, 11551 terms through n = 11550 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static const unsigned a353572_pr[] = {
    2u, 3u, 5u, 7u, 11u, 13u, 17u, 19u, 23u, 29u, 31u, 37u, 41u, 43u, 47u,
    53u, 59u, 61u, 67u, 71u, 73u, 79u, 83u, 89u, 97u, 101u
};

seq_t a(idx_t n)
{
    unsigned digs[24];
    size_t cnt = 0;
    idx_t t = n;
    seq_t rad = 1;

    while (t > 0 && cnt < 24) {
        unsigned p = a353572_pr[cnt];
        unsigned d = (unsigned)(t % p);
        t /= p;
        digs[cnt] = d;
        if (d > 0) rad *= (seq_t)a353572_pr[cnt + 1];
        ++cnt;
    }

    seq_t result = 0;
    for (size_t k = 0; k < cnt; ++k) {
        if (digs[k] == 0) continue;
        result += (rad / (seq_t)a353572_pr[k + 1]) * (seq_t)digs[k];
    }
    return result;
}
