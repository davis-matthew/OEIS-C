/*
 * A260393  Infinite palindromic word (a(1),a(2),a(3),...) with initial word
 *          w(1) = (0,1) and midword sequence (a(n)); see Comments.
 * https://oeis.org/A260393
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   not stated
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* w(1) = 01 (length L_1 = 2), w(k+1) = w(k) a(k) w(k)*, length L_{k+1} =
   2 L_k + 1. Position n of the infinite word: find the first w(k) that
   holds it; its middle letter is a(k-1), its right half mirrors its left
   half, and its left half is w(k-1). */
seq_t a(idx_t n)
{
    if (n == 1) return (seq_t)0;
    if (n == 2) return (seq_t)1;

    idx_t size = 2;          /* L_1 */
    idx_t k = 1;
    while (size < n) {
        size = size * 2 + 1; /* L_{k+1} = 2·L_k + 1   */
        ++k;
    }

    while (size > 2) {
        idx_t center = (size + 1) / 2;  /* middle position of the block */
        if (n == center) {
            /* the middle letter of w(k) is the midword a(k-1) (the old code
               used k mod 2) */
            return a(k - 1);
        }
        if (n < center) {
            size = (size - 1) / 2;
            --k;
            continue;
        }
        /* n > center: reflect into the left part */
        n = size - n + 1;
        size = (size - 1) / 2;
        --k;
    }

    /* size == 2 – remaining indices are 1 or 2 */
    if (n == 1) return (seq_t)0;
    return (seq_t)1;
}
