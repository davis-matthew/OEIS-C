/*
 * A178978  a(n) = A144448(n+1)/8.
 * https://oeis.org/A178978
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, less
 * Formula:   a(3n) = A145911(n), a(3n+1) = A145910(n), a(3n+2) = A178977(n)
 * Range:     u8 n <= 21, u16 n <= 360, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5001 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A145911_a106619(idx_t m)
{
    if (m == 0)
        return 0;
    if ((m % 3) != 0) {
        if ((m & 1) == 0)
            return (seq_t)m / 2;
        else
            return (seq_t)m;
    }
    unsigned int e_cap = (m % 9 == 0) ? 2u : 1u;
    seq_t d3 = (e_cap == 1u) ? 3u : 9u;
    seq_t denom = (m & 1) ? d3 : d3 * 2u;
    return (seq_t)m / denom;
}

static seq_t A145911_a(idx_t n)
{
    return A145911_a106619(n) * A145911_a106619(n + 1);
}

static seq_t A145910_a(idx_t n)
{
    seq_t n1 = (seq_t)n;
    seq_t three_n = n1 * 3;
    seq_t a_val = three_n + 1;
    seq_t b_val = three_n + 4;
    if ((a_val & 1) == 0)
        a_val /= 2;
    else
        b_val /= 2;
    return a_val * b_val;
}

static seq_t A178977_a(idx_t n)
{
    seq_t ns = (seq_t)n;
    seq_t term1 = ns * 3 + 2;
    seq_t term2 = ns * 3 + 5;
    return term1 * term2 / 2;
}

seq_t a(idx_t n)
{
    idx_t q = n / 3;
    idx_t r = n % 3;
    if (r == 0) return A145911_a(q);
    if (r == 1) return A145910_a(q);
    return A178977_a(q);
}
