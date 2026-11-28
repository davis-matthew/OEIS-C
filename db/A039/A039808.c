/*
 * A039808  Shifts left under transform T where Ta is product of Partition
 *          Triangle A008284 with a.
 * https://oeis.org/A039808
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, eigen
 * Formula:   a(1) = 1, a(n+1) = Sum_{k=1..n} T(n,k)*a(k), where T(n,k) =
 *            A008284(n,k) = number of partitions of n into k parts, T(n,k) =
 *            T(n-1,k-1) + T(n-k,k)
 * Range:     u8 n <= 8, u16 n <= 15, u32 n <= 28, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 29 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

static size_t A039808_ix(size_t r, size_t k) { return r * (r + 1) / 2 + k; }

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    size_t N = (size_t)(n - 1);
    size_t total = (N + 1) * (N + 2) / 2;
    seq_t *P = mem_new(seq_t, total);
    seq_t *av = mem_new(seq_t, N + 2);
    P[A039808_ix(0, 0)] = 1;
    av[1] = 1;
    for (size_t r = 1; r <= N; ++r) {
        seq_t s = 0;
        for (size_t k = 1; k <= r; ++k) {
            seq_t v = P[A039808_ix(r - 1, k - 1)];
            if (k <= r - k) v = v + P[A039808_ix(r - k, k)];
            P[A039808_ix(r, k)] = v;
            s = s + v * av[k];
        }
        av[r + 1] = s;
    }
    seq_t res = av[N + 1];
    mem_free(P);
    mem_free(av);
    return res;
}
