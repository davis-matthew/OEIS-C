/*
 * A080499  Duplicate of A072513.
 * https://oeis.org/A080499
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = Product_{d|n, d<n} (n-d); duplicate of A072513
 * Range:     i8 n <= 7, i16 n <= 11, i32 n <= 19, i64 n <= 19, i128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static void A072513_rec_divs(idx_t n, int idx, seq_t cur,
                             const uint64_t primes[], const int exps[],
                             int cnt, seq_t *res)
{
    if (idx == cnt) {
        if (cur != (seq_t)n) {
            *res *= ((seq_t)n - cur);
        }
        return;
    }
    seq_t val = cur;
    for (int k = 0; k <= exps[idx]; ++k) {
        A072513_rec_divs(n, idx + 1, val, primes, exps, cnt, res);
        val *= (seq_t)primes[idx];
    }
}

static seq_t A072513_a(idx_t n)
{
    if (n <= 1) {
        return 1;
    }

    uint64_t primes[64];
    int exps[64];
    int cnt = 0;
    uint64_t tmp = n;

    for (uint64_t p = 2; p * p <= tmp; ++p) {
        if (tmp % p == 0) {
            int e = 0;
            while (tmp % p == 0) {
                tmp /= p;
                ++e;
            }
            primes[cnt] = p;
            exps[cnt] = e;
            ++cnt;
        }
    }
    if (tmp > 1) {
        primes[cnt] = tmp;
        exps[cnt] = 1;
        ++cnt;
    }

    seq_t result = 1;
    A072513_rec_divs(n, 0, (seq_t)1, primes, exps, cnt, &result);
    return result;
}

seq_t a(idx_t n)
{
    return A072513_a(n);
}
