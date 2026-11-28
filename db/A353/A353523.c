/*
 * A353523  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A349905(i) = A349905(j) and A003557(i) = A003557(j), for all i,
 *          j >= 1.
 * https://oeis.org/A353523
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of the pair
 *            [A003557(n), A349905(n)]; computed by incremental
 *            first-occurrence indexing
 * Range:     u8 n <= 104, u16 n <= 7071, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   mem, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"
#include "../utils/next_prime.h"

static long long *A353523_ids = 0;     /* ids[k] for k = 1..done */
static long long *A353523_head = 0;    /* head[s] = latest representative id with A003557 = s */
static long long *A353523_next = 0;    /* chain of representatives */
static long long *A353523_reps_s = 0;
static seq_t *A353523_rep_d = 0;
static long long A353523_done = 0;
static long long A353523_cap = 0;      /* capacity for indices */
static long long A353523_nreps = 0;
static long long A353523_repcap = 0;

static void A353523_pair(uint64_t n, seq_t *s_out, seq_t *d_out)
{
    seq_t s = 1, m = 1, d = 0;
    uint64_t t = n;
    uint64_t ps[64], es[64];
    int cnt = 0;
    for (uint64_t p = 2; p * p <= t; p++) {
        if (t % p == 0) {
            uint64_t e = 0;
            while (t % p == 0) { t /= p; e++; }
            ps[cnt] = p; es[cnt] = e; cnt++;
        }
    }
    if (t > 1) { ps[cnt] = t; es[cnt] = 1; cnt++; }
    for (int i = 0; i < cnt; i++) {
        uint64_t q = next_prime(ps[i]);
        for (uint64_t k = 0; k < es[i]; k++) {
            m *= (seq_t)q;
            if (k > 0) s *= (seq_t)ps[i];
        }
    }
    for (int i = 0; i < cnt; i++) {
        uint64_t q = next_prime(ps[i]);
        d += (m / (seq_t)q) * (seq_t)es[i];
    }
    *s_out = s;
    *d_out = d;
}

seq_t a(idx_t n)
{
    long long N = (long long)n;
    if (N > A353523_done) {
        if (N + 1 > A353523_cap) {
            long long nc = N + 1;
            if (nc < 2 * A353523_cap) nc = 2 * A353523_cap;
            A353523_ids = (long long *)realloc(A353523_ids, sizeof(long long) * nc);
            A353523_head = (long long *)realloc(A353523_head, sizeof(long long) * nc);
            for (long long i = A353523_cap; i < nc; i++) A353523_head[i] = 0;
            A353523_cap = nc;
        }
        for (long long k = A353523_done + 1; k <= N; k++) {
            seq_t s, d;
            A353523_pair((uint64_t)k, &s, &d);
            long long si = (long long)s;
            long long found = 0;
            if (si < A353523_cap) {
                for (long long r = A353523_head[si]; r; r = A353523_next[r]) {
                    if (A353523_rep_d[r] == d) { found = r; break; }
                }
            }
            if (!found) {
                if (A353523_nreps + 2 > A353523_repcap) {
                    long long nc = A353523_repcap ? 2 * A353523_repcap : 1024;
                    A353523_next = (long long *)realloc(A353523_next, sizeof(long long) * nc);
                    A353523_rep_d = mem_resize(seq_t, A353523_rep_d, nc);
                    A353523_repcap = nc;
                }
                found = ++A353523_nreps;
                A353523_rep_d[found] = d;
                A353523_next[found] = A353523_head[si];
                A353523_head[si] = found;
            }
            A353523_ids[k] = found;
        }
        A353523_done = N;
    }
    return (seq_t)A353523_ids[N];
}
