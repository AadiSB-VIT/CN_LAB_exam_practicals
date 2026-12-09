// Write a Program to  simulate Flag Byte with Byte Stuffing framing method


#include <stdio.h>
#include <string.h>

int main()
{
    char data[100], stuffed[200], destuffed[100];
    char flag, esc = '#';
    int i, j = 0, k = 0;

    // Input data
    printf("Enter data: ");
    scanf("%s", data);

    // Input flag byte
    printf("Enter flag byte: ");
    scanf(" %c", &flag);

    // Sender Side - Byte Stuffing
    stuffed[j++] = flag;

    for(i = 0; i < strlen(data); i++)
    {
        if(data[i] == flag || data[i] == esc)
        {
            stuffed[j++] = esc;
        }

        stuffed[j++] = data[i];
    }

    stuffed[j++] = flag;
    stuffed[j] = '\0';

    // Display original data
    printf("\nOriginal Data: %s", data);

    // Display stuffed data
    printf("\n\nSender Side - Stuffed Data: %s", stuffed);

    // Receiver Side - De-stuffing
    for(i = 1; i < j - 1; i++)
    {
        if(stuffed[i] == esc)
        {
            i++;
        }

        destuffed[k++] = stuffed[i];
    }

    destuffed[k] = '\0';

    // Display de-stuffed data
    printf("\n\nReceiver Side - De-stuffed Data: %s", destuffed);

    printf("\n");

    return 0;
}
