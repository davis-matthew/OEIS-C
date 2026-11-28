/*
 * A004577  Erroneous version of A000940.
 * https://oeis.org/A004577
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A000940(n) for n >= 3, except for the two misprinted
 *            terms * of this erroneous (dead) entry: a(6) = 7 (A000940(6) =
 *            12) and * a(12) = 80017 (A000940(12) = 836017). * A000940(n) =
 *            (1/(4n^2)) * Sum_{cycle types t} N(t)^2 * z(t) (Burnside over *
 *            D_n x D_n acting on vertex orderings)
 * Range:     i8 n <= 7, i16 n <= 10, i32 n <= 12, i64 n <= 12, i128 n <= 12,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 12 (2026-11-21)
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
    /* misprinted terms of this erroneous entry */
    if (n == 6) return (seq_t)7;
    if (n == 12) return (seq_t)80017;
    return A000940_a(n);
}
