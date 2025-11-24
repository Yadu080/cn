#include <stdio.h>

#define MAX 200

void divide(int divisor[], int rem[], int divisor_bits, int rem_length) {
    int cur = 0;

    while (1) {
        for (int i = 0; i < divisor_bits; i++) {
            rem[cur + i] = rem[cur + i] ^ divisor[i];
        }

        while (rem[cur] == 0 && cur != rem_length - 1) {
            cur++;
        }

        if ((rem_length - cur) < divisor_bits)
            break;
    }
}

int main() {
    int data[MAX], div[MAX], divisor[MAX], rem[MAX], crc[MAX];
    int data_bits, divisor_bits, tot_length;

    printf("Enter number of data bits: ");
    scanf("%d", &data_bits);

    printf("Enter data bits:\n");
    for (int i = 0; i < data_bits; i++)
        scanf("%d", &data[i]);

    divisor_bits = 17;
    int fixed_divisor[17] = {1,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,1};

    for (int i = 0; i < divisor_bits; i++)
        divisor[i] = fixed_divisor[i];

    tot_length = data_bits + divisor_bits - 1;

    for (int i = 0; i < data_bits; i++)
        div[i] = data[i];

    for (int i = data_bits; i < tot_length; i++)
        div[i] = 0;

    for (int j = 0; j < tot_length; j++)
        rem[j] = div[j];

    printf("Dividend (after appending 0's): ");
    for (int i = 0; i < tot_length; i++)
        printf("%d", div[i]);

    printf("\n");

    divide(divisor, rem, divisor_bits, tot_length);

    for (int i = 0; i < tot_length; i++)
        crc[i] = div[i] ^ rem[i];

    printf("CRC code: ");
    for (int i = 0; i < tot_length; i++)
        printf("%d", crc[i]);

    printf("\nEnter received codeword (%d bits):\n", tot_length);
    for (int i = 0; i < tot_length; i++)
        scanf("%d", &crc[i]);

    for (int j = 0; j < tot_length; j++)
        rem[j] = crc[j];

    divide(divisor, rem, divisor_bits, tot_length);

    int error = 0;
    for (int i = 0; i < tot_length; i++) {
        if (rem[i] != 0) {
            error = 1;
            break;
        }
    }

    if (error)
        printf("Error detected in received message.\n");
    else
        printf("No error detected.\n");

    printf("THANK YOU.\n");
    return 0;
}
