/*
 * A343136  Positions of records in A188171.
 * https://oeis.org/A343136
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search, not a closed form. For k = 1, 2, 3, ..., find the
 *            smallest odd m with A188171(m) >= k. Each distinct minimum is a
 *            record position. The search is a DFS over odd prime
 *            factorizations. Within a residue class mod 8, smaller primes get
 *            exponents at least as large as larger primes
 * Range:     u8 n <= 3, u16 n <= 9, u32 n <= 31, u64 n <= 33, u128 n <= 33,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 33 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static int A343136_P[64];
static int A343136_np = 0;
static seq_t A343136_B, A343136_best, A343136_max;
static bool A343136_found;
static unsigned long long A343136_k;
static seq_t *A343136_terms = 0;
static int A343136_nt = 0;
static unsigned long long A343136_nextk = 1;

static int A343136_cls(int p) { return (p % 8) / 2; }

static void A343136_init(void)
{
    if (A343136_np) return;
    int lim = 4000;
    static bool comp[4001];
    int cc[4] = {0, 0, 0, 0};
    for (int i = 2; i <= lim; i++) {
        if (comp[i]) continue;
        for (int j = 2 * i; j <= lim; j += i) comp[j] = true;
        if (i == 2) continue;
        int c = A343136_cls(i);
        if (cc[c] < 14) { cc[c]++; A343136_P[A343136_np++] = i; }
    }
    /* largest safe power of two in seq_t (capped at 2^200 for big ints) */
    seq_t m = 1;
    for (int i = 0; i < 200; i++) {
        seq_t t = m * (seq_t)2;
        if (t <= m) break;
        m = t;
    }
    A343136_max = m;
}

static void A343136_dfs(int i, seq_t cur, const unsigned long long *cnt, const int *cap)
{
    if (cnt[5] >= A343136_k) {
        A343136_found = true;
        A343136_best = cur;
        A343136_B = cur - 1;
        return;
    }
    if (i >= A343136_np) return;
    int p = A343136_P[i];
    if (cur > A343136_B / (seq_t)p) return;
    int c = A343136_cls(p);
    int pm = p % 8;
    {
        int nc[4];
        for (int t = 0; t < 4; t++) nc[t] = cap[t];
        nc[c] = 0;
        A343136_dfs(i + 1, cur, cnt, nc);
    }
    unsigned long long acc[8];
    for (int r = 0; r < 8; r++) acc[r] = cnt[r];
    int pw = 1;
    seq_t v = cur;
    for (int e = 1; e <= cap[c]; e++) {
        if (v > A343136_B / (seq_t)p) break;
        v = v * (seq_t)p;
        pw = (pw * pm) & 7;
        unsigned long long nx[8];
        for (int r = 0; r < 8; r++) nx[r] = acc[r];
        for (int r = 0; r < 8; r++) nx[(r * pw) & 7] += cnt[r];
        for (int r = 0; r < 8; r++) acc[r] = nx[r];
        int nc[4];
        for (int t = 0; t < 4; t++) nc[t] = cap[t];
        nc[c] = e;
        A343136_dfs(i + 1, v, acc, nc);
    }
}

static seq_t A343136_search(unsigned long long k, seq_t start)
{
    A343136_k = k;
    seq_t lim = start;
    if (lim < (seq_t)16) lim = (seq_t)16;
    for (;;) {
        A343136_B = lim;
        A343136_found = false;
        A343136_best = 0;
        unsigned long long cnt[8] = {0, 1, 0, 0, 0, 0, 0, 0};
        int cap[4] = {1000, 1000, 1000, 1000};
        A343136_dfs(0, (seq_t)1, cnt, cap);
        if (A343136_found) return A343136_best;
        if (lim > A343136_max / (seq_t)2) return 0;
        lim = lim * (seq_t)2;
    }
}

seq_t a(idx_t n)
{
    A343136_init();
    if (!A343136_terms) {
        A343136_terms = mem_new(seq_t, 256);
        A343136_terms[1] = 1;
        A343136_nt = 1;
        A343136_nextk = 1;
    }
    while ((idx_t)A343136_nt < n && A343136_nt < 255) {
        seq_t prev = A343136_terms[A343136_nt];
        seq_t r = A343136_search(A343136_nextk, prev);
        if (r == 0) break;
        A343136_nextk++;
        if (r > prev) {
            A343136_nt++;
            A343136_terms[A343136_nt] = r;
        }
    }
    if ((idx_t)A343136_nt < n) return 0;
    return A343136_terms[n];
}
