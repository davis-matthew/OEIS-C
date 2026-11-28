/*
 * A369875  a(n) = [x^n] Product_{d|n} (x^d + 1 + 1/x^d).
 * https://oeis.org/A369875
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of solutions to n = Σ_{d|n} c_i d, c_i∈{-1,0,1}
 * Range:     u8 n <= 47, u16 n <= 119, u32 n <= 719, u64 n <= 5039,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-22)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* Implements the count by dynamic programming over the divisors of n. */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *dp = NULL;          /* DP array for current sums */
static seq_t *newdp = NULL;       /* Temporary DP array */
static idx_t dp_cap = 0;          /* Capacity of the DP arrays (size = 2*n + 1) */

static void ensure_dp_cap(idx_t len)
{
    if (len <= dp_cap) return;
    if (dp)  mem_free(dp);
    if (newdp) mem_free(newdp);
    dp_cap = len;
    dp = mem_new(seq_t, len);
    newdp = mem_new(seq_t, len);
}

static void factorize(uint64_t n, uint64_t *pr, int *ex, size_t *cnt)
{
    *cnt = 0;
    uint64_t m = n;
    for (uint64_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            int e = 0;
            while (m % p == 0) { m /= p; ++e; }
            pr[(*cnt)] = p;
            ex[(*cnt)] = e;
            ++(*cnt);
        }
    }
    if (m > 1) {
        pr[(*cnt)] = m;
        ex[(*cnt)] = 1;
        ++(*cnt);
    }
}

static void generate_divisors(uint64_t *pr, int *ex, size_t cnt,
                              uint64_t *divs, size_t *div_len)
{
    divs[0] = 1;
    *div_len = 1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t p = pr[i];
        int e = ex[i];
        size_t old_len = *div_len;
        uint64_t mult = 1;
        for (int k = 1; k <= e; ++k) {
            mult *= p;
            for (size_t j = 0; j < old_len; ++j) {
                divs[(*div_len)] = divs[j] * mult;
                ++(*div_len);
            }
        }
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;  /* Off‑by‑one guard; not used at the offset 1 */

    /* The partial sums run over [-sigma(n), sigma(n)]: a window of [-n, n]
       (the old size) dropped sums that come back to n later (a(120)). */
    idx_t sig = 0;
    for (idx_t d = 1; d <= n; ++d) if (n % d == 0) sig += d;
    idx_t len = sig * 2 + 1;
    ensure_dp_cap(len);

    /* Clear DP arrays */
    mem_set(dp, 0, len * sizeof(seq_t));
    mem_set(newdp, 0, len * sizeof(seq_t));

    idx_t offset = sig;        /* index of sum = 0 */
    dp[offset] = 1;            /* one way to achieve sum 0 */

    /* Factor n to get its divisors */
    uint64_t primes[64];
    int exps[64];
    size_t factor_cnt;
    factorize((uint64_t)n, primes, exps, &factor_cnt);

    uint64_t divs[512];
    size_t div_len;
    generate_divisors(primes, exps, factor_cnt, divs, &div_len);

    /* every coefficient is at most 3^tau(n) < 2^127 for tau(n) <= 80 (true
       for all n < 20000 and many more): then the DP runs exactly in 128 bits,
       much faster than in seq_t under big */
    if (div_len <= 80) {
        unsigned __int128 *A = (unsigned __int128 *)calloc((size_t)len, sizeof(unsigned __int128));
        unsigned __int128 *B = (unsigned __int128 *)calloc((size_t)len, sizeof(unsigned __int128));
        idx_t done2 = 0;
        if (!A || !B) exit(EXIT_FAILURE);
        A[offset] = 1;
        for (size_t di = 0; di < div_len; ++di) {
            idx_t id = (idx_t)divs[di], lo = offset - done2, hi = offset + done2, s;
            for (s = lo - id; s <= hi + id; ++s) B[s] = 0;
            for (s = lo; s <= hi; ++s) {
                unsigned __int128 v = A[s];
                if (!v) continue;
                B[s] += v; B[s + id] += v; B[s - id] += v;
            }
            { unsigned __int128 *t = A; A = B; B = t; }
            done2 += id;
        }
        {
            unsigned __int128 r = A[offset + n];
            free(A); free(B);
            return (seq_t)r;
        }
    }

    /* Dynamic programming over the divisors, largest first; only sums that
       are reachable so far and from which n is still reachable with the
       remaining divisors are visited (speed only) */
    for (size_t i = 0; i < div_len; ++i)
        for (size_t j = i + 1; j < div_len; ++j)
            if (divs[j] > divs[i]) { uint64_t t = divs[i]; divs[i] = divs[j]; divs[j] = t; }
    idx_t done = 0, rest = sig;
    for (size_t di = 0; di < div_len; ++di) {
        uint64_t d = divs[di];
        idx_t id = (idx_t)d;          /* safe cast: d <= n <= idx_t */
        idx_t lo = offset - done, hi = offset + done;    /* reachable so far */
        /* reset newdp */
        mem_set(newdp, 0, len * sizeof(seq_t));
        rest -= id;

        /* Update possibilities for this divisor */
        for (idx_t s = lo; s <= hi; ++s) {
            seq_t val = dp[s];
            if (val == 0) continue;

            /* coefficient 0 */
            newdp[s] += val;
            /* coefficient +d */
            if (s + id < len) newdp[s + id] += val;
            /* coefficient -d */
            if (s >= id)      newdp[s - id] += val;
        }

        /* swap dp and newdp for next iteration */
        seq_t *tmp = dp;
        dp = newdp;
        newdp = tmp;
        done += id;
        /* drop sums that cannot reach n with the remaining divisors */
        for (idx_t s = offset - done; s <= offset + done; ++s) {
            idx_t v = s, tgt = offset + n;
            if ((v > tgt ? v - tgt : tgt - v) > rest) dp[s] = 0;
        }
    }

    /* Answer corresponds to sum = n */
    return dp[offset + n];
}
