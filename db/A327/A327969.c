/*
 * A327969  The length of a shortest path from n to zero when using the
 *          transitions x -> A003415(x) and x -> A276086(x), or -1 if no zero
 *          can ever be reached from n.
 * https://oeis.org/A327969
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, hard, more
 * Formula:   breadth-first search from n over the transitions x -> A003415(x)
 *            (arithmetic derivative) and x -> A276086(x) (primorial base
 *            exp-function); a(n) = length of the shortest path to 0, a(0) =
 *            0, or -1 if 0 is never reached. Intermediate values above 10^12
 *            are pruned
 * Range:     u8 n <= 23, u16 n <= 23, u32 n <= 23, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

#define A327969_CAP 1000000000000ULL
#define A327969_MAXNODES (1 << 16)
#define A327969_MAXLEVEL 30

static uint64_t A327969_deriv(uint64_t x)
{
    if (x < 2) return 0;
    uint64_t rem = x, res = 0;
    for (uint64_t p = 2; p * p <= rem; p += (p == 2 ? 1 : 2)) {
        int e = 0;
        while (rem % p == 0) { rem /= p; e++; }
        if (e) res += (x / p) * (uint64_t)e;
    }
    if (rem > 1) res += x / rem;
    return res;
}

/* returns false if result exceeds cap */
static bool A327969_expb(uint64_t x, uint64_t *out)
{
    static const uint64_t pr[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    unsigned __int128 res = 1;
    int k = 0;
    while (x > 0) {
        if (k >= 16) return false;
        uint64_t d = x % pr[k];
        x /= pr[k];
        for (uint64_t i = 0; i < d; i++) {
            res *= pr[k];
            if (res > (unsigned __int128)A327969_CAP) return false;
        }
        k++;
    }
    *out = (uint64_t)res;
    return true;
}

static uint64_t A327969_nodes[A327969_MAXNODES];

static bool A327969_seen(size_t cnt, uint64_t v)
{
    for (size_t t = 0; t < cnt; t++)
        if (A327969_nodes[t] == v) return true;
    return false;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if ((uint64_t)n > A327969_CAP) return (seq_t)0 - 1;

    size_t cnt = 0;
    A327969_nodes[cnt++] = (uint64_t)n;
    size_t lo = 0, hi = 1;   /* current frontier = nodes[lo..hi) */

    for (int level = 0; level < A327969_MAXLEVEL && lo < hi; level++) {
        for (size_t i = lo; i < hi; i++) {
            uint64_t x = A327969_nodes[i];
            uint64_t c[2];
            int nc = 0;
            uint64_t d = A327969_deriv(x);
            if (d <= A327969_CAP) c[nc++] = d;
            uint64_t b;
            if (A327969_expb(x, &b)) c[nc++] = b;
            for (int j = 0; j < nc; j++) {
                if (c[j] == 0) return (seq_t)(level + 1);
                if (!A327969_seen(cnt, c[j])) {
                    if (cnt >= A327969_MAXNODES) return (seq_t)0 - 1;
                    A327969_nodes[cnt++] = c[j];
                }
            }
        }
        lo = hi;
        hi = cnt;
    }
    return (seq_t)0 - 1;
}
