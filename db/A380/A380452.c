/*
 * A380452  Perfect powers k^m, m > 1, omega(k) > 1, such that A053669(k) >
 *          A006530(k) that are not also products of primorials, where omega =
 *          A001221.
 * https://oeis.org/A380452
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. Every term is N = r^m with m >= 2, where r is not a
 *            perfect power (gcd of its exponents is 1), omega(r) > 1, the
 *            primes of r are exactly 2,3,...,p_j with none skipped (so
 *            A053669(r) > A006530(r)), and its exponents are not
 *            nonincreasing (so N is not in A025487). Each N has exactly one
 *            suc...
 * Range:     u8 none, u16 n <= 7, u32 n <= 185, u64 n <= 9168,
 *            u128 n <= 16384, big n <= 11167
 * Validated: full, timeout, 11167 terms through n = 11167 (2026-11-26)
 * Helpers:   isqrt_seq, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"
#include "../utils/isqrt_seq.h"

static const int A380452_P[] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97,101,103,107,109,113};
static int A380452_e[30];

static int A380452_gcd(int x, int y) { while (y) { int t = x % y; x = y; y = t; } return x; }

/* cur = r built from primes 0..idx-1; r ranges up to S = isqrt(limit) */
static void A380452_dfs(int idx, seq_t cur, seq_t S, seq_t limit,
                        seq_t *out, size_t *cnt, int fill)
{
    if (idx >= 2) {
        int g = 0, ok = 0, i;
        for (i = 0; i < idx; i++) g = A380452_gcd(g, A380452_e[i]);
        if (g == 1) {
            for (i = 1; i < idx; i++) if (A380452_e[i] > A380452_e[i-1]) { ok = 1; break; }
            if (ok) {
                seq_t v = cur;
                while (v <= limit / cur) {
                    v = v * cur;
                    if (fill) out[*cnt] = v;
                    (*cnt)++;
                }
            }
        }
    }
    if (idx >= 30) return;
    {
        seq_t p = (seq_t)A380452_P[idx];
        seq_t v = cur;
        int e = 0;
        while (v <= S / p) {
            v = v * p;
            e++;
            A380452_e[idx] = e;
            A380452_dfs(idx + 1, v, S, limit, out, cnt, fill);
        }
    }
}

static void A380452_sift(seq_t *arr, size_t start, size_t n)
{
    size_t root = start;
    while (2 * root + 1 < n) {
        size_t c = 2 * root + 1;
        if (c + 1 < n && arr[c] < arr[c+1]) c++;
        if (arr[root] < arr[c]) {
            seq_t t = arr[root]; arr[root] = arr[c]; arr[c] = t;
            root = c;
        } else return;
    }
}

seq_t a(idx_t n)
{
    seq_t limit = 1024;
    seq_t S;
    size_t cnt = 0;
    int at_max = 0;
    for (;;) {
        S = isqrt_seq(limit);
        cnt = 0;
        A380452_dfs(0, (seq_t)1, S, limit, (seq_t *)0, &cnt, 0);
        if (cnt >= (size_t)n) break;
        if (at_max) return 0;
        {
            seq_t nl = limit * 4;
            if (nl / 4 != limit || nl < limit) {
                nl = (seq_t)0 - 1;   /* only reachable for fixed-width seq_t */
                at_max = 1;
            }
            limit = nl;
        }
    }
    seq_t *arr = mem_new(seq_t, cnt);
    size_t c2 = 0;
    A380452_dfs(0, (seq_t)1, S, limit, arr, &c2, 1);
    size_t i;
    for (i = cnt / 2; i-- > 0;) A380452_sift(arr, i, cnt);
    for (i = cnt; i-- > 1;) {
        seq_t t = arr[0]; arr[0] = arr[i]; arr[i] = t;
        A380452_sift(arr, 0, i);
    }
    seq_t r = arr[n - 1];
    mem_free(arr);
    return r;
}
