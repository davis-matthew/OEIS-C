/*
 * A041299  Duplicate of A001112.
 * https://oeis.org/A041299
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A001112(n+1); A001112: b(0)=0, b(1)=1, b(k) =
 *            c(k-1)*b(k-1) + b(k-2), c = period (1,2,1,2,12,2,1,2,1,24)
 *            repeating
 * Range:     i8 n <= 4, i16 n <= 9, i32 n <= 13, i64 n <= 13, i128 n <= 13,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 13 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const int A001112_period[10] = {1, 2, 1, 2, 12, 2, 1, 2, 1, 24};

static seq_t A001112_a(idx_t n)
{
	seq_t prev = 0, cur = 1, next;
	idx_t i;
	if (n == 0) return prev;
	for (i = 2; i <= n; i++) {
		int c = A001112_period[(i - 2) % 10];
		next = (seq_t)c * cur + prev;
		prev = cur;
		cur = next;
	}
	return cur;
}

seq_t a(idx_t n)
{
	return A001112_a(n + 1);
}
