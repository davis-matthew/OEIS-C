/*
 * A336489  Consider the figure made up of a row of n adjacent congruent
 *          rectangles, with diagonals of all possible rectangles drawn; a(n)
 *          = number of interior vertices where exactly three lines cross.
 * https://oeis.org/A336489
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A018810(n+1)/2 for n > 2; a(1) = 0, a(2) = 1
 * Range:     u8 n <= 7, u16 n <= 31, u32 n <= 500, u64 n <= 500,
 *            u128 n <= 500, big any n
 * Validated: full, pass, 500 terms through n = 500 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define A336489_MAX_MU 20000
static int A336489_mu_arr[A336489_MAX_MU + 1];
static bool A336489_mu_ready = false;

static void A336489_init_mu(void)
{
    if (A336489_mu_ready) return;
    static char comp[A336489_MAX_MU + 1];
    static int primes[A336489_MAX_MU + 1];
    int pcnt = 0;

    A336489_mu_arr[1] = 1;
    for (int i = 2; i <= A336489_MAX_MU; ++i) {
        if (!comp[i]) {
            primes[pcnt++] = i;
            A336489_mu_arr[i] = -1;
        }
        for (int j = 0; j < pcnt; ++j) {
            int p = primes[j];
            long long prod = (long long)i * p;
            if (prod > A336489_MAX_MU) break;
            int ip = (int)prod;
            comp[ip] = 1;
            if (i % p == 0) {
                A336489_mu_arr[ip] = 0;
                break;
            } else {
                A336489_mu_arr[ip] = -A336489_mu_arr[i];
            }
        }
    }
    A336489_mu_ready = true;
}

static seq_t A336489_f_term(idx_t n, idx_t k)
{
    if (n <= k) return 0;

    idx_t M = (n - 1) / k;
    seq_t n_sq = n;
    seq_t k_sq = k;

    seq_t result = (seq_t)4 * n_sq * (n_sq - k_sq);

    for (idx_t d = 1; d <= M; ++d) {
        int mud = A336489_mu_arr[d];
        if (!mud) continue;

        idx_t L = M / d;
        seq_t L_sq = L;
        seq_t T = L_sq * n_sq - k_sq * (seq_t)d * (L_sq * (L_sq + 1) / 2);
        seq_t sq = T * T;

        if (mud == 1) {
            result += sq * 4;
        } else {
            result -= sq * 4;
        }
    }

    return result;
}

static seq_t A336489_A018810_a(idx_t n)
{
    A336489_init_mu();

    seq_t f2 = A336489_f_term(n, 2);
    seq_t f3 = A336489_f_term(n, 3);
    seq_t f4 = A336489_f_term(n, 4);

    seq_t sum = f2 + f4;
    seq_t two_f3 = f3 << 1;
    seq_t diff = sum - two_f3;
    return diff >> 1;
}

seq_t a(idx_t n)
{
    if (n <= 1) return 0;
    if (n == 2) return 1;
    return A336489_A018810_a(n + 1) / 2;
}
