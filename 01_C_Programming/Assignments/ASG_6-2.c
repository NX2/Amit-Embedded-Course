#include <stdio.h>

struct Complex
{
    float real;
    float imag;
};

int main(void)
{
    struct Complex c1, c2, sum;

    printf("For 1st complex number\n");
    printf("Enter real and imaginary part respectively:\n");
    scanf("%f %f", &c1.real, &c1.imag);

    printf("\nFor 2nd complex number\n");
    printf("Enter real and imaginary part respectively:\n");
    scanf("%f %f", &c2.real, &c2.imag);

    sum.real = c1.real + c2.real;
    sum.imag = c1.imag + c2.imag;

    printf("Sum = %.1f + %.1fi\n", sum.real, sum.imag);
    return 0;
}