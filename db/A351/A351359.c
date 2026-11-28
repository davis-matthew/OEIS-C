/*
 * A351359  Number of binary necklaces with n beads and at least two
 *          consecutive black beads.
 * https://oeis.org/A351359
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000031(n) - A000358(n), with a(1) = 0 special-cased.
 *            A000031(n) = (1/n)*Sum_{d|n} phi(d)*2^(n/d); A000358(n) =
 *            (1/n)*Sum_{d|n} phi(n/d)*L(d), L = Lucas numbers
 * Range:     u8 n <= 11, u16 n <= 20, u32 n <= 36, u64 n <= 36, u128 n <= 36,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 36 (2026-11-21)
 * Helpers:   totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/totient_u64.h"

static seq_t A000031_pow2_divmod(unsigned long long k, unsigned long long m, unsigned long long *rem)
{
    seq_t q = (seq_t)(1ULL / m);
    unsigned long long r = 1ULL % m;
    unsigned long long i;
    for (i = 0; i < k; i++) {
        q = q + q;
        r = r + r;
        if (r >= m) {
            r -= m;
            q += 1;
        }
    }
    *rem = r;
    return q;
}

static seq_t A000031_a(idx_t n)
{
    unsigned long long nn, d, R = 0;
    seq_t Q = 0;
    if (n == 0)
        return 1;
    nn = (unsigned long long)n;
    for (d = 1; d <= nn; d++) {
        unsigned long long r, ph, t;
        seq_t q;
        if (nn % d != 0)
            continue;
        ph = totient_u64(d);
        q = A000031_pow2_divmod(nn / d, nn, &r);
        Q += q * (seq_t)ph;
        t = ph * r;
        Q += (seq_t)(t / nn);
        R += t % nn;
        if (R >= nn) {
            R -= nn;
            Q += 1;
        }
    }
    return Q;
}

static seq_t A000358_a(idx_t n) {
    uint64_t N = (uint64_t)n;
    seq_t pq = (seq_t)(2 / N);
    uint64_t pr = 2 % N;
    seq_t cq = (seq_t)(1 / N);
    uint64_t cr = 1 % N;

    seq_t Q = 0;
    uint64_t R = 0;

    for (uint64_t k = 1; k <= N; k++) {
        if (N % k == 0) {
            uint64_t ph = totient_u64(N / k);
            unsigned __int128 t = (unsigned __int128)ph * cr;
            Q += (seq_t)ph * cq + (seq_t)(uint64_t)(t / N);
            R += (uint64_t)(t % N);
            if (R >= N) {
                Q += (seq_t)(R / N);
                R %= N;
            }
        }
        if (k == N) break;
        seq_t nq = cq + pq;
        uint64_t nr = cr + pr;
        if (nr >= N) {
            nr -= N;
            nq += 1;
        }
        pq = cq;
        pr = cr;
        cq = nq;
        cr = nr;
    }
    return Q;
}

seq_t a(idx_t n)
{
    if (n <= 1)
        return 0;
    return A000031_a(n) - A000358_a(n);
}
