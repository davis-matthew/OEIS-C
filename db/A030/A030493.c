/*
 * A030493  n-th partial sum of A030298.
 * https://oeis.org/A030493
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A030298(k), where A030298 lists the
 *            permutations of 1..m in lexicographic order for m=1,2,3,
 * Range:     u8 n <= 58, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A030493_A030298_a(idx_t n)
{
    idx_t fact = 1;
    idx_t cumulative = 0;
    idx_t m;

    for (m = 1; ; ++m) {
        fact = fact * m;
        cumulative += fact * m;
        if (cumulative >= n)
            break;
    }

    idx_t cumPrev = cumulative - fact * m;
    idx_t offset = n - cumPrev;

    idx_t permIndex = (offset - 1) / m;
    idx_t inPerm = (offset - 1) % m;

    idx_t factArr[32];
    factArr[0] = 1;
    for (idx_t i = 1; i <= m; ++i)
        factArr[i] = factArr[i - 1] * i;

    int seq[32];
    for (idx_t i = 0; i < m; ++i)
        seq[i] = (int)(i + 1);

    idx_t len = m;
    idx_t remaining = permIndex;

    int perm[32];
    for (idx_t i = 0; i < m; ++i) {
        idx_t f = factArr[m - 1 - i];
        idx_t pos = remaining / f;
        remaining %= f;

        perm[i] = seq[(int)pos];

        for (idx_t k = pos; k + 1 < len; ++k)
            seq[k] = seq[k + 1];
        --len;
    }

    return (seq_t)perm[(int)inPerm];
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    for (idx_t k = 1; k <= n; ++k)
        s += A030493_A030298_a(k);
    return s;
}
