/*
 * A120742  First differences of A073029.
 * https://oeis.org/A120742
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, word
 * Formula:   a(n) = A073029(n+1) - A073029(n)
 * Range:     i8 n <= 81, i16 n <= 81, i32 n <= 81, i64 n <= 81, i128 n <= 81,
 *            big any n
 * Validated: partial, pass, 82 terms through n = 81 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <string.h>

static void A073029_append_str(const char *s, char *buf, size_t *pos)
{
    while (*s) {
        buf[(*pos)++] = *s++;
    }
}

static const char *A073029_DIGITS[10] = {"zero","one","two","three","four","five","six","seven","eight","nine"};
static const char *A073029_TEENS[10] = {"ten","eleven","twelve","thirteen","fourteen","fifteen","sixteen","seventeen","eighteen","nineteen"};
static const char *A073029_TENS[10]   = {"","", "twenty","thirty","forty","fifty","sixty","seventy","eighty","ninety"};
static const char *A073029_THOUSANDS[12] = {"", "thousand","million","billion","trillion","quadrillion","quintillion",
                                    "sextillion","septillion","octillion","nonillion","decillion"};

static void A073029_append_group(int g, int level, char *buf, size_t *pos)
{
    if (g == 0) return;

    if (g >= 100) {
        int hundreds = g / 100;
        A073029_append_str(A073029_DIGITS[hundreds], buf, pos);
        A073029_append_str("hundred", buf, pos);
    }

    int r = g % 100;
    if (r >= 20) {
        int t = r / 10;
        A073029_append_str(A073029_TENS[t], buf, pos);
        int o = r % 10;
        if (o) A073029_append_str(A073029_DIGITS[o], buf, pos);
    } else if (r >= 10) {
        A073029_append_str(A073029_TEENS[r - 10], buf, pos);
    } else if (r) {
        A073029_append_str(A073029_DIGITS[r], buf, pos);
    }

    if (level > 0 && level < (int)(sizeof(A073029_THOUSANDS) / sizeof(A073029_THOUSANDS[0]))) {
        A073029_append_str(A073029_THOUSANDS[level], buf, pos);
    }
}

static void A073029_number_to_letters(uint64_t n, char *buf, size_t *len)
{
    if (n == 0) {
        *len = 0;
        A073029_append_str(A073029_DIGITS[0], buf, len);
        return;
    }

    int groups[16];
    size_t cnt = 0;
    uint64_t temp = n;
    while (temp && cnt < sizeof(groups)/sizeof(groups[0])) {
        groups[cnt++] = (int)(temp % 1000);
        temp /= 1000;
    }

    size_t pos = 0;
    for (int i = (int)cnt - 1; i >= 0; --i) {
        A073029_append_group(groups[i], i, buf, &pos);
    }
    *len = pos;
}

static int A073029_val(uint64_t target)
{
    uint64_t number = 0;

    while (1) {
        char buf[512];
        size_t len;
        A073029_number_to_letters(number, buf, &len);

        if (target < (uint64_t)len) {
            return buf[target] - 'a' + 1;
        }
        target -= len;
        number++;
    }
}

seq_t a(idx_t n)
{
    int x = A073029_val((uint64_t)n);
    int y = A073029_val((uint64_t)n + 1);
    return (seq_t)(y - x);
}
