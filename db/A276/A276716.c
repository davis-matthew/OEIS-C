/*
 * A276716  a(n) = A007953(n)*A047726(n).
 * https://oeis.org/A276716
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = A007953(n)*A047726(n), digit sum times number of distinct
 *            digit permutations (multiset permutation count)
 * Range:     u8 n <= 255, u16 n <= 65535, u32 n <= 100000, u64 n <= 100000,
 *            u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A276716_digsum(idx_t n)
{
    seq_t sum = 0;
    seq_t num = (seq_t)n;
    while (num > 0) {
        sum += num % 10;
        num /= 10;
    }
    return sum;
}

static seq_t A276716_perms(idx_t n)
{
    unsigned char freq[10] = {0};
    idx_t m = n;
    int digits = 0;
    do {
        ++freq[m % 10];
        ++digits;
        m /= 10;
    } while (m > 0);

    /* Multinomial computed as product of binomials to keep values small. */
    seq_t result = 1;
    int total = 0;
    for (int d = 0; d < 10; ++d) {
        int c = freq[d];
        for (int i = 1; i <= c; ++i) {
            ++total;
            /* result = result * total / i  (exact: equals product of C(total_so_far, i)) */
            result = result * (seq_t)total / (seq_t)i;
        }
    }
    (void)digits;
    return result;
}

seq_t a(idx_t n)
{
    return A276716_digsum(n) * A276716_perms(n);
}
