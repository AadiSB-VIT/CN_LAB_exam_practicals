// #include <stdio.h>

// int main()
// {
//     int h[20], i;
//     unsigned long long seq;
//     int len;

//     printf("Enter 20 hexadecimal values:\n");

//     for(i = 0; i < 20; i++)
//     {
//         scanf("%x", &h[i]);
//     }

//     // Sequence Number (bytes 4, 5, 6, 7)
//     seq = h[4] * 16777216 + h[5] * 65536 + h[6] * 256 + h[7];

//     // Header Length (first 4 bits of byte 12)
//     len = (h[12] / 16) * 4;

//     printf("Sequence Number = %llu\n", seq);
//     printf("Header Length = %d bytes\n", len);

//     return 0;
// }

















// udp

#include <stdio.h>

int main()
{
    unsigned int h[8], i;
    unsigned int src, dest, len, checksum;

    printf("Enter 8 hexadecimal values:\n");

    for(i = 0; i < 8; i++)
    {
        scanf("%x", &h[i]);
    }

    src = h[0] * 256 + h[1];

    dest = h[2] * 256 + h[3];

    len = h[4] * 256 + h[5];

    checksum = h[6] * 256 + h[7];

    printf("\nSource Port = %u", src);
    printf("\nDestination Port = %u", dest);
    printf("\nUDP Length = %u bytes", len);
    printf("\nUDP Header Length = 8 bytes");
    printf("\nChecksum = %04X\n", checksum);

    return 0;
}


















// tcp
#include <stdio.h>

int main()
{
    unsigned int h[14], i;
    unsigned int src, dest;
    int len, flag;

    printf("Enter 14 hexadecimal values:\n");

    for(i = 0; i < 14; i++)
    {
        scanf("%x", &h[i]);
    }

    // Source Port
    src = h[0] * 256 + h[1];

    // Destination Port
    dest = h[2] * 256 + h[3];

    // Header Length
    len = (h[12] / 16) * 4;

    // Flags (lower 6 bits of byte 13)
    flag = h[13];

    printf("\nSource Port = %u", src);
    printf("\nDestination Port = %u", dest);
    printf("\nHeader Length = %d bytes", len);
    printf("\nFlags = %02X\n", flag);

    return 0;
}