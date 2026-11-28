/*
 * A134385  Values of product d(n)*sopf(n) associated with A134382.
 * https://oeis.org/A134385
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, fini, full
 * Formula:   a(n) = d(k)*sopf(k) = sigma(k)/n, where k = A134382(n) is the
 *            smallest k > A134382(n-1) with sigma(k) = n*d(k)*sopf(k);
 *            computed by a segmented sieve search over k
 * Range:     u8 n <= 2, u16 n <= 32, u32 n <= 32, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 32 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#define A134385_B 65536u
#define A134385_MAXN 32
#define A134385_KLIMIT 1500000000ULL

static uint32_t A134385_pr[4300];
static size_t A134385_npr = 0;

static uint64_t A134385_rem[A134385_B];
static uint64_t A134385_sig[A134385_B];
static uint64_t A134385_sp[A134385_B];
static uint32_t A134385_dd[A134385_B];

static uint64_t A134385_res[A134385_MAXN + 1];
static unsigned A134385_found = 0;
static uint64_t A134385_lo = 1;
static bool A134385_done = false;

static void A134385_init(void)
{
    if (A134385_npr) return;
    static bool comp[40001];
    for (uint32_t i = 2; i <= 40000; ++i) {
        if (!comp[i]) {
            A134385_pr[A134385_npr++] = i;
            for (uint64_t j = (uint64_t)i * i; j <= 40000; j += i) comp[j] = true;
        }
    }
}

static void A134385_block(void)
{
    uint64_t lo = A134385_lo, hi = lo + A134385_B;
    for (uint32_t i = 0; i < A134385_B; ++i) {
        A134385_rem[i] = lo + i;
        A134385_sig[i] = 1;
        A134385_sp[i] = 0;
        A134385_dd[i] = 1;
    }
    for (size_t t = 0; t < A134385_npr; ++t) {
        uint64_t p = A134385_pr[t];
        if (p * p >= hi) break;
        uint64_t m = ((lo + p - 1) / p) * p;
        for (; m < hi; m += p) {
            uint32_t i = (uint32_t)(m - lo);
            uint64_t r = A134385_rem[i];
            unsigned e = 0;
            uint64_t s = 1, pw = 1;
            while (r % p == 0) {
                r /= p;
                pw *= p;
                s += pw;
                ++e;
            }
            A134385_rem[i] = r;
            A134385_dd[i] *= (e + 1);
            A134385_sig[i] *= s;
            A134385_sp[i] += p;
        }
    }
    for (uint32_t i = 0; i < A134385_B && !A134385_done; ++i) {
        uint64_t r = A134385_rem[i];
        uint64_t d = A134385_dd[i], s = A134385_sig[i], sp = A134385_sp[i];
        if (r > 1) {
            d *= 2;
            s *= (r + 1);
            sp += r;
        }
        uint64_t n = (uint64_t)A134385_found + 1;
        if (s == n * d * sp) {
            A134385_res[n] = d * sp;
            ++A134385_found;
            if (A134385_found >= A134385_MAXN) A134385_done = true;
        }
    }
    A134385_lo = hi;
    if (A134385_lo > A134385_KLIMIT) A134385_done = true;
}

seq_t a(idx_t n)
{
    if (n < 1 || n > (idx_t)A134385_MAXN) return (seq_t)0;
    A134385_init();
    while (A134385_found < (unsigned)n && !A134385_done)
        A134385_block();
    if (A134385_found < (unsigned)n) return (seq_t)0;
    return (seq_t)A134385_res[(unsigned)n];
}
