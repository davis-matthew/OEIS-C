/*
 * A096116  a(1)=1, if n=(2^k)+1, a(n) = k+2, otherwise a(n) =
 *          2+A000523(n-1)+a(2+A035327(n-1)).
 * https://oeis.org/A096116
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=1; a(n)=k+2 if n=2^k+1; otherwise
 *            a(n)=2+A000523(n-1)+a(2+A035327(n-1))
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n) {
    seq_t res = 0;
    while (n > 1) {
        idx_t m = n - 1;
        unsigned L = 0;
        idx_t t = m;
        while (t > 1) { t >>= 1; L++; }
        res += (seq_t)(L + 2);
        if ((m & (m - 1)) == 0) {
            return res;
        }
        idx_t comp = (((idx_t)1 << (L + 1)) - 1) - m;
        n = 2 + comp;
    }
    res += 1;
    return res;
}
