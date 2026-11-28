/*
 * A274283  Numbers that are a product of distinct numbers in A022095.
 * https://oeis.org/A274283
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th smallest number that is a product of distinct terms
 *            of A022095 (1,5,6,11,17,...); computed by DFS over subsets with
 *            a doubling limit and a bitmap
 * Range:     u8 n <= 19, u16 n <= 196, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static long long A274283_terms[128];
static int A274283_nt;
static long long A274283_lim;
static unsigned char *A274283_mark;

static void A274283_dfs(long long p, int start)
{
    for (int j = start; j < A274283_nt; ++j) {
        long long f = A274283_terms[j];
        if (f > A274283_lim / p) break;
        long long q = p * f;
        A274283_mark[q] = 1;
        A274283_dfs(q, j + 1);
    }
}

seq_t a(idx_t n)
{
    long long L = 64;
    for (;;) {
        A274283_lim = L;
        /* terms of A022095 greater than 1 */
        A274283_nt = 0;
        long long x = 1, y = 5;
        while (y <= L && A274283_nt < 120) {
            A274283_terms[A274283_nt++] = y;
            long long z = x + y;
            x = y;
            y = z;
        }
        A274283_mark = mem_new(unsigned char, (size_t)(L + 1));
        A274283_mark[1] = 1;
        A274283_dfs(1, 0);
        idx_t cnt = 0;
        long long res = 0;
        bool found = false;
        for (long long v = 1; v <= L; ++v) {
            if (A274283_mark[v]) {
                ++cnt;
                if (cnt == n) { res = v; found = true; break; }
            }
        }
        mem_free(A274283_mark);
        if (found) return (seq_t)res;
        L *= 2;
    }
}
