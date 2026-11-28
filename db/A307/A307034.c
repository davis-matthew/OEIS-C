/*
 * A307034  a(n) is the smallest integer k of the form k = x*(x + a(n-1)),
 *          such that A324920(k) = n, for some positive integer x, with a(0) =
 *          0.
 * https://oeis.org/A307034
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 0; a(n) = min { k = x*(x + a(n-1)) : x >= 1, A324920(k) =
 *            n }, computed by searching x = 1, 2, ... and iterating the
 *            splitting map k -> k/d - d (d = largest divisor of k with d <=
 *            sqrt(k)) until 0
 * Range:     u8 n <= 9, u16 n <= 12, u32 n <= 18, u64 n <= 25, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 27 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

typedef unsigned __int128 A307034_u128;

static A307034_u128 A307034_mulmod(A307034_u128 a, A307034_u128 b, A307034_u128 m)
{
    if ((m >> 64) == 0)
        return (a * b) % m;
    if ((m >> 100) == 0) {
        A307034_u128 r = 0;
        for (int i = 7; i >= 0; i--) {
            r = (r << 16) % m;
            r = (r + a * ((b >> (16 * i)) & 0xffff)) % m;
        }
        return r;
    }
    {
        A307034_u128 r = 0;
        a %= m;
        while (b) {
            if (b & 1) { r += a; if (r >= m || r < a) r -= m; }
            b >>= 1;
            if (b) { A307034_u128 t = a; a += a; if (a >= m || a < t) a -= m; }
        }
        return r;
    }
}

static A307034_u128 A307034_powmod(A307034_u128 b, A307034_u128 e, A307034_u128 m)
{
    A307034_u128 r = 1;
    b %= m;
    while (e) {
        if (e & 1) r = A307034_mulmod(r, b, m);
        b = A307034_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

static A307034_u128 A307034_gcd(A307034_u128 a, A307034_u128 b)
{
    while (b) { A307034_u128 t = a % b; a = b; b = t; }
    return a;
}

static bool A307034_isprime(A307034_u128 n)
{
    static const unsigned bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    if (n < 2) return false;
    for (int i = 0; i < 12; i++) {
        if (n == bases[i]) return true;
        if (n % bases[i] == 0) return false;
    }
    A307034_u128 d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int i = 0; i < 12; i++) {
        A307034_u128 x = A307034_powmod(bases[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; r++) {
            x = A307034_mulmod(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

static A307034_u128 A307034_rho(A307034_u128 n)
{
    if ((n & 1) == 0) return 2;
    for (unsigned c = 1;; c++) {
        A307034_u128 y = 2, x = 2, ys = 2, g = 1, q = 1;
        unsigned long long r = 1, k;
        const unsigned long long M = 128;
        do {
            x = y;
            for (unsigned long long i = 0; i < r; i++)
                y = (A307034_mulmod(y, y, n) + c) % n;
            k = 0;
            do {
                ys = y;
                unsigned long long lim = (M < r - k) ? M : r - k;
                for (unsigned long long i = 0; i < lim; i++) {
                    y = (A307034_mulmod(y, y, n) + c) % n;
                    A307034_u128 diff = x > y ? x - y : y - x;
                    q = A307034_mulmod(q, diff, n);
                }
                g = A307034_gcd(q, n);
                k += M;
            } while (k < r && g == 1);
            r *= 2;
        } while (g == 1);
        if (g == n) {
            do {
                ys = (A307034_mulmod(ys, ys, n) + c) % n;
                A307034_u128 diff = x > ys ? x - ys : ys - x;
                g = A307034_gcd(diff, n);
            } while (g == 1);
        }
        if (g != n && g != 0) return g;
    }
}

static void A307034_factor_rec(A307034_u128 n, A307034_u128 *pr, int *cnt)
{
    if (n <= 1) return;
    if (A307034_isprime(n)) { pr[(*cnt)++] = n; return; }
    A307034_u128 d = A307034_rho(n);
    A307034_factor_rec(d, pr, cnt);
    A307034_factor_rec(n / d, pr, cnt);
}

static A307034_u128 A307034_best, A307034_lim;

static void A307034_dfs(const A307034_u128 *p, const int *e, int np, int i, A307034_u128 cur)
{
    if (i == np) {
        if (cur > A307034_best) A307034_best = cur;
        return;
    }
    A307034_u128 c = cur;
    for (int j = 0; j <= e[i]; j++) {
        A307034_dfs(p, e, np, i + 1, c);
        if (j < e[i]) {
            if (c > A307034_lim / p[i]) break;
            c *= p[i];
        }
    }
}

static A307034_u128 A307034_isqrt(A307034_u128 v)
{
    if (v < 2) return v;
    int bits = 0;
    { A307034_u128 t = v; while (t) { bits++; t >>= 1; } }
    A307034_u128 x = (A307034_u128)1 << ((bits + 1) / 2);
    for (;;) {
        A307034_u128 y = (x + v / x) >> 1;
        if (y >= x) break;
        x = y;
    }
    while (x * x > v) x--;
    while ((x + 1) * (x + 1) <= v) x++;
    return x;
}

static A307034_u128 A307034_split(A307034_u128 k)
{
    A307034_u128 pr[160];
    int cnt = 0;
    A307034_u128 n = k;
    for (unsigned p = 2; p < 1000; p += (p == 2 ? 1 : 2)) {
        if ((n >> 64) == 0) {
            uint64_t m = (uint64_t)n;
            if ((uint64_t)p * p > m) break;
            while (m % p == 0) { pr[cnt++] = p; m /= p; }
            n = m;
        } else {
            while (n % p == 0) { pr[cnt++] = p; n /= p; }
        }
    }
    if (n > 1) {
        if ((n >> 64) == 0 && (uint64_t)n < 1000000ULL) pr[cnt++] = n;
        else A307034_factor_rec(n, pr, &cnt);
    }
    for (int i = 1; i < cnt; i++) {
        A307034_u128 v = pr[i];
        int j = i - 1;
        while (j >= 0 && pr[j] > v) { pr[j + 1] = pr[j]; j--; }
        pr[j + 1] = v;
    }
    A307034_u128 p[160];
    int e[160];
    int np = 0;
    for (int i = 0; i < cnt; i++) {
        if (np > 0 && p[np - 1] == pr[i]) e[np - 1]++;
        else { p[np] = pr[i]; e[np] = 1; np++; }
    }
    A307034_lim = A307034_isqrt(k);
    A307034_best = 1;
    A307034_dfs(p, e, np, 0, 1);
    A307034_u128 d = A307034_best;
    return k / d - d;
}

/* number of splitting iterations to reach 0, stopping once it exceeds cap */
static unsigned A307034_count(A307034_u128 k, unsigned cap)
{
    unsigned c = 0;
    while (k > 0) {
        k = A307034_split(k);
        c++;
        if (c > cap) return c;
    }
    return c;
}

static A307034_u128 A307034_memo[128];
static bool A307034_known[128];

static A307034_u128 A307034_calc(unsigned n)
{
    if (n == 0) return 0;
    if (n < 128 && A307034_known[n]) return A307034_memo[n];
    A307034_u128 m = A307034_calc(n - 1);
    A307034_u128 res = 0;
    for (A307034_u128 x = 1;; x++) {
        A307034_u128 k = x * (x + m);
        if (A307034_count(k, n) == n) { res = k; break; }
    }
    if (n < 128) {
        A307034_memo[n] = res;
        A307034_known[n] = true;
    }
    return res;
}

seq_t a(idx_t n)
{
    A307034_u128 v = A307034_calc((unsigned)n);
    uint64_t hi = (uint64_t)(v >> 64);
    uint64_t lo = (uint64_t)v;
    seq_t r = 0;
    if (hi) {
        r = (seq_t)hi;
        for (int i = 0; i < 4; i++) r = r * (uint32_t)65536u;
    }
    r += (seq_t)lo;
    return r;
}
