/*
 * A110612  a(n) is least number k such that k/P > P^n, with n and P (=P(k))
 *          as in A051283.
 * https://oeis.org/A110612
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = least k with k > P^(n+1), P = largest prime power
 *            dividing k (k/P > P^n); found by search over P and DFS over
 *            smooth cofactors
 * Range:     u8 n <= 1, u16 n <= 3, u32 n <= 5, u64 n <= 5, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 5 terms through n = 5 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

#define A110612_MAXP 3000

static seq_t A110612_L, A110612_mb;
static seq_t A110612_rem[A110612_MAXP];
static long long A110612_q[A110612_MAXP];
static seq_t A110612_pp[A110612_MAXP];
static bool A110612_found;

static void A110612_dfs(int i, seq_t cur)
{
    if (i < 0) {
        if (cur > A110612_L && cur < A110612_mb) {
            A110612_mb = cur;
            A110612_found = true;
        }
        return;
    }
    if (!(cur < A110612_mb)) return;
    if (!(A110612_rem[i] > A110612_L / cur)) return;
    seq_t pw = A110612_pp[i];
    seq_t q = (seq_t)A110612_q[i];
    for (;;) {
        seq_t lim = (A110612_mb - 1) / cur;
        if (!(pw > lim)) A110612_dfs(i - 1, cur * pw);
        if (pw == 1) break;
        pw = pw / q;
    }
}

static bool A110612_primepower(long long x, long long *p0)
{
    long long p = 0;
    for (long long d = 2; d * d <= x; d++) {
        if (x % d == 0) { p = d; break; }
    }
    if (p == 0) { *p0 = x; return true; }
    long long t = x;
    while (t % p == 0) t /= p;
    *p0 = p;
    return t == 1;
}

static bool A110612_isprime(long long x)
{
    if (x < 2) return false;
    for (long long d = 2; d * d <= x; d++)
        if (x % d == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    bool have = false;
    seq_t best = 0;
    for (long long P = 2; P < A110612_MAXP * 6; P++) {
        long long p0;
        if (!A110612_primepower(P, &p0)) continue;
        /* P^n with overflow guard once best is known */
        seq_t Pn = 1;
        bool over = false;
        for (idx_t j = 0; j < n; j++) {
            if (have && Pn > (best - 1) / (seq_t)P) { over = true; break; }
            Pn = Pn * (seq_t)P;
        }
        if (have) {
            if (over || Pn > (best - 1) / (seq_t)P) break;
        }
        /* build primes < P excluding p0 */
        int cnt = 0;
        seq_t L = Pn;
        seq_t cap = 4 * L + 1;
        for (long long q = 2; q < P; q++) {
            if (q == p0 || !A110612_isprime(q)) continue;
            if (cnt >= A110612_MAXP) break;
            long long pw = q;
            while (pw * q < P) pw *= q;
            A110612_q[cnt] = q;
            A110612_pp[cnt] = (seq_t)pw;
            seq_t r = (cnt > 0) ? A110612_rem[cnt - 1] : (seq_t)1;
            if (r > cap / (seq_t)pw) r = cap;
            else r = r * (seq_t)pw;
            A110612_rem[cnt] = r;
            cnt++;
        }
        if (cnt == 0) continue;
        A110612_L = L;
        A110612_mb = cap;
        if (have) {
            seq_t b2 = (best - 1) / (seq_t)P + 1;
            if (b2 < A110612_mb) A110612_mb = b2;
        }
        A110612_found = false;
        A110612_dfs(cnt - 1, (seq_t)1);
        if (A110612_found) {
            seq_t k = A110612_mb * (seq_t)P;
            if (!have || k < best) { best = k; have = true; }
        }
    }
    return best;
}
