/*
 * A197926  Numbers n such that A055265(1..n) is a solution of prime circle
 *          problem.
 * https://oeis.org/A197926
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m such that A055265(1..m) is a permutation of 1..m
 *            and A055265(m)+A055265(1) = A055265(m)+1 is prime (prime
 *            circle). Computed by generating A055265 incrementally and
 *            testing each prefix
 * Range:     u8 n <= 7, u16 n <= 16, u32 n <= 16, u64 n <= 16, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 16 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

static unsigned char *pc_used = NULL;
static uint64_t pc_ulim = 0;
static uint64_t *pc_recs = NULL;
static size_t pc_nrec = 0, pc_caprec = 0;
static uint64_t pc_count = 0, pc_max = 0, pc_prev = 0, pc_minun = 1;

static bool pc_isprime(uint64_t x)
{
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint64_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return false;
    return true;
}

static void pc_ensure_used(uint64_t need)
{
    if (need < pc_ulim) return;
    uint64_t nl = pc_ulim ? pc_ulim : 1024;
    while (nl <= need) nl *= 2;
    unsigned char *tmp = (unsigned char *)realloc(pc_used, (size_t)nl);
    if (!tmp) abort();
    memset(tmp + pc_ulim, 0, (size_t)(nl - pc_ulim));
    pc_used = tmp;
    pc_ulim = nl;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (pc_nrec < (size_t)n) {
        uint64_t t;
        if (pc_count == 0) {
            t = 1;
        } else {
            t = pc_minun;
            for (;;) {
                pc_ensure_used(t + 1);
                if (!pc_used[t] && pc_isprime(pc_prev + t)) break;
                t++;
            }
        }
        pc_ensure_used(t + 1);
        pc_used[t] = 1;
        for (;;) {
            pc_ensure_used(pc_minun + 1);
            if (!pc_used[pc_minun]) break;
            pc_minun++;
        }
        pc_prev = t;
        pc_count++;
        if (t > pc_max) pc_max = t;
        if (pc_max == pc_count && pc_isprime(t + 1)) {
            if (pc_nrec == pc_caprec) {
                pc_caprec = pc_caprec ? pc_caprec * 2 : 256;
                pc_recs = (uint64_t *)realloc(pc_recs, pc_caprec * sizeof(uint64_t));
                if (!pc_recs) abort();
            }
            pc_recs[pc_nrec++] = pc_count;
        }
    }
    return (seq_t)pc_recs[(size_t)n - 1];
}
