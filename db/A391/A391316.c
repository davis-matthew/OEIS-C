/*
 * A391316  a(n) is the smallest composite k such that radical(k) = sopfr(k) =
 *          A350352(n).
 * https://oeis.org/A391316
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = min prod p^e_p over exponents e_p>=1 on the primes p of
 *            m=A350352(n) with sum e_p*p = m; computed by an
 *            unbounded-knapsack DP over the remainder m - sopfr(m),
 *            minimising the sum of logs
 * Range:     u8 none, u16 n <= 1, u32 n <= 6, u64 n <= 19, u128 n <= 57,
 *            big any n
 * Validated: full, pass, 2600 terms through n = 2600 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

static void A350352_sieve_terms(uint64_t bound, uint64_t **out_terms, size_t *out_len)
{
    uint8_t *is_pr = (uint8_t*)calloc(bound + 1, 1);
    uint8_t *cnt   = (uint8_t*)calloc(bound + 1, 1);
    uint8_t *sqf   = (uint8_t*)calloc(bound + 1, 1);
    if (!is_pr || !cnt || !sqf) abort();
    memset(is_pr, 1, bound + 1);
    is_pr[0] = is_pr[1] = 0;
    memset(sqf, 1, bound + 1);
    sqf[0] = sqf[1] = 0;
    for (uint64_t p = 2; p * p <= bound; ++p)
        if (is_pr[p])
            for (uint64_t j = p * p; j <= bound; j += p) is_pr[j] = 0;
    for (uint64_t p = 2; p <= bound; ++p) {
        if (!is_pr[p]) continue;
        for (uint64_t j = p; j <= bound; j += p) cnt[j]++;
        uint64_t sq = p * p;
        if (sq <= bound)
            for (uint64_t j = sq; j <= bound; j += sq) sqf[j] = 0;
    }
    *out_len = 0;
    *out_terms = (uint64_t*)malloc((bound + 1) * sizeof(uint64_t));
    if (!*out_terms) abort();
    for (uint64_t i = 2; i <= bound; ++i)
        if (sqf[i] && cnt[i] >= 3) (*out_terms)[(*out_len)++] = i;
    free(is_pr); free(cnt); free(sqf);
}

static uint64_t *A350352_terms = NULL;
static size_t A350352_len = 0;

static uint64_t A391316_nth_m(idx_t n)
{
    if (A350352_len < n) {
        uint64_t bound = (uint64_t)n * 5;
        if (bound < 100) bound = 100;
        while (1) {
            uint64_t *nt = NULL;
            size_t nl = 0;
            A350352_sieve_terms(bound, &nt, &nl);
            if (nl >= n) {
                if (A350352_terms) free(A350352_terms);
                A350352_terms = nt;
                A350352_len = nl;
                break;
            }
            free(nt);
            bound <<= 1;
        }
    }
    return A350352_terms[n - 1];
}

seq_t a(idx_t n)
{
    uint64_t m = A391316_nth_m(n);
    uint64_t pr[20];
    double lp[20];
    int k = 0;
    uint64_t t = m, s = 0;
    for (uint64_t p = 2; p * p <= t; ++p) {
        if (t % p == 0) {
            pr[k] = p; lp[k] = log((double)p); k++; s += p;
            while (t % p == 0) t /= p;
        }
    }
    if (t > 1) { pr[k] = t; lp[k] = log((double)t); k++; s += t; }

    uint64_t R = m - s;
    double *d = (double*)malloc((R + 1) * sizeof(double));
    int *ch = (int*)malloc((R + 1) * sizeof(int));
    if (!d || !ch) abort();
    d[0] = 0.0;
    ch[0] = -1;
    for (uint64_t r = 1; r <= R; ++r) {
        double best = 1e300;
        int bc = -1;
        for (int i = 0; i < k; ++i) {
            if (pr[i] > r) continue;
            double prev = d[r - pr[i]];
            if (prev >= 1e299) continue;
            double c = prev + lp[i];
            if (c < best) { best = c; bc = i; }
        }
        d[r] = best;
        ch[r] = bc;
    }
    seq_t prod = (seq_t)m;
    if (d[R] < 1e299) {
        uint64_t r = R;
        while (r > 0) {
            int i = ch[r];
            prod *= (seq_t)pr[i];
            r -= pr[i];
        }
    }
    free(d);
    free(ch);
    return prod;
}
