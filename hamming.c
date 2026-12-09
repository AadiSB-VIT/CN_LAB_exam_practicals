// rite a program for error detection and correction for 7/8 bits ASCII codes using Hamming codes 


#include <stdio.h>

int main()
{
    int data[20], ham[30];
    int m, r = 0, n;
    int i, j, k = 0;
    int parity, error = 0;
    char input[20], received[30];

    // Input data
    printf("Enter number of data bits (7 or 8): ");
    scanf("%d", &m);

    printf("Enter data bits: ");
    scanf("%s", input);

    // Convert input into integers
    for(i = m; i >= 1; i--)
    {
        data[i] = input[m - i] - '0';
    }

    // Calculate number of parity bits
    while((1 << r) < (m + r + 1))
    {
        r++;
    }

    n = m + r;

    // Place data bits and parity bits
    j = 1;

    for(i = 1; i <= n; i++)
    {
        if(i == (1 << k))
        {
            ham[i] = 0;
            k++;
        }
        else
        {
            ham[i] = data[j];
            j++;
        }
    }

    // Calculate even parity bits
    for(i = 0; i < r; i++)
    {
        int pos = (1 << i);
        parity = 0;

        for(j = 1; j <= n; j++)
        {
            if(j & pos)
            {
                parity ^= ham[j];
            }
        }

        ham[pos] = parity;
    }

    // Display parity bits
    printf("\nEven Parity Bits:\n");

    for(i = 0; i < r; i++)
    {
        int pos = (1 << i);
        printf("P%d = %d\n", pos, ham[pos]);
    }

    // Display generated Hamming Code
    printf("\nGenerated Hamming Code: ");

    for(i = n; i >= 1; i--)
    {
        printf("%d", ham[i]);
    }

    // Receiver side
    printf("\n\nEnter received Hamming code: ");
    scanf("%s", received);

    // Store received bits
    for(i = n; i >= 1; i--)
    {
        ham[i] = received[n - i] - '0';
    }

    // Check parity bits
    error = 0;

    for(i = 0; i < r; i++)
    {
        int pos = (1 << i);
        parity = 0;

        for(j = 1; j <= n; j++)
        {
            if(j & pos)
            {
                parity ^= ham[j];
            }
        }

        if(parity == 1)
        {
            error += pos;
        }
    }

    // Detect and correct error
    if(error == 0)
    {
        printf("\nNo Error Detected.\n");
    }
    else
    {
        printf("\nError Detected at Position = %d\n", error);

        ham[error] = !ham[error];

        printf("Corrected Hamming Code: ");

        for(i = n; i >= 1; i--)
        {
            printf("%d", ham[i]);
        }

        printf("\n");
    }

    return 0;
}















// Header file and variables – Declare arrays, counters and strings.
// Input – Read number of data bits and binary data.
// Conversion – Character bits to integer bits.
// Calculate parity count – Find r and n.
// Place bits – Parity at 1, 2, 4, 8; data elsewhere.
// Calculate parity – Nested loops, j & pos, XOR.
// Display – Print parity bits and generated code.
// Receiver input – Read received Hamming code.
// Check parity again – Calculate error position.
// Correct error – Flip ham[error].
// Display corrected code – Print final result.