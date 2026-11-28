/*
 * A168060  Denominators of ((n+2)/(n+1)/n) (sorted with no repeats) for n >=
 *          1.
 * https://oeis.org/A168060
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th term of the sorted union (no repeats) of 2k(2k-1),
 *            k>=1 (A002939) and m(2m+1), m>=1 (A014105), found by merging
 * Range:     u8 n <= 18, u16 n <= 307, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A002939_a(idx_t n)
{
	seq_t n_seq = (seq_t)n;
	return 2 * n_seq * (2 * n_seq - 1);
}

static seq_t A014105_a(idx_t n)
{
	seq_t x = (seq_t)n;
	return x * ((seq_t)2 * x + 1);
}

seq_t a(idx_t n)
{
	idx_t i = 1, j = 1;
	idx_t count = 0;
	seq_t result = 0;
	while (count < n) {
		seq_t x = A002939_a(i);
		seq_t y = A014105_a(j);
		if (x < y) {
			result = x;
			i++;
		} else if (y < x) {
			result = y;
			j++;
		} else {
			result = x;
			i++;
			j++;
		}
		count++;
	}
	return result;
}
