/*
 * A061773  Triangle in which n-th row lists Matula-Goebel numbers for all
 *          rooted trees with n nodes.
 * https://oeis.org/A061773
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf, nice, easy
 * Formula:   rows are built recursively. Row 1 = {1}. Row n holds every
 *            Product p(f(T_i)) over multisets of rooted trees T_i whose node
 *            counts add up to n-1, where p(k) is the k-th prime. Each row is
 *            sorted ascending, and the rows are read in order
 * Range:     u8 n <= 83, u16 n <= 1198, u32 n <= 7813, u64 n <= 7813,
 *            u128 n <= 7813, big any n
 * Validated: full, pass, 7813 terms through n = 7813 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>

static uint64_t *T061773_row[64];
static size_t T061773_cnt[64];
static int T061773_rows = 0;

static uint32_t *T061773_pr = 0;
static size_t T061773_prc = 0;

static uint64_t *T061773_buf = 0;
static size_t T061773_bc = 0, T061773_bcap = 0;

static void t061773_ensure_primes(uint64_t K)
{
    uint64_t bound, half, i, j;
    unsigned char *comp;
    size_t cap, c;
    if (T061773_prc >= K) return;
    if (K < 6) bound = 15;
    else {
        double k = (double)K;
        bound = (uint64_t)(k * (log(k) + log(log(k)))) + 10;
    }
    half = bound / 2 + 1;
    comp = (unsigned char *)calloc((size_t)half + 1, 1);
    cap = (size_t)K + 16;
    if (T061773_pr) free(T061773_pr);
    T061773_pr = (uint32_t *)malloc(cap * sizeof(uint32_t));
    c = 0;
    T061773_pr[c++] = 2;
    for (i = 3; i <= bound && c < cap; i += 2) {
        if (!comp[i / 2]) {
            T061773_pr[c++] = (uint32_t)i;
            if (i * i <= bound)
                for (j = i * i; j <= bound; j += 2 * i) comp[j / 2] = 1;
        }
    }
    free(comp);
    T061773_prc = c;
}

static void t061773_push(uint64_t v)
{
    if (T061773_bc == T061773_bcap) {
        T061773_bcap = T061773_bcap ? T061773_bcap * 2 : 1024;
        T061773_buf = (uint64_t *)realloc(T061773_buf, T061773_bcap * sizeof(uint64_t));
    }
    T061773_buf[T061773_bc++] = v;
}

static void t061773_gen(int rem, int minS, size_t minI, uint64_t prod)
{
    int s;
    size_t i;
    if (rem == 0) { t061773_push(prod); return; }
    for (s = minS; s <= rem; s++) {
        for (i = (s == minS ? minI : 0); i < T061773_cnt[s]; i++) {
            uint64_t lab = T061773_row[s][i];
            uint64_t p = T061773_pr[lab - 1];
            t061773_gen(rem - s, s, i, prod * p);
        }
    }
}

static int t061773_cmp(const void *x, const void *y)
{
    uint64_t u = *(const uint64_t *)x, v = *(const uint64_t *)y;
    return (u > v) - (u < v);
}

static void t061773_build(int r)
{
    if (r == 1) {
        T061773_row[1] = (uint64_t *)malloc(sizeof(uint64_t));
        T061773_row[1][0] = 1;
        T061773_cnt[1] = 1;
    } else {
        uint64_t mx = 1;
        int s;
        for (s = 1; s < r; s++) {
            uint64_t v = T061773_row[s][T061773_cnt[s] - 1];
            if (v > mx) mx = v;
        }
        t061773_ensure_primes(mx);
        T061773_bc = 0;
        t061773_gen(r - 1, 1, 0, 1);
        qsort(T061773_buf, T061773_bc, sizeof(uint64_t), t061773_cmp);
        T061773_row[r] = (uint64_t *)malloc(T061773_bc * sizeof(uint64_t));
        {
            size_t i;
            for (i = 0; i < T061773_bc; i++) T061773_row[r][i] = T061773_buf[i];
        }
        T061773_cnt[r] = T061773_bc;
    }
    T061773_rows = r;
}

seq_t a(idx_t n)
{
    uint64_t k = (uint64_t)n;
    int r;
    for (r = 1; r < 63; r++) {
        while (T061773_rows < r) t061773_build(T061773_rows + 1);
        if (k <= T061773_cnt[r]) return (seq_t)T061773_row[r][k - 1];
        k -= T061773_cnt[r];
    }
    return (seq_t)0;
}
