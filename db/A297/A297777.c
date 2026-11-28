/*
 * A297777  Number of distinct runs in base-9 digits of n.
 * https://oeis.org/A297777
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = number of distinct digits in base‑9 representation of n
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    if (n == 0) return 0;  /* offset starts at 1; n>=1 in actual use */

    /* a run is a maximal block of equal digits, identified by its digit and
       length; count the distinct (digit, length) pairs (the old code counted
       distinct digits: 739 = 1011_9 has runs 1, 0, 11, so 3) */
    unsigned char seen[9][64] = {{0}};
    seq_t cnt = 0;
    idx_t x = n;
    while (x != 0) {
        unsigned d = (unsigned)(x % 9u), len = 0;
        while (x != 0 && (unsigned)(x % 9u) == d) { x /= 9u; len++; }
        if (!seen[d][len]) { seen[d][len] = 1; cnt++; }
    }
    return cnt;
}
