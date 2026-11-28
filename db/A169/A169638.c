/*
 * A169638  Number of multiset permutations of the n initial elements of
 *          A005229 with additional element A005229(0)=1.
 * https://oeis.org/A169638
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (n+1)! / Product_k (m_k)!, where m_k are the
 *            multiplicities of values in the list 1, A005229(1..n);
 *            A005229(1)=A005229(2)=1,
 *            A005229(n)=A005229(A005229(n-2))+A005229(n-A005229(n-2))
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 13, u64 n <= 21, u128 n <= 35,
 *            big any n
 * Validated: full, pass, 430 terms through n = 429 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    uint64_t *v = (uint64_t *)calloc(N + 3, sizeof(uint64_t));
    uint64_t *cnt = (uint64_t *)calloc(N + 3, sizeof(uint64_t));
    if (!v || !cnt) { free(v); free(cnt); return (seq_t)0; }
    v[1] = 1; v[2] = 1;
    for (size_t k = 3; k <= N; k++) {
        uint64_t t = v[k - 2];
        v[k] = v[t] + v[k - t];
    }
    cnt[1] += 1; /* additional element A005229(0)=1 */
    for (size_t k = 1; k <= N; k++) cnt[v[k]]++;
    seq_t res = 1;
    uint64_t total = 0;
    for (size_t x = 0; x <= N + 2; x++) {
        uint64_t m = cnt[x];
        if (m == 0) continue;
        total += m;
        seq_t c = 1;
        for (uint64_t i = 1; i <= m; i++) {
            c = c * (seq_t)(total - m + i) / (seq_t)i;
        }
        res = res * c;
    }
    free(v);
    free(cnt);
    return res;
}
