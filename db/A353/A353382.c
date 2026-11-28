/*
 * A353382  Inverse Möbius transform of A353380.
 * https://oeis.org/A353382
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} [d in A353355], where d is in A353355 iff,
 *            giving prime(k) weight +1 (k odd) or -1 (k even), the divisors
 *            of d whose weighted exponent sum is 1 mod 3 equal in number
 *            those with 2 mod 3; computed by enumerating divisors via DFS
 *            over the prime factorization
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

static int A353382_np;
static int A353382_wt[64];
static int A353382_ex[64];

/* parity-based weight of prime p: 1 if pi(p) is odd, 2 (i.e. -1 mod 3) if even */
static int A353382_weight(uint64_t p)
{
    uint64_t cnt = 0, q, r;
    for (q = 2; q <= p; q++) {
        bool pr = true;
        for (r = 2; r <= q / r; r++)
            if (q % r == 0) { pr = false; break; }
        if (pr) cnt++;
    }
    return (cnt & 1) ? 1 : 2;
}

static long long A353382_dfs(int i, long long c0, long long c1, long long c2)
{
    long long total = 0;
    int t, u, r;
    if (i == A353382_np)
        return (c1 == c2) ? 1 : 0;
    for (t = 0; t <= A353382_ex[i]; t++) {
        long long c[3];
        long long nc[3] = {0, 0, 0};
        c[0] = c0; c[1] = c1; c[2] = c2;
        for (u = 0; u <= t; u++) {
            int add = (u * A353382_wt[i]) % 3;
            for (r = 0; r < 3; r++)
                nc[(r + add) % 3] += c[r];
        }
        total += A353382_dfs(i + 1, nc[0], nc[1], nc[2]);
    }
    return total;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    uint64_t p;
    if (n == 0) return (seq_t)0;
    A353382_np = 0;
    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            int e = 0;
            while (m % p == 0) { m /= p; e++; }
            A353382_ex[A353382_np] = e;
            A353382_wt[A353382_np] = A353382_weight(p);
            A353382_np++;
        }
    }
    if (m > 1) {
        A353382_ex[A353382_np] = 1;
        A353382_wt[A353382_np] = A353382_weight(m);
        A353382_np++;
    }
    return (seq_t)A353382_dfs(0, 1, 0, 0);
}
