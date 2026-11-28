/*
 * A374906  a(n) is the least number whose divisors have a mean number of
 *          divisors that equals n.
 * https://oeis.org/A374906
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   for k = Prod p_i^e_i the mean of tau over the divisors is Prod (e_i+2)/2, so a(n) is the
 *            least Prod prime(i)^(f_i-2) over non-increasing f_i >= 3 with Prod f_i = n*2^r; candidates
 *            are compared by logarithm with an exact bignum tie-break
 * Range:     u8 n <= 6, u16 n <= 16, u32 n <= 30, u64 n <= 66, u128 n <= 126,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>
#include "../utils/bignum.h"

static const uint32_t A374906_pr[40] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173};
static uint64_t A374906_n;
static uint64_t A374906_f[40], A374906_bf[40];
static int A374906_br;
static double A374906_bl;

static void A374906_val(bn *x, const uint64_t *f, int r)
{
    bn t = {0}, u = {0};
    bn_set_u64(x, 1);
    for (int i = 0; i < r; i++) { bn_pow_u64(&t, A374906_pr[i], f[i] - 2); bn_mul(&u, x, &t); bn_copy(x, &u); }
    bn_free(&t); bn_free(&u);
}

static void A374906_dfs(int r, uint64_t F, uint64_t maxf, double L)
{
    if (A374906_br >= 0 && L > A374906_bl * (1 + 1e-12) + 1e-9) return;
    if (F == (A374906_n << r)) {
        int better = A374906_br < 0 || L < A374906_bl * (1 - 1e-12) - 1e-9;
        if (!better) {
            bn x = {0}, y = {0};
            A374906_val(&x, A374906_f, r); A374906_val(&y, A374906_bf, A374906_br);
            better = bn_cmp(&x, &y) < 0;
            bn_free(&x); bn_free(&y);
        }
        if (better) { A374906_br = r; A374906_bl = L; for (int i = 0; i < r; i++) A374906_bf[i] = A374906_f[i]; }
        return;
    }
    if (r >= 40) return;
    for (uint64_t f = maxf; f >= 3; f--) {
        /* Prod f_i / 2^r stays <= n */
        if ((unsigned __int128)F * f > ((unsigned __int128)A374906_n << (r + 1))) continue;
        A374906_f[r] = f;
        A374906_dfs(r + 1, F * f, f, L + (double)(f - 2) * log((double)A374906_pr[r]));
    }
}

seq_t a(idx_t n)
{
    if (n == 1) return 1;
    A374906_n = (uint64_t)n;
    A374906_br = -1;
    A374906_dfs(0, 1, 2 * (uint64_t)n, 0.0);
    bn x = {0};
    A374906_val(&x, A374906_bf, A374906_br);
    seq_t res = bn_to_seq(&x);
    bn_free(&x);
    return res;
}
