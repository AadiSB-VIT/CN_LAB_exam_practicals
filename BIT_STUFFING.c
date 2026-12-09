// Write a Program to  simulate Bit stuffing framing method

#include <stdio.h>
#include <string.h>

int main()
{
    char data[100], stuffed[200], destuffed[100];
    int i, j = 0, k = 0, count = 0;

    // Input data
    printf("Enter binary data: ");
    scanf("%s", data);

    // Sender Side - Bit Stuffing
    char flag[] = "01111110";

    for(i = 0; i < 8; i++)
    {
        stuffed[j++] = flag[i];
    }

    for(i = 0; i < strlen(data); i++)
    {
        stuffed[j++] = data[i];

        if(data[i] == '1')
        {
            count++;
        }
        else
        {
            count = 0;
        }

        if(count == 5)
        {
            stuffed[j++] = '0';
            count = 0;
        }
    }

    for(i = 0; i < 8; i++)
    {
        stuffed[j++] = flag[i];
    }

    stuffed[j] = '\0';

    // Display original data
    printf("\nOriginal Data: %s", data);

    // Display stuffed data
    printf("\n\nSender Side - Stuffed Data: %s", stuffed);

    // Receiver Side - De-stuffing
    count = 0;

    for(i = 8; i < j - 8; i++)
    {
        destuffed[k++] = stuffed[i];

        if(stuffed[i] == '1')
        {
            count++;
        }
        else
        {
            count = 0;
        }

        if(count == 5)
        {
            i++;
            count = 0;
        }
    }

    destuffed[k] = '\0';

    // Display de-stuffed data
    printf("\n\nReceiver Side - De-stuffed Data: %s", destuffed);

    printf("\n");

    return 0;
}
