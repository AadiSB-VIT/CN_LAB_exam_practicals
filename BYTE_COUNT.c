// Write a Program to  simulate A BYTE COUNT framing method 

#include <stdio.h>
#include <string.h>

int main()
{
    char data[100], received[100];
    int count, length, received_count;

    // Sender Side
    printf("Enter data: ");
    scanf("%s", data);

    length = strlen(data);

    // Byte count = data length + 1
    count = length + 1;

    printf("\nSender Side:\n");
    printf("Data = %s\n", data);
    printf("Byte Count = %d\n", count);

    printf("Transmitted Frame: %d%s\n", count, data);

    // Receiver Side
    printf("\nReceiver Side:\n");

    printf("Enter received data: ");
    scanf("%s", received);

    printf("Enter received byte count: ");
    scanf("%d", &received_count);

    // Check received frame length
    if(strlen(received) + 1 == received_count)
    {
        printf("\nFrame Received Successfully!\n");
        printf("Received Data = %s\n", received);
    }
    else
    {
        printf("\nFrame Error! Data Length Mismatch.\n");
    }

    return 0;
}
