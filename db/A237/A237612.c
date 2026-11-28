/*
 * A237612  Least positive integer k such that A000720(k*n) is a square, or 0
 *          if such a number k does not exist.
 * https://oeis.org/A237612
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k>0 with A000720(k*n) a perfect square, else 0;
 *            found by a search over k using an incremental segmented prime
 *            sieve
 * Range:     u8 n <= 65, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

static uint32_t *A237612_bp = NULL;
static size_t A237612_bpn = 0;
static uint64_t A237612_blim = 0;

static void A237612_ensure_base(uint64_t hi) {
    if (A237612_bp && A237612_blim * A237612_blim >= hi) return;
    uint64_t lim = (uint64_t)sqrt((double)hi) * 2 + 100;
    char *s = (char *)malloc(lim + 1);
    if (!s) return;
    memset(s, 1, lim + 1);
    s[0] = s[1] = 0;
    for (uint64_t i = 2; i * i <= lim; i++)
        if (s[i]) for (uint64_t j = i * i; j <= lim; j += i) s[j] = 0;
    size_t cnt = 0;
    for (uint64_t i = 2; i <= lim; i++) if (s[i]) cnt++;
    uint32_t *p = (uint32_t *)malloc(cnt * sizeof(uint32_t) + 4);
    if (!p) { free(s); return; }
    size_t m = 0;
    for (uint64_t i = 2; i <= lim; i++) if (s[i]) p[m++] = (uint32_t)i;
    free(s);
    if (A237612_bp) free(A237612_bp);
    A237612_bp = p; A237612_bpn = cnt; A237612_blim = lim;
}

static int A237612_is_sq(uint64_t c) {
    uint64_t r = (uint64_t)sqrt((double)c);
    while (r * r > c) r--;
    while ((r + 1) * (r + 1) <= c) r++;
    return r * r == c;
}

#define A237612_SEG (1u << 18)

seq_t a(idx_t n) {
    static char seg[A237612_SEG];
    uint64_t N = (uint64_t)n;
    uint64_t cap = 30 * N + 100;
    uint64_t lo = 2, c = 0, k = 1, target = N;
    while (1) {
        while (lo <= target) {
            uint64_t hi = lo + A237612_SEG;
            if (hi > target + 1) hi = target + 1;
            A237612_ensure_base(hi);
            size_t len = (size_t)(hi - lo);
            memset(seg, 1, len);
            for (size_t i = 0; i < A237612_bpn; i++) {
                uint64_t p = A237612_bp[i];
                if (p * p >= hi) break;
                uint64_t st = ((lo + p - 1) / p) * p;
                if (st < p * p) st = p * p;
                for (uint64_t j = st; j < hi; j += p) seg[j - lo] = 0;
            }
            for (size_t i = 0; i < len; i++) c += (uint64_t)seg[i];
            lo = hi;
        }
        if (A237612_is_sq(c)) return (seq_t)k;
        k++;
        if (k > cap) return 0;
        target += N;
    }
}
