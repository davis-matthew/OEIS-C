/*
 * A104766  Triangle T(n,k) = A001629(n-k+2) read by rows, 1<=k<=n.
 * https://oeis.org/A104766
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A001629(n-k+2), 1<=k<=n, read by rows; A001629(m) =
 *            2*a(m-1)+a(m-2)-2*a(m-3)-a(m-4), a(0)=0,a(1)=0,a(2)=1,a(3)=2
 * Range:     u8 n <= 36, u16 n <= 36, u32 n <= 36, u64 n <= 36, u128 n <= 36,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 36 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A001629_a(idx_t n) {
    if (n == 0) return 0;
    if (n == 1) return 0;
    if (n == 2) return 1;
    if (n == 3) return 2;
    seq_t a0 = 0, a1 = 0, a2 = 1, a3 = 2;
    for (idx_t i = 4; i <= n; i++) {
        seq_t a_new = (2 * a3 + a2) - (2 * a1 + a0);
        a0 = a1;
        a1 = a2;
        a2 = a3;
        a3 = a_new;
    }
    return a3;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    uint64_t N = n;
    uint64_t r = 1;
    while (((unsigned __int128)r * (r + 1)) / 2 < N) ++r;
    uint64_t prev = (uint64_t)(((unsigned __int128)(r - 1) * r) / 2);
    uint64_t pos = N - prev; /* 1..r */
    return A001629_a((idx_t)(r - pos + 2));
}
