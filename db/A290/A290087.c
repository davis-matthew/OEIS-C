/*
 * A290087  a(1) = 0; for n > 1, a(n) = A289626(A051953(n)).
 * https://oeis.org/A290087
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 0; for n > 1, a(n) = A289626(A051953(n)), where A289626
 *            is the restricted growth sequence transform of the isomorphism
 *            type of the multiplicative group (Z/mZ)*, computed here by a
 *            sieve that classifies groups by their sorted multiset of primary
 *            cyclic components
 * Range:     u8 n <= 791, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

static uint32_t *A290087_rgs = NULL;
static size_t A290087_cap = 0;

static void A290087_push_cyclic(uint64_t ord, const uint32_t *spf,
                                uint64_t *pool, size_t *cnt)
{
    while (ord > 1) {
        uint64_t q = spf[ord], pp = 1;
        while (ord % q == 0) { ord /= q; pp *= q; }
        pool[(*cnt)++] = pp;
    }
}

static void A290087_build(size_t N)
{
    size_t i, j, m;
    uint32_t *spf = (uint32_t *)malloc((N + 1) * sizeof(uint32_t));
    size_t *off = (size_t *)malloc((N + 2) * sizeof(size_t));
    uint64_t *pool = (uint64_t *)malloc(48 * (N + 1) * sizeof(uint64_t));
    uint32_t *rgs = (uint32_t *)malloc((N + 1) * sizeof(uint32_t));
    size_t hsize = 1, cnt = 0;
    uint32_t *hrep, *hcls;
    uint32_t next = 0;

    for (i = 0; i <= N; ++i) spf[i] = 0;
    for (i = 2; i <= N; ++i)
        if (spf[i] == 0)
            for (j = i; j <= N; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;

    for (m = 0; m <= N; ++m) {
        size_t start = cnt, x, y;
        uint64_t t = m;
        off[m] = start;
        while (t > 1) {
            uint64_t p = spf[t], q = 1;
            int e = 0;
            while (t % p == 0) { t /= p; q *= p; ++e; }
            if (p == 2) {
                if (e == 2) pool[cnt++] = 2;
                else if (e >= 3) { pool[cnt++] = 2; pool[cnt++] = q / 4; }
            } else {
                if (e > 1) pool[cnt++] = q / p;
                A290087_push_cyclic(p - 1, spf, pool, &cnt);
            }
        }
        for (x = start + 1; x < cnt; ++x) {
            uint64_t v = pool[x];
            y = x;
            while (y > start && pool[y - 1] > v) { pool[y] = pool[y - 1]; --y; }
            pool[y] = v;
        }
    }
    off[N + 1] = cnt;

    while (hsize < 2 * (N + 1)) hsize <<= 1;
    hrep = (uint32_t *)malloc(hsize * sizeof(uint32_t));
    hcls = (uint32_t *)malloc(hsize * sizeof(uint32_t));
    for (i = 0; i < hsize; ++i) hrep[i] = 0;

    rgs[0] = 0;
    for (m = 1; m <= N; ++m) {
        size_t s = off[m], len = off[m + 1] - off[m], pos, k;
        uint64_t h = 1469598103934665603ULL ^ (uint64_t)len;
        for (k = 0; k < len; ++k) {
            h ^= pool[s + k];
            h *= 1099511628211ULL;
        }
        h *= 0x9E3779B97F4A7C15ULL;
        pos = (size_t)(h >> 20) & (hsize - 1);
        for (;;) {
            if (hrep[pos] == 0) {
                hrep[pos] = (uint32_t)m;
                hcls[pos] = ++next;
                break;
            } else {
                size_t r = hrep[pos], rs = off[r], rl = off[r + 1] - off[r];
                int same = (rl == len);
                for (k = 0; same && k < len; ++k)
                    if (pool[rs + k] != pool[s + k]) same = 0;
                if (same) break;
            }
            pos = (pos + 1) & (hsize - 1);
        }
        rgs[m] = hcls[pos];
    }

    free(hrep); free(hcls);
    free(spf); free(off); free(pool);
    if (A290087_rgs) free(A290087_rgs);
    A290087_rgs = rgs;
    A290087_cap = N;
}

seq_t a(idx_t n)
{
    idx_t m, d, ph, t;
    if (n <= 1) return (seq_t)0;
    ph = n; t = n;
    for (d = 2; d * d <= t; ++d) {
        if (t % d == 0) {
            while (t % d == 0) t /= d;
            ph -= ph / d;
        }
    }
    if (t > 1) ph -= ph / t;
    m = n - ph;
    if ((size_t)m > A290087_cap) {
        size_t N = A290087_cap * 2;
        if (N < (size_t)m) N = (size_t)m;
        if (N < 1024) N = 1024;
        A290087_build(N);
    }
    return (seq_t)A290087_rgs[m];
}
