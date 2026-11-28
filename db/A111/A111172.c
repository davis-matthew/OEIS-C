/*
 * A111172  Position of first occurrence of n in A039819.
 * https://oeis.org/A111172
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = #{k <= K : tau(k) | k}, where K = least k with tau(k) = n
 *            and n | k (found by a small search over prime signatures); the
 *            count of refactorable numbers up to K is a prime-counting (Lucy)
 *            table plus a depth-first walk over factorizations
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 12, u64 n <= 12, u128 n <= 12,
 *            big any n
 * Validated: partial, pass, 12 terms through n = 12 (2026-11-21)
 * Helpers:   isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/isqrt_u64.h"

/* ---------- counting refactorable numbers <= X ---------- */

static uint64_t A111172_X, A111172_sq;
static int64_t *A111172_lo = NULL, *A111172_hi = NULL;
static uint64_t *A111172_pr = NULL;
static size_t A111172_np = 0;

static int64_t A111172_pi(uint64_t v)
{
    if (v <= A111172_sq) return A111172_lo[v];
    return A111172_hi[A111172_X / v];
}

static void A111172_lucy(uint64_t X)
{
    uint64_t sq = isqrt_u64(X), i, p;
    A111172_X = X;
    A111172_sq = sq;
    A111172_lo = (int64_t *)malloc((size_t)(sq + 2) * sizeof(int64_t));
    A111172_hi = (int64_t *)malloc((size_t)(sq + 2) * sizeof(int64_t));
    A111172_lo[0] = 0;
    for (i = 1; i <= sq; i++) {
        A111172_lo[i] = (int64_t)i - 1;
        A111172_hi[i] = (int64_t)(X / i) - 1;
    }
    for (p = 2; p <= sq; p++) {
        int64_t c;
        uint64_t p2, lim;
        if (A111172_lo[p] == A111172_lo[p - 1]) continue;
        c = A111172_lo[p - 1];
        p2 = p * p;
        lim = X / p2;
        if (lim > sq) lim = sq;
        for (i = 1; i <= lim; i++) {
            uint64_t d = i * p;
            if (d <= sq) A111172_hi[i] -= A111172_hi[d] - c;
            else A111172_hi[i] -= A111172_lo[X / d] - c;
        }
        for (i = sq; i >= p2; i--)
            A111172_lo[i] -= A111172_lo[i / p] - c;
    }
    A111172_np = 0;
    A111172_pr = (uint64_t *)malloc((size_t)(sq + 2) * sizeof(uint64_t));
    for (p = 2; p <= sq; p++)
        if (A111172_lo[p] != A111172_lo[p - 1]) A111172_pr[A111172_np++] = p;
}

/* count k = m * (tail) with all tail primes having index >= i, tail nonempty */
static uint64_t A111172_dfs(uint64_t m, uint64_t tm, size_t i)
{
    uint64_t res = 0;
    uint64_t lim = A111172_X / m;
    int64_t cnt = A111172_pi(lim) - (int64_t)i;
    size_t j;
    if (cnt > 0) {
        uint64_t t = 2 * tm;
        uint64_t lastp = i ? A111172_pr[i - 1] : 1;
        int base = (m % t == 0);
        if (base) res += (uint64_t)cnt;
        if (lastp < t) {
            uint64_t r = t, q;
            for (q = 2; q * q <= r; q++) {
                if (r % q == 0) {
                    while (r % q == 0) r /= q;
                    if (q > lastp && q <= lim) {
                        int ok = ((m * q) % t == 0);
                        res = res + (uint64_t)ok - (uint64_t)base;
                    }
                }
            }
            if (r > 1 && r > lastp && r <= lim) {
                int ok = ((m * r) % t == 0);
                res = res + (uint64_t)ok - (uint64_t)base;
            }
        }
    }
    for (j = i; j < A111172_np; j++) {
        uint64_t p = A111172_pr[j], pe = p, e = 1;
        if (p * p > lim) break;
        while (pe <= lim / p) {
            uint64_t k;
            res += A111172_dfs(m * pe, tm * (e + 1), j + 1);
            k = m * pe * p;
            if (k % (tm * (e + 2)) == 0) res++;
            pe *= p;
            e++;
        }
    }
    return res;
}

static uint64_t A111172_count_upto(uint64_t X)
{
    uint64_t r;
    A111172_lucy(X);
    r = 1 + A111172_dfs(1, 1, 0);
    free(A111172_lo); free(A111172_hi); free(A111172_pr);
    A111172_lo = A111172_hi = NULL; A111172_pr = NULL;
    return r;
}

/* ---------- least refactorable number with exactly n divisors ---------- */

static uint64_t A111172_cp[64];
static int A111172_need[64];
static int A111172_nc;
static unsigned __int128 A111172_best;

static bool A111172_isprime_small(uint64_t x)
{
    uint64_t d;
    if (x < 2) return false;
    for (d = 2; d * d <= x; d++) if (x % d == 0) return false;
    return true;
}

static void A111172_search(int idx, uint64_t rem, unsigned __int128 cur)
{
    uint64_t p, e;
    unsigned __int128 v;
    if (idx == A111172_nc) {
        if (rem == 1 && cur < A111172_best) A111172_best = cur;
        return;
    }
    p = A111172_cp[idx];
    if (A111172_need[idx] == 0) A111172_search(idx + 1, rem, cur);
    v = cur;
    for (e = 1; e + 1 <= rem; e++) {
        v *= p;
        if (v >= A111172_best) break;
        if ((int)e >= A111172_need[idx] && rem % (e + 1) == 0)
            A111172_search(idx + 1, rem / (e + 1), v);
    }
}

static uint64_t A111172_least(uint64_t n)
{
    uint64_t p, m = n;
    int omg = 0, freec = 0, i, j;
    while (m > 1) {
        for (p = 2; m % p; p++) ;
        m /= p; omg++;
    }
    A111172_nc = 0;
    for (p = 2; A111172_nc < 63; p++) {
        if (!A111172_isprime_small(p)) continue;
        if (n % p == 0) {
            int v = 0; uint64_t t = n;
            while (t % p == 0) { t /= p; v++; }
            A111172_cp[A111172_nc] = p; A111172_need[A111172_nc] = v; A111172_nc++;
        } else if (freec < omg) {
            A111172_cp[A111172_nc] = p; A111172_need[A111172_nc] = 0; A111172_nc++;
            freec++;
        }
        if (freec >= omg && p >= n) break;
    }
    for (i = 1; i < A111172_nc; i++)
        for (j = i; j > 0 && A111172_cp[j - 1] > A111172_cp[j]; j--) {
            uint64_t tp = A111172_cp[j]; int tn = A111172_need[j];
            A111172_cp[j] = A111172_cp[j - 1]; A111172_need[j] = A111172_need[j - 1];
            A111172_cp[j - 1] = tp; A111172_need[j - 1] = tn;
        }
    A111172_best = ~(unsigned __int128)0;
    A111172_search(0, n, 1);
    return (uint64_t)A111172_best;
}

#define A111172_CAP 1024
static uint64_t A111172_memo[A111172_CAP];

seq_t a(idx_t n)
{
    uint64_t K, r;
    if (n == 0) return 0;
    if (n < A111172_CAP && A111172_memo[(size_t)n] != 0)
        return (seq_t)A111172_memo[(size_t)n];
    if (n == 1) r = 1;
    else {
        K = A111172_least((uint64_t)n);
        r = A111172_count_upto(K);
    }
    if (n < A111172_CAP) A111172_memo[(size_t)n] = r;
    return (seq_t)r;
}
