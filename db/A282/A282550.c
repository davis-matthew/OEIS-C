/*
 * A282550  Perfect powers that are the sum of two distinct proper prime
 *          powers (A246547).
 * https://oeis.org/A282550
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search, no closed form. A perfect power t <= L is a term when t
 *            = x + y, where x != y and both are proper prime powers
 *            (A246547). The search covers every way this can happen: if x and
 *            y are both u^2 with u odd, then t == 2 (mod 8), which cannot be
 *            a perfect power. So at least one summand h is p^a...
 * Range:     u8 n <= 6, u16 n <= 20, u32 n <= 38, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: full, pass, 45 terms through n = 45 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"

typedef struct { uint64_t v, p; int e; } A282550_ent;

static bool A282550_pow_le(uint64_t b, int k, uint64_t x) {
    uint64_t r = 1;
    for (int i = 0; i < k; i++) {
        if (r > x / b) return false;
        r *= b;
    }
    return true;
}

static uint64_t A282550_iroot(uint64_t x, int k) {
    if (x == 0) return 0;
    if (k == 1) return x;
    int sh = 64 / k + 1;
    uint64_t lo = 1, hi = (sh >= 33) ? ((uint64_t)1 << 33) : ((uint64_t)1 << sh);
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if (A282550_pow_le(mid, k, x)) lo = mid; else hi = mid - 1;
    }
    return lo;
}

static uint64_t A282550_powk(uint64_t r, int k) {
    uint64_t v = 1;
    for (int i = 0; i < k; i++) v *= r;
    return v;
}

static bool A282550_is_pp(uint64_t s) {
    if (s < 2) return false;
    for (int k = 1; k < 64; k++) {
        uint64_t r = A282550_iroot(s, k);
        if (r < 2) break;
        if (A282550_powk(r, k) == s && is_prime_u64(r)) return true;
    }
    return false;
}

static unsigned char A282550_q64[64], A282550_q63[63], A282550_q65[65], A282550_q11[11];
static bool A282550_qinit = false;

static bool A282550_issq(uint64_t z, uint64_t *root) {
    if (!A282550_q64[z & 63] || !A282550_q63[z % 63] ||
        !A282550_q65[z % 65] || !A282550_q11[z % 11]) return false;
    uint64_t r = A282550_iroot(z, 2);
    if (r * r == z) { *root = r; return true; }
    return false;
}

static int A282550_cmp_u64(const void *x, const void *y) {
    uint64_t u = *(const uint64_t *)x, v = *(const uint64_t *)y;
    return (u > v) - (u < v);
}

static int A282550_cmp_ent(const void *x, const void *y) {
    uint64_t u = ((const A282550_ent *)x)->v, v = ((const A282550_ent *)y)->v;
    return (u > v) - (u < v);
}

static uint64_t *A282550_res = 0;
static size_t A282550_rcnt = 0, A282550_rcap = 0;

static void A282550_push(uint64_t t) {
    if (A282550_rcnt == A282550_rcap) {
        A282550_rcap = A282550_rcap ? A282550_rcap * 2 : 1024;
        A282550_res = (uint64_t *)realloc(A282550_res, A282550_rcap * sizeof(uint64_t));
    }
    A282550_res[A282550_rcnt++] = t;
}

static uint64_t *A282550_terms = 0;
static size_t A282550_cnt = 0;

static void A282550_build(uint64_t L) {
    size_t i, j;
    if (!A282550_qinit) {
        for (i = 0; i < 64; i++) A282550_q64[(i * i) % 64] = 1;
        for (i = 0; i < 63; i++) A282550_q63[(i * i) % 63] = 1;
        for (i = 0; i < 65; i++) A282550_q65[(i * i) % 65] = 1;
        for (i = 0; i < 11; i++) A282550_q11[(i * i) % 11] = 1;
        A282550_qinit = true;
    }
    uint64_t c = A282550_iroot(L, 3);
    uint64_t sq = A282550_iroot(L, 2);
    unsigned char *comp = (unsigned char *)calloc((size_t)c + 2, 1);
    size_t ocap = 1024, no = 0;
    A282550_ent *O = (A282550_ent *)malloc(ocap * sizeof(A282550_ent));
    /* odd-exponent (>=3) prime powers */
    for (uint64_t p = 2; p <= c; p++) {
        if (comp[p]) continue;
        for (uint64_t q = p * p; q <= c; q += p) comp[q] = 1;
        uint64_t v = p * p * p;
        int e = 3;
        for (;;) {
            if (no == ocap) { ocap *= 2; O = (A282550_ent *)realloc(O, ocap * sizeof(A282550_ent)); }
            O[no].v = v; O[no].p = p; O[no].e = e; no++;
            if (v > L / (p * p)) break;
            v *= p * p; e += 2;
        }
    }
    /* powers of 4 */
    {
        uint64_t v = 4; int e = 2;
        while (v <= L) {
            if (no == ocap) { ocap *= 2; O = (A282550_ent *)realloc(O, ocap * sizeof(A282550_ent)); }
            O[no].v = v; O[no].p = 2; O[no].e = e; no++;
            if (v > L / 4) break;
            v *= 4; e += 2;
        }
    }
    qsort(O, no, sizeof(A282550_ent), A282550_cmp_ent);

    /* perfect powers m^r <= L with r an odd prime */
    static const int oddpr[] = {3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61};
    size_t tcap = 1024, nt = 0;
    uint64_t *T = (uint64_t *)malloc(tcap * sizeof(uint64_t));
    for (i = 0; i < sizeof(oddpr) / sizeof(oddpr[0]); i++) {
        int r = oddpr[i];
        for (uint64_t m = 2; A282550_pow_le(m, r, L); m++) {
            if (nt == tcap) { tcap *= 2; T = (uint64_t *)realloc(T, tcap * sizeof(uint64_t)); }
            T[nt++] = A282550_powk(m, r);
        }
    }
    qsort(T, nt, sizeof(uint64_t), A282550_cmp_u64);
    {
        size_t u = 0;
        for (i = 0; i < nt; i++) if (u == 0 || T[u - 1] != T[i]) T[u++] = T[i];
        nt = u;
    }

    A282550_rcnt = 0;
    /* square terms: m^2 - s^2 = h, h = d*e */
    for (i = 0; i < no; i++) {
        uint64_t v = O[i].v, p = O[i].p, d = 1;
        int e = O[i].e;
        for (int k = 0; 2 * k < e; k++, d *= p) {
            uint64_t ee = v / d;
            if ((ee - d) & 1) continue;
            uint64_t s = (ee - d) / 2, m = (ee + d) / 2;
            if (s < 2 || m > sq) continue;
            if (s * s == v) continue;
            if (A282550_is_pp(s)) A282550_push(m * m);
        }
    }
    /* odd-exponent perfect powers: t - h = s^2 */
    for (i = 0; i < nt; i++) {
        uint64_t t = T[i], s;
        for (j = 0; j < no && O[j].v < t; j++) {
            uint64_t z = t - O[j].v;
            if (A282550_issq(z, &s) && s >= 2 && z != O[j].v && A282550_is_pp(s)) {
                A282550_push(t);
                break;
            }
        }
    }
    /* both summands from O */
    for (i = 0; i < no; i++) {
        for (j = i + 1; j < no; j++) {
            uint64_t t = O[i].v + O[j].v, s;
            if (t > L) break;
            bool pw = A282550_issq(t, &s);
            if (!pw) {
                size_t lo = 0, hi = nt;
                while (lo < hi) {
                    size_t mid = lo + (hi - lo) / 2;
                    if (T[mid] < t) lo = mid + 1; else hi = mid;
                }
                pw = (lo < nt && T[lo] == t);
            }
            if (pw) A282550_push(t);
        }
    }

    qsort(A282550_res, A282550_rcnt, sizeof(uint64_t), A282550_cmp_u64);
    free(A282550_terms);
    A282550_terms = (uint64_t *)malloc((A282550_rcnt + 1) * sizeof(uint64_t));
    A282550_cnt = 0;
    for (i = 0; i < A282550_rcnt; i++) {
        uint64_t t = A282550_res[i];
        if (t > L) continue;
        if (A282550_cnt == 0 || A282550_terms[A282550_cnt - 1] != t)
            A282550_terms[A282550_cnt++] = t;
    }
    free(comp); free(O); free(T);
}

seq_t a(idx_t n) {
    static uint64_t limit = 0;
    if (n < 1) return (seq_t)0;
    while (A282550_cnt < (size_t)n) {
        if (limit == 0) limit = (uint64_t)1 << 24;
        else if (limit >= ((uint64_t)1 << 60)) return (seq_t)0;
        else limit *= 4;
        A282550_build(limit);
    }
    return (seq_t)A282550_terms[(size_t)(n - 1)];
}
