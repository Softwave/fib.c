// Fibonacci implementation for fib.c

#include <gmp.h>

// Calc F(n) via the fast-doubling method.
static void my_fib(mpz_t result, unsigned long n)
{
    if (n < 2)
    {
        mpz_set_ui(result, n);
        return;
    }

    // a = F(k), b = F(k-1)
    mpz_t a, b, a2, b2;
    mpz_init_set_ui(a, 1);
    mpz_init_set_ui(b, 0);
    mpz_inits(a2, b2, NULL);

    // We find the largest power of 2 that fits in n
    unsigned long mask = 1;
    while (mask <= n / 2)
    {
        mask <<= 1;
    }
    int k_odd = 1;

    // Loop through n's bits, doubling k and adding 1 if the bit is set.
    // With a = F(k) and b = F(k-1), we see:
    // F(2k-1) = F(k)^2 + F(k-1)^2
    // F(2k+1) = 4F(k)^2 - F(k-1)^2 + 2(-1)^k
    // F(2k) = F(2k+1) - F(2k-1)
    // Then keeps F(2k) and F(2k-1) if the bit is 0, or F(2k+1) and F(2k) if the
    // bit is 1.
    for (mask >>= 1; mask > 1; mask >>= 1)
    {
        mpz_mul(a2, a, a); // F(k)^2
        mpz_mul(b2, b, b); // F(k-1)^2

        // F(2k-1) = F(k)^2 + F(k-1)^2
        mpz_add(b, a2, b2);

        // F(2k+1) = 4F(k)^2 - F(k-1)^2 + 2(-1)^k
        mpz_mul_2exp(a, a2, 2);
        mpz_sub(a, a, b2);
        if (k_odd)
        {
            mpz_sub_ui(a, a, 2);
        }
        else
        {
            mpz_add_ui(a, a, 2);
        }

        // F(2k) = F(2k+1) - F(2k-1)
        k_odd = (n & mask) != 0;
        if (k_odd)
        {
            mpz_sub(b, a, b); // k is now 2k+1: We keep F(2k+1) and F(2k)
        }
        else
        {
            mpz_sub(a, a, b); // k is now 2k: We keep F(2k) and F(2k-1)
        }
    }

    // The last bit we deal with outside loop
    if (n & 1)
    {
        // F(2k+1) = (2F(k) + F(k-1)) (2F(k) - F(k-1)) + 2(-1)^k
        mpz_mul_2exp(a2, a, 1);
        mpz_add(b2, a2, b);
        mpz_sub(a2, a2, b);
        mpz_mul(result, a2, b2);
        if (k_odd)
        {
            mpz_sub_ui(result, result, 2);
        }
        else
        {
            mpz_add_ui(result, result, 2);
        }
    }
    else
    {
        // F(2k) = F(k) (F(k) + 2F(k-1))
        mpz_mul_2exp(b2, b, 1);
        mpz_add(b2, b2, a);
        mpz_mul(result, a, b2);
    }

    mpz_clears(a, b, a2, b2, NULL);
}
