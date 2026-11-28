/*
 * A173957  Numbers n such that x^2+y^2+prime(n)^2=3*x*y*prime(n).
 * https://oeis.org/A173957
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th index k such that prime(k) is a Markoff number
 *            (A002559). Computed by search: walk the Markoff tree up to a
 *            bound, keep the prime values (plus 2), sort them, then get
 *            prime(k) -> k with Lucy_Hedgehog prime counting
 * Range:     u8 n <= 8, u16 n <= 17, u32 n <= 23, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef unsigned __int128 a173957_u128;

static bool a173957_isprime(uint64_t n)
{
    static const uint64_t bases[12] = {2,3,5,7,11,13,17,19,23,29,31,37};
    uint64_t d, i;
    int s = 0, k;
    if (n < 2) return false;
    for (i = 0; i < 12; i++) {
        if (n == bases[i]) return true;
        if (n % bases[i] == 0) return false;
    }
    d = n - 1;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (i = 0; i < 12; i++) {
        uint64_t x = 1, b = bases[i] % n, e = d;
        while (e) {
            if (e & 1) x = (uint64_t)((a173957_u128)x * b % n);
            b = (uint64_t)((a173957_u128)b * b % n);
            e >>= 1;
        }
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (k = 1; k < s; k++) {
            x = (uint64_t)((a173957_u128)x * x % n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

static uint64_t a173957_pi(uint64_t x)
{
    uint64_t r, i, p;
    uint64_t *lo, *hi, res;
    if (x < 2) return 0;
    r = (uint64_t)0;
    {
        uint64_t lo_b = 0, hi_b = (uint64_t)1 << 32;
        while (lo_b < hi_b) {
            uint64_t m = lo_b + (hi_b - lo_b + 1) / 2;
            if ((a173957_u128)m * m <= x) lo_b = m; else hi_b = m - 1;
        }
        r = lo_b;
    }
    lo = (uint64_t *)malloc((r + 2) * sizeof(uint64_t));
    hi = (uint64_t *)malloc((r + 2) * sizeof(uint64_t));
    for (i = 1; i <= r; i++) { lo[i] = i - 1; hi[i] = x / i - 1; }
    lo[0] = 0;
    for (p = 2; p <= r; p++) {
        uint64_t pc, p2, end;
        if (lo[p] == lo[p - 1]) continue;
        pc = lo[p - 1];
        p2 = p * p;
        end = x / p2;
        if (end > r) end = r;
        for (i = 1; i <= end; i++) {
            uint64_t d = i * p;
            uint64_t v = (d <= r) ? hi[d] : lo[x / d];
            hi[i] -= v - pc;
        }
        for (i = r; i >= p2; i--)
            lo[i] -= lo[i / p] - pc;
    }
    res = hi[1];
    free(lo);
    free(hi);
    return res;
}

typedef struct { uint64_t x, y, z; } a173957_trip;

static uint64_t *a173957_pr = NULL;
static uint64_t *a173957_idx = NULL;   /* 0 = not computed yet */
static size_t a173957_cnt = 0;
static uint64_t a173957_bound = 0;
static bool a173957_maxed = false;

static int a173957_cmp(const void *a, const void *b)
{
    uint64_t x = *(const uint64_t *)a, y = *(const uint64_t *)b;
    return x < y ? -1 : (x > y ? 1 : 0);
}

static bool a173957_child(uint64_t a, uint64_t b, uint64_t z, uint64_t B, uint64_t *out)
{
    a173957_u128 c = (a173957_u128)3 * a * z;
    if (c < b) return false;
    c -= b;
    if (c > B) return false;
    *out = (uint64_t)c;
    return true;
}

static void a173957_build(uint64_t B)
{
    size_t vcap = 1024, vlen = 0, scap = 1024, slen = 0, i, k;
    uint64_t *vals = (uint64_t *)malloc(vcap * sizeof(uint64_t));
    a173957_trip *st = (a173957_trip *)malloc(scap * sizeof(a173957_trip));
    vals[vlen++] = 2;
    st[slen].x = 1; st[slen].y = 2; st[slen].z = 5; slen++;
    while (slen > 0) {
        a173957_trip t = st[--slen];
        uint64_t c;
        if (t.z <= B && a173957_isprime(t.z)) {
            if (vlen >= vcap) {
                vcap *= 2;
                vals = (uint64_t *)realloc(vals, vcap * sizeof(uint64_t));
            }
            vals[vlen++] = t.z;
        }
        if (slen + 2 >= scap) {
            scap *= 2;
            st = (a173957_trip *)realloc(st, scap * sizeof(a173957_trip));
        }
        if (a173957_child(t.x, t.y, t.z, B, &c)) {
            st[slen].x = t.x; st[slen].y = t.z; st[slen].z = c; slen++;
        }
        if (a173957_child(t.y, t.x, t.z, B, &c)) {
            st[slen].x = t.y; st[slen].y = t.z; st[slen].z = c; slen++;
        }
    }
    free(st);
    qsort(vals, vlen, sizeof(uint64_t), a173957_cmp);
    k = 0;
    for (i = 0; i < vlen; i++)
        if (k == 0 || vals[i] != vals[k - 1]) vals[k++] = vals[i];
    free(a173957_pr);
    free(a173957_idx);
    a173957_pr = vals;
    a173957_idx = (uint64_t *)calloc(k + 1, sizeof(uint64_t));
    a173957_cnt = k;
    a173957_bound = B;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (a173957_bound == 0) a173957_build(1000);
    while ((idx_t)a173957_cnt < n) {
        uint64_t nb;
        if (a173957_maxed) return (seq_t)0;
        if (a173957_bound > ((uint64_t)1 << 56)) {
            nb = ((uint64_t)1 << 62);
            a173957_maxed = true;
        } else {
            nb = a173957_bound * 256;
        }
        a173957_build(nb);
    }
    if (a173957_idx[n - 1] == 0)
        a173957_idx[n - 1] = a173957_pi(a173957_pr[n - 1]);
    return (seq_t)a173957_idx[n - 1];
}
