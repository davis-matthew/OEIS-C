/*
 * A373092  The number of iterations of the map x -> A093653(x) that are
 *          required to reach from n to one of the fixed points, 1, 2, 3 or 6.
 * https://oeis.org/A373092
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, base
 * Formula:   a(n) = number of iterations of x -> A093653(x) (sum over d|x of
 *            popcount(d)) needed to reach 1, 2, 3 or 6 from n; computed by
 *            direct iteration
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static void A373092_gen(int idx, uint64_t current, const uint64_t *pr, const int *ex,
                        int cnt, uint64_t *sum)
{
    if (idx == cnt) {
        *sum += (uint64_t)__builtin_popcountll(current);
        return;
    }
    uint64_t val = 1;
    for (int e = 0; e <= ex[idx]; ++e) {
        A373092_gen(idx + 1, current * val, pr, ex, cnt, sum);
        val *= pr[idx];
    }
}

static uint64_t A373092_step(uint64_t nn)
{
    uint64_t primes[20];
    int exps[20];
    int cnt = 0;
    uint64_t tmp = nn;
    for (uint64_t p = 2; p * p <= tmp; ++p) {
        if (tmp % p == 0) {
            int e = 0;
            do { tmp /= p; ++e; } while (tmp % p == 0);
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
    uint64_t sum = 0;
    A373092_gen(0, 1, primes, exps, cnt, &sum);
    return sum;
}

seq_t a(idx_t n)
{
    uint64_t x = (uint64_t)n;
    unsigned long long steps = 0;
    while (!(x == 1 || x == 2 || x == 3 || x == 6)) {
        x = A373092_step(x);
        ++steps;
    }
    return (seq_t)steps;
}
