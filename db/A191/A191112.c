/*
 * A191112  First occurrence of the n-th odd prime in A190911.
 * https://oeis.org/A191112
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1; for n >= 2, a(n) = least x > 0 such that every prime q
 *            < p divides x*(x+3) and p does not, where p = prime(n+1) is the
 *            n-th odd prime. Found by a pruned CRT search over the choices x
 *            == 0 or -3 (mod q) for each q
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 12, u64 n <= 19, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

typedef unsigned __int128 A191112_u128;

static int A191112_qs[128];
static int A191112_cnt;
static int A191112_p;
static A191112_u128 A191112_best;
static bool A191112_have;

static bool A191112_isprime(int v)
{
    if (v < 2) return false;
    for (int d = 2; d * d <= v; d++)
        if (v % d == 0) return false;
    return true;
}

/* r = a*b, returns false on overflow */
static bool A191112_mul(A191112_u128 a, A191112_u128 b, A191112_u128 *r)
{
    if (a != 0 && b > (~(A191112_u128)0) / a) return false;
    *r = a * b;
    return true;
}

/* r = a+b, returns false on overflow */
static bool A191112_add(A191112_u128 a, A191112_u128 b, A191112_u128 *r)
{
    A191112_u128 s = a + b;
    if (s < a) return false;
    *r = s;
    return true;
}

/* x: partial CRT solution in [0, M); Mok: false if M overflowed */
static void A191112_dfs(int idx, A191112_u128 x, A191112_u128 M, bool Mok)
{
    if (A191112_have && !(x < A191112_best)) return;
    if (idx == A191112_cnt) {
        int p = A191112_p;
        if (x == 0) {
            if (!Mok) return;
            x = M;
        }
        for (;;) {
            int r = (int)(x % (A191112_u128)p);
            if (r != 0 && r != p - 3) break;
            if (!Mok) return;
            if (!A191112_add(x, M, &x)) return;
        }
        if (!A191112_have || x < A191112_best) {
            A191112_best = x;
            A191112_have = true;
        }
        return;
    }
    int q = A191112_qs[idx];
    int xm = (int)(x % (A191112_u128)q);
    int mm = Mok ? (int)(M % (A191112_u128)q) : 0;
    A191112_u128 nM = 0;
    bool nMok = Mok && A191112_mul(M, (A191112_u128)q, &nM);
    for (int c = 0; c < 2; c++) {
        int r = (c == 0) ? 0 : q - 3;
        A191112_u128 nx;
        if (!Mok) {
            /* M is astronomically large: only t = 0 can stay in range */
            if (xm != r) continue;
            nx = x;
        } else {
            int t = 0;
            for (; t < q; t++)
                if ((xm + mm * t) % q == r) break;
            A191112_u128 prod;
            if (!A191112_mul(M, (A191112_u128)t, &prod)) continue;
            if (!A191112_add(x, prod, &nx)) continue;
        }
        A191112_dfs(idx + 1, nx, nM, nMok);
    }
}

seq_t a(idx_t n)
{
    /* p = (n+1)-th prime = n-th odd prime */
    int cnt = 0;
    int p = 1;
    long long target = (long long)n + 1;
    while (cnt < target) {
        p++;
        if (A191112_isprime(p)) cnt++;
    }
    if (p == 3) return (seq_t)1;

    A191112_p = p;
    A191112_cnt = 0;
    for (int q = 5; q < p; q++)
        if (A191112_isprime(q)) A191112_qs[A191112_cnt++] = q;

    A191112_have = false;
    A191112_best = 0;
    A191112_dfs(0, (A191112_u128)0, (A191112_u128)3, true);

    uint64_t hi = (uint64_t)(A191112_best >> 64);
    uint64_t lo = (uint64_t)A191112_best;
    seq_t res = 0;
    if (hi != 0) {
        res = (seq_t)hi;
        res <<= 32;
        res <<= 32;
    }
    res += (seq_t)lo;
    return res;
}
