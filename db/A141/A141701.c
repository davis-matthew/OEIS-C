/*
 * A141701  Triangle read by rows: A001414 interleaved with (k-1) zeros.
 * https://oeis.org/A141701
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(k,j) = A001414(k/j) if j divides k, else 0 (1<=j<=k); a(n) =
 *            T(k,j) with k(k-1)/2 < n <= k(k+1)/2, j = n - k(k-1)/2
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static seq_t A141701_sopfr(idx_t n)
{
	if (n == 1) return 0;
	seq_t result = 0;
	idx_t temp = n;
	idx_t count = 0;
	while (temp % 2 == 0) {
		temp /= 2;
		count++;
	}
	result += (seq_t)2 * (seq_t)count;
	for (idx_t p = 3; temp / p >= p; p += 2) {
		count = 0;
		while (temp % p == 0) {
			temp /= p;
			count++;
		}
		result += (seq_t)p * (seq_t)count;
	}
	if (temp > 1) {
		result += (seq_t)temp;
	}
	return result;
}

seq_t a(idx_t n)
{
	idx_t k = (idx_t)((sqrt(8.0 * (double)n + 1.0) - 1.0) / 2.0);
	if (k < 1) k = 1;
	while (k > 1 && k * (k - 1) / 2 >= n) k--;
	while (k * (k + 1) / 2 < n) k++;
	idx_t j = n - k * (k - 1) / 2;
	if (k % j != 0) return (seq_t)0;
	return A141701_sopfr(k / j);
}
