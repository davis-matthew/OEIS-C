/*
 * A020638  Least inverse of A001390, or 0 if no inverse exists.
 * https://oeis.org/A020638
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = least prime p such that A001390 at p is n (the
 *            least generator of the quadratic residues mod p is n); a(1) = 2;
 *            a(n) = 0 when n = b^k with k >= 3, since then a smaller
 *            generator b or b^2 always exists. Primes come from a segmented
 *            sieve
 * Range:     u8 n <= 9, u16 n <= 23, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 44 (2026-11-21)
 * Helpers:   powmod_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/powmod_u64.h"

static uint32_t *a20638_bp = NULL;
static uint64_t a20638_bpn = 0;
static uint64_t a20638_bl = 0;

static void a20638_base(uint64_t lim) {
    char *c = (char *)calloc(lim + 1, 1);
    uint64_t i, j, k = 0;
    for (i = 2; i * i <= lim; i++)
        if (!c[i])
            for (j = i * i; j <= lim; j += i) c[j] = 1;
    for (i = 2; i <= lim; i++) if (!c[i]) k++;
    free(a20638_bp);
    a20638_bp = (uint32_t *)malloc((k + 1) * sizeof(uint32_t));
    k = 0;
    for (i = 2; i <= lim; i++) if (!c[i]) a20638_bp[k++] = (uint32_t)i;
    a20638_bpn = k;
    a20638_bl = lim;
    free(c);
}

/* is x a generator of the QR group mod p (order q), given prime factors f of q */
static bool a20638_gen(uint64_t x, uint64_t p, uint64_t q, const uint64_t *f, int nf) {
    int i;
    if (powmod_u64(x, q, p) != 1) return false;
    for (i = 0; i < nf; i++)
        if (powmod_u64(x, q / f[i], p) == 1) return false;
    return true;
}

seq_t a(idx_t n) {
    uint64_t m = (uint64_t)n;
    uint64_t b, x, lo, S = (uint64_t)1 << 18;
    unsigned __int128 t;
    char *seg;
    if (m == 1) return (seq_t)2;
    /* m = b^k with k >= 3 -> no inverse */
    for (b = 2; (unsigned __int128)b * b * b <= m; b++) {
        t = (unsigned __int128)b * b * b;
        while (t < m) t *= b;
        if (t == m) return (seq_t)0;
    }
    seg = (char *)malloc(S);
    lo = 4;
    for (;;) {
        uint64_t hi = lo + S, i, k;
        while (a20638_bl * a20638_bl < hi)
            a20638_base(a20638_bl ? a20638_bl * 2 : 2048);
        for (i = 0; i < S; i++) seg[i] = 0;
        for (k = 0; k < a20638_bpn; k++) {
            uint64_t r = a20638_bp[k], s;
            if (r * r >= hi) break;
            s = ((lo + r - 1) / r) * r;
            if (s < r * r) s = r * r;
            for (; s < hi; s += r) seg[s - lo] = 1;
        }
        for (i = 0; i < S; i++) {
            uint64_t p, q, tt, f[24], y;
            int nf = 0;
            bool ok;
            if (seg[i]) continue;
            p = lo + i;
            if (p <= m) continue;
            q = (p - 1) / 2;
            if (powmod_u64(m, q, p) != 1) continue;
            tt = q;
            for (y = 2; y * y <= tt; y++) {
                if (tt % y == 0) {
                    f[nf++] = y;
                    while (tt % y == 0) tt /= y;
                }
            }
            if (tt > 1) f[nf++] = tt;
            if (!a20638_gen(m, p, q, f, nf)) continue;
            ok = true;
            for (x = 2; x < m; x++) {
                if (a20638_gen(x, p, q, f, nf)) { ok = false; break; }
            }
            if (ok) { free(seg); return (seq_t)p; }
        }
        lo = hi;
    }
}
