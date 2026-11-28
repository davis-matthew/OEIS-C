/*
 * A119397  Numbers taking exactly 21 steps to reach 15 in A086793.
 * https://oeis.org/A119397
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = n-th number x whose A086793 trajectory (x -> sum of digit
 *            sums of all divisors of x) takes exactly 21 steps to reach 15;
 *            computed by a sieve with doubling limit
 * Range:     u8 none, u16 none, u32 n <= 30, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 30 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static idx_t *A119397_list = 0;
static idx_t A119397_cnt = 0;

static idx_t A119397_ds(idx_t x) {
    idx_t s = 0;
    while (x) { s += x % 10; x /= 10; }
    return s;
}

static idx_t A119397_fslow(idx_t x) {
    idx_t sum = 0;
    for (idx_t i = 1; i <= x / i; ++i) {
        if (x % i == 0) {
            sum += A119397_ds(i);
            idx_t d = x / i;
            if (d != i) sum += A119397_ds(d);
        }
    }
    return sum;
}

static void A119397_build(idx_t N) {
    idx_t *fs = (idx_t *)calloc((size_t)N + 1, sizeof(idx_t));
    unsigned char *st = (unsigned char *)malloc((size_t)N + 1);
    idx_t cap = 4096;
    idx_t *stack = (idx_t *)malloc(cap * sizeof(idx_t));
    idx_t *res = (idx_t *)malloc(((size_t)N + 1) * sizeof(idx_t));
    idx_t cnt = 0;
    memset(st, 255, (size_t)N + 1);
    for (idx_t d = 1; d <= N; ++d) {
        idx_t s = A119397_ds(d);
        for (idx_t m = d; m <= N; m += d) fs[m] += s;
    }
    st[1] = 0;
    if (N >= 15) st[15] = 0;
    for (idx_t x = 2; x <= N; ++x) {
        if (st[x] == 255) {
            idx_t sp = 0, cur = x;
            unsigned base;
            for (;;) {
                if (cur == 1 || cur == 15) { base = 0; break; }
                if (cur <= N && st[cur] != 255) { base = st[cur]; break; }
                if (sp == cap) { cap *= 2; stack = (idx_t *)realloc(stack, cap * sizeof(idx_t)); }
                stack[sp++] = cur;
                cur = (cur <= N) ? fs[cur] : A119397_fslow(cur);
            }
            while (sp > 0) {
                idx_t v = stack[--sp];
                ++base;
                if (v <= N) st[v] = (unsigned char)(base > 254 ? 254 : base);
            }
        }
        if (st[x] == 21) res[cnt++] = x;
    }
    free(fs); free(st); free(stack);
    free(A119397_list);
    A119397_list = res;
    A119397_cnt = cnt;
}

seq_t a(idx_t n) {
    static idx_t N = 0;
    if (N == 0) { N = (idx_t)1 << 20; A119397_build(N); }
    while (n > A119397_cnt) {
        N *= 2;
        A119397_build(N);
    }
    return (seq_t)A119397_list[n - 1];
}
