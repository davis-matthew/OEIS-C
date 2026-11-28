/*
 * A134384  Values of sopf(n) associated with A134382.
 * https://oeis.org/A134384
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, fini, full
 * Formula:   a(n) = A008472(A134382(n)); A134382(n) found by a
 *            segmented-sieve search for the smallest k > A134382(n-1) with
 *            n*d(k)*sopf(k) = sigma(k)
 * Range:     u8 n <= 22, u16 n <= 32, u32 n <= 32, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 32 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

#define A134384_B (1u << 18)

static uint64_t A134384_found[33];
static unsigned A134384_cnt = 0;
static uint64_t A134384_lo = 2;
static uint32_t A134384_pr[4000];
static unsigned A134384_np = 0;

static uint64_t A134384_rem[A134384_B];
static uint64_t A134384_d[A134384_B];
static uint64_t A134384_sg[A134384_B];
static uint64_t A134384_sp[A134384_B];

static void A134384_init(void)
{
    if (A134384_np) return;
    static unsigned char comp[40001];
    for (uint32_t i = 2; i <= 40000; ++i) {
        if (!comp[i]) {
            if (A134384_np < 4000) A134384_pr[A134384_np++] = i;
            for (uint32_t j = i * i; j <= 40000 && (uint64_t)i * i <= 40000; j += i)
                comp[j] = 1;
        }
    }
}

static void A134384_block(void)
{
    uint64_t lo = A134384_lo, hi = lo + A134384_B;
    for (uint32_t i = 0; i < A134384_B; ++i) {
        A134384_rem[i] = lo + i;
        A134384_d[i] = 1;
        A134384_sg[i] = 1;
        A134384_sp[i] = 0;
    }
    for (unsigned t = 0; t < A134384_np; ++t) {
        uint64_t p = A134384_pr[t];
        if (p * p >= hi) break;
        uint64_t m = (lo + p - 1) / p * p;
        for (; m < hi; m += p) {
            uint32_t i = (uint32_t)(m - lo);
            unsigned e = 0;
            uint64_t r = A134384_rem[i];
            while (r % p == 0) { r /= p; ++e; }
            A134384_rem[i] = r;
            uint64_t pw = 1, s = 1;
            for (unsigned j = 0; j < e; ++j) { pw *= p; s += pw; }
            A134384_sg[i] *= s;
            A134384_d[i] *= (e + 1);
            A134384_sp[i] += p;
        }
    }
    for (uint32_t i = 0; i < A134384_B && A134384_cnt < 32; ++i) {
        uint64_t r = A134384_rem[i];
        if (r > 1) {
            A134384_d[i] *= 2;
            A134384_sg[i] *= (r + 1);
            A134384_sp[i] += r;
        }
        if (A134384_sp[i] == 0) continue;
        uint64_t target = A134384_cnt + 1;
        if (target * A134384_d[i] * A134384_sp[i] == A134384_sg[i])
            A134384_found[A134384_cnt++] = A134384_sp[i];
    }
    A134384_lo = hi;
}

seq_t a(idx_t n)
{
    if (n == 0 || n > 32) return (seq_t)0;
    A134384_init();
    while (A134384_cnt < n) A134384_block();
    return (seq_t)A134384_found[n - 1];
}
