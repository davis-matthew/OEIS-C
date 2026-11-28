/*
 * A134383  Values of d(n) associated with A134382.
 * https://oeis.org/A134383
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, fini, full
 * Formula:   a(n) = A000005(A134382(n)); A134382(n) is found by a
 *            segmented-sieve search for the smallest k > A134382(n-1) with
 *            n*d(k)*sopf(k) = sigma(k)
 * Range:     u8 n <= 32, u16 n <= 32, u32 n <= 32, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 32 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

#define BLK 65536u
#define KLIMIT 1000000000ULL
#define NTERMS 32

static uint32_t g_primes[4300];
static size_t g_pc = 0;
static uint32_t g_rem[BLK];
static uint32_t g_d[BLK];
static uint64_t g_sop[BLK];
static uint64_t g_sig[BLK];

static uint64_t g_dval[NTERMS + 1];
static int g_count = 0;
static uint64_t g_next = 2;
static int g_done = 0;

static void A134383_init(void)
{
    static char comp[40001];
    uint32_t i, j;
    if (g_pc) return;
    for (i = 2; i <= 40000; i++) {
        if (!comp[i]) {
            g_primes[g_pc++] = i;
            for (j = i * i; j <= 40000 && (uint64_t)i * i <= 40000; j += i)
                comp[j] = 1;
        }
    }
}

static void A134383_extend(int target)
{
    A134383_init();
    while (g_count < target && !g_done) {
        uint64_t lo = g_next, hi, k;
        uint32_t len, i;
        size_t pi;
        int found = 0;
        if (lo > KLIMIT) { g_done = 1; break; }
        hi = lo + BLK;
        if (hi > KLIMIT + 1) hi = KLIMIT + 1;
        len = (uint32_t)(hi - lo);
        for (i = 0; i < len; i++) {
            g_rem[i] = (uint32_t)(lo + i);
            g_d[i] = 1;
            g_sop[i] = 0;
            g_sig[i] = 1;
        }
        for (pi = 0; pi < g_pc; pi++) {
            uint64_t p = g_primes[pi];
            uint64_t m;
            if (p * p >= hi) break;
            m = ((lo + p - 1) / p) * p;
            for (; m < hi; m += p) {
                uint32_t idx = (uint32_t)(m - lo);
                uint32_t e = 0;
                uint64_t pw = 1, s = 1;
                while (g_rem[idx] % p == 0) {
                    g_rem[idx] /= (uint32_t)p;
                    e++;
                    pw *= p;
                    s += pw;
                }
                g_d[idx] *= (e + 1);
                g_sop[idx] += p;
                g_sig[idx] *= s;
            }
        }
        for (i = 0; i < len; i++) {
            if (g_rem[i] > 1) {
                g_d[i] *= 2;
                g_sop[i] += g_rem[i];
                g_sig[i] *= ((uint64_t)g_rem[i] + 1);
            }
        }
        for (i = 0; i < len; i++) {
            k = lo + i;
            if (k < 2) continue;
            if ((uint64_t)(g_count + 1) * g_d[i] * g_sop[i] == g_sig[i]) {
                g_count++;
                g_dval[g_count] = g_d[i];
                g_next = k + 1;
                found = 1;
                break;
            }
        }
        if (!found) g_next = hi;
        /* if found, loop restarts block at k+1 with updated n */
    }
}

seq_t a(idx_t n)
{
    if (n == 0 || n > (idx_t)NTERMS) return (seq_t)0;
    A134383_extend((int)n);
    if ((int)n > g_count) return (seq_t)0;
    return (seq_t)g_dval[(int)n];
}
