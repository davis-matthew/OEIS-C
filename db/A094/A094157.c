/*
 * A094157  Bisection of A000940.
 * https://oeis.org/A094157
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000940(2*n), where A000940(m) = (1/(4m^2)) * Sum over
 *            cycle types t of the dihedral group D_m of N(t)^2 * z(t)
 *            (Burnside over D_m x D_m)
 * Range:     u8 n <= 4, u16 n <= 5, u32 n <= 7, u64 n <= 11, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 17 (2026-11-21)
 * Helpers:   totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/totient_u64.h"

/* value represented as q*D + r, 0 <= r < D; multiply by small c */
static void A000940_mulc(seq_t *q, uint64_t *r, uint64_t c, uint64_t D)
{
    unsigned __int128 t = (unsigned __int128)(*r) * c;
    *q = *q * c + (seq_t)(uint64_t)(t / D);
    *r = (uint64_t)(t % D);
}

static seq_t A000940_a(idx_t n)
{
    uint64_t D = 4 * (uint64_t)n * (uint64_t)n;
    seq_t Q = 0;
    uint64_t R = 0;
    uint64_t m, i, k;

    for (m = 1; m <= n; m++) {
        if (n % m != 0) continue;
        if (n % 2 == 0 && m == 2) continue;
        {
            seq_t q = 0;
            uint64_t r = 1;
            uint64_t ph = totient_u64(m), e = n / m;
            A000940_mulc(&q, &r, ph, D);
            A000940_mulc(&q, &r, ph, D);
            for (i = 0; i < e; i++) A000940_mulc(&q, &r, m, D);
            for (i = 2; i <= e; i++) A000940_mulc(&q, &r, i, D);
            Q += q;
            R += r;
        }
    }

    if (n % 2 == 1) {
        seq_t q = 0;
        uint64_t r = 1;
        k = (n - 1) / 2;
        A000940_mulc(&q, &r, n, D);
        A000940_mulc(&q, &r, n, D);
        for (i = 0; i < k; i++) A000940_mulc(&q, &r, 2, D);
        for (i = 2; i <= k; i++) A000940_mulc(&q, &r, i, D);
        Q += q;
        R += r;
    } else {
        seq_t q = 0;
        uint64_t r = 1;
        k = n / 2;
        A000940_mulc(&q, &r, 1 + k, D);
        A000940_mulc(&q, &r, 1 + k, D);
        for (i = 0; i < k; i++) A000940_mulc(&q, &r, 2, D);
        for (i = 2; i <= k; i++) A000940_mulc(&q, &r, i, D);
        Q += q;
        R += r;

        q = 0;
        r = 1;
        A000940_mulc(&q, &r, k, D);
        A000940_mulc(&q, &r, k, D);
        for (i = 0; i < k; i++) A000940_mulc(&q, &r, 2, D);
        for (i = 2; i + 1 <= k; i++) A000940_mulc(&q, &r, i, D);
        Q += q;
        R += r;
    }

    Q += (seq_t)(R / D);
    return Q;
}

seq_t a(idx_t n)
{
    return A000940_a(2 * n);
}
