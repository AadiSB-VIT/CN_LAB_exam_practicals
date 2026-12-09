// Write a program for error detection and correction for 7/8 bits ASCII codes using CRC


#include <stdio.h>
#include <string.h>

int main()
{
    char message[100], key[50], received[150];
    int data[150], divisor[50], check[150];
    int m, k, n;
    int i, j;
    int remainder;

    // SENDER SIDE

    printf("Enter message: ");
    scanf("%s", message);

    printf("Enter key: ");
    scanf("%s", key);

    m = strlen(message);
    k = strlen(key);

    // Convert message and key into integers

    for(i = 0; i < m; i++)
        data[i] = message[i] - '0';

    for(i = 0; i < k; i++)
        divisor[i] = key[i] - '0';

    // Append k-1 zeros

    n = m + k - 1;

    for(i = m; i < n; i++)
        data[i] = 0;

    // CRC Division

    for(i = 0; i < m; i++)
    {
        if(data[i] == 1)
        {
            for(j = 0; j < k; j++)
                data[i + j] = data[i + j] ^ divisor[j];
        }
    }

    // Display CRC Remainder

    printf("\nCRC Remainder: ");

    for(i = m; i < n; i++)
        printf("%d", data[i]);

    // Display Codeword

    printf("\nCodeword: ");

    for(i = 0; i < m; i++)
        printf("%c", message[i]);

    for(i = m; i < n; i++)
        printf("%d", data[i]);


    // RECEIVER SIDE

    printf("\n\nEnter received codeword: ");
    scanf("%s", received);

    // Convert received codeword into integers

    for(i = 0; i < n; i++)
        check[i] = received[i] - '0';

    // CRC Division at Receiver

    for(i = 0; i < m; i++)
    {
        if(check[i] == 1)
        {
            for(j = 0; j < k; j++)
                check[i + j] = check[i + j] ^ divisor[j];
        }
    }

    // Check Remainder

    remainder = 0;

    for(i = m; i < n; i++)
    {
        if(check[i] != 0)
        {
            remainder = 1;
            break;
        }
    }

    // Display Receiver Remainder

    printf("\nReceiver Remainder: ");

    for(i = m; i < n; i++)
        printf("%d", check[i]);

    if(remainder == 0)
        printf("\nNo Error Detected.\n");
    else
        printf("\nError Detected.\n");

    return 0;
}







// CRC – 8-Step Memory Flow
// 1. Header files
   
//    stdio.h, string.h
// 2. Declare variables
   
//    message, key, received, data, divisor, check, m, k, n, i, j, remainder
// 3. Input + Length
   
//    scanf() → strlen()
// 4. Conversion + Zero padding
   
//    - '0' → n = m + k - 1 → append zeros
// 5. Sender CRC Division
   
//    Nested loops → if(data[i] == 1) → XOR
// 6. Remainder + Codeword
   
//    Original message + CRC remainder
// 7. Receiver CRC Division
   
//    Input → convert → nested XOR loops
// 8. Error Checking
   
//    Initialize flag → check remainder → if-else