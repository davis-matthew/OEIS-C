/*
 * A077615  a(n) is least k such that A077614(k)=n or 0 if there is none.
 * https://oeis.org/A077615
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = least k such that A077614(k) = n, or 0 if none. Computed
 *            by a doubling search: for each m, the N with #{j<=N: gcd(j,m)=1}
 *            = m form an interval found by binary search
 *            (inclusion-exclusion); a difference array counts A077614(N)
 * Range:     u8 n <= 4, u16 n <= 14, u32 n <= 17, u64 n <= 17, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 17 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

static uint32_t *g_cnt = NULL;
static uint64_t g_L = 0;

static uint64_t gcd_loc(uint64_t a, uint64_t b) {
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static void rebuild(uint64_t L) {
    if (g_cnt) free(g_cnt);
    uint32_t *spf = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    int32_t *diff = (int32_t *)calloc((size_t)L + 2, sizeof(int32_t));
    for (uint64_t i = 2; i <= L; i++) {
        if (spf[i] == 0) {
            for (uint64_t j = i; j <= L; j += i) if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    for (uint64_t m = 1; m <= L; m++) {
        uint64_t primes[16];
        int pc = 0;
        uint64_t t = m, phi = m;
        while (t > 1) {
            uint64_t p = spf[t];
            primes[pc++] = p;
            phi = phi / p * (p - 1);
            while (t % p == 0) t /= p;
        }
        uint64_t dv[128];
        int sg[128];
        int nd = 1;
        dv[0] = 1; sg[0] = 1;
        for (int i = 0; i < pc; i++) {
            int cur = nd;
            for (int j = 0; j < cur; j++) {
                dv[nd] = dv[j] * primes[i];
                sg[nd] = -sg[j];
                nd++;
            }
        }
        uint64_t q = (m - 1) / phi;
        uint64_t lo = 1, hi = (q + 1) * m;
        while (lo < hi) {
            uint64_t mid = lo + (hi - lo) / 2;
            long long f = 0;
            for (int i = 0; i < nd; i++) f += (long long)sg[i] * (long long)(mid / dv[i]);
            if (f >= (long long)m) hi = mid; else lo = mid + 1;
        }
        uint64_t N = lo;
        if (N > L) continue;
        uint64_t e = N + 1;
        while (gcd_loc(e, m) != 1) e++;
        uint64_t end = e - 1;
        if (end > L) end = L;
        diff[N]++;
        diff[end + 1]--;
    }
    uint32_t *cnt = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    int32_t run = 0;
    for (uint64_t i = 1; i <= L; i++) {
        run += diff[i];
        cnt[i] = (uint32_t)run;
    }
    free(spf);
    free(diff);
    g_cnt = cnt;
    g_L = L;
}

seq_t a(idx_t n) {
    const uint64_t CAP = (uint64_t)1 << 25;
    if (g_L == 0) rebuild(1 << 12);
    for (;;) {
        for (uint64_t i = 1; i <= g_L; i++) {
            if ((uint64_t)g_cnt[i] == (uint64_t)n) return (seq_t)i;
        }
        if (g_L >= CAP) return (seq_t)0;
        rebuild(g_L * 2);
    }
}
