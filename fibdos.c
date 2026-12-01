// Calculate Fibonacci Numbers (DOS / DJGPP version)
// Originally written by Softwave (https://s0ftwave.net/)
// Updated: December 2026
// Public Domain
// https://creativecommons.org/publicdomain/zero/1.0/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gmp.h>
#include <time.h>
#include "myfib.h"

#ifdef __DJGPP__
static double now_seconds(void)
{
    return (double)uclock() / (double)UCLOCKS_PER_SEC;
}
#else
static double now_seconds(void)
{
    return (double)clock() / (double)CLOCKS_PER_SEC;
}
#endif

/* mpz_sizeinbase is sometimes one too big,
 * because of how it uses bits to quickly count digits.
 * So we make sure it is exact. We compare it
 * with the smallest number with sz digits (10^(sz-1))
 * and if it's smaller, we remove one digit from the count.
 */
static unsigned long exact_digits(const mpz_t f)
{
    unsigned long sz = (unsigned long)mpz_sizeinbase(f, 10);
    if (sz <= 1)
    {
        return 1;
    }

    mpz_t p;
    mpz_init(p);
    mpz_ui_pow_ui(p, 10, sz - 1);
    if (mpz_cmp(f, p) < 0)
    {
        sz--;
    }
    mpz_clear(p);
    return sz;
}

// Thousands commas for big nums.
// Doing on own because djgpp doesn't support locale stuff.
static int print_grouped(unsigned long n)
{
    char buf[32];
    char out[48];
    int len = sprintf(buf, "%lu", n);
    int j = 0;
    for (int i = 0; i < len; i++)
    {
        if (i > 0 && (len - i) % 3 == 0)
        {
            out[j++] = ',';
        }
        out[j++] = buf[i];
    }
    out[j] = '\0';
    return printf("%s", out);
}

static int usage(const char *prog)
{
    fprintf(stderr,
            "fib.c -- Fast Fibonacci number calculator\n"
            "by Softwave (https://s0ftwave.net/)\n"
            "usage: %s [-s] [-t] [-d] NUM\n"
            "  -s, --silent  Don't print output number.\n"
            "  -t, --time    Print calc time.\n"
            "  -d, --digits  Print digit count.\n"
            "Options can be combined and put in any order (ex: -std).\n",
            prog);
    return EXIT_FAILURE;
}

int main(int argc, char *argv[])
{
    int showNumber = 1;
    int showTime = 0;
    int showDigits = 0;
    char *num_arg = NULL;

    // Command line args. --silent, --time, --digits, and the input num.
    for (int i = 1; i < argc; i++)
    {
        const char *arg = argv[i];

        if (strcmp(arg, "--silent") == 0)
        {
            showNumber = 0;
        }
        else if (strcmp(arg, "--time") == 0)
        {
            showTime = 1;
        }
        else if (strcmp(arg, "--digits") == 0)
        {
            showDigits = 1;
        }
        else if (arg[0] == '-' && arg[1] != '\0')
        {
            // Combining params. Ex: -std
            for (const char *c = arg + 1; *c != '\0'; c++)
            {
                if (*c == 's')
                {
                    showNumber = 0;
                }
                else if (*c == 't')
                {
                    showTime = 1;
                }
                else if (*c == 'd')
                {
                    showDigits = 1;
                }
                else
                {
                    fprintf(stderr, "%s: unknown option '-%c'\n", argv[0], *c);
                    return usage(argv[0]);
                }
            }
        }
        else if (num_arg == NULL)
        {
            num_arg = argv[i];
        }
        else
        {
            fprintf(stderr, "%s: unexpected argument '%s'\n", argv[0], arg);
            return usage(argv[0]);
        }
    }

    if (num_arg == NULL)
    {
        return usage(argv[0]);
    }

    char *end = NULL;
    unsigned long count = strtoul(num_arg, &end, 10);
    if (*end != '\0' || end == num_arg)
    {
        fprintf(stderr, "%s: invalid number '%s'\n", argv[0], num_arg);
        return usage(argv[0]);
    }

    mpz_t b;
    mpz_init(b);

    // Start timing
    const double start_time = now_seconds();
    my_fib(b, count);
    // End timing
    const double end_time = now_seconds();

    // Print the actual number
    unsigned long digits = 0;
    if (showNumber)
    {
        digits = (unsigned long)mpz_out_str(stdout, 10, b);
        printf("\n");
        if (digits == 0)
        {
            return EXIT_FAILURE;
        }
    }
    else if (showDigits)
    {
        digits = exact_digits(b);
    }

    // Cleanup
    mpz_clear(b);

    // Print the input number as the nth Fibonacci number if we're showing stats
    if (showDigits || showTime)
    {
        if (printf("\nF(") < 0 || print_grouped(count) < 0 || printf(")\n") < 0)
        {
            return EXIT_FAILURE;
        }
    }
    if (showDigits)
    {
        if (printf("Digits: ") < 0 || print_grouped(digits) < 0 ||
            printf("\n") < 0)
        {
            return EXIT_FAILURE;
        }
    }
    if (showTime &&
        printf("Calculation Time: %lf seconds\n", end_time - start_time) < 0)
    {
        return EXIT_FAILURE;
    }
    if (fflush(stdout) == EOF)
    {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
