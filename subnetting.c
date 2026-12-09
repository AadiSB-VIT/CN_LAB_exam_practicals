
// Write a program to demonstrate subnetting and find the subnet masks.



#include <stdio.h>

void subnetMask(int index, int mask[4])
{
    int remaining;

    remaining = index;

    for (int i = 0; i < 4; i++)
    {
        if (remaining >= 8)
        {
            mask[i] = 255;
            remaining = remaining - 8;
        }
        else if (remaining > 0)
        {
            mask[i] = 256 - (1 << (8 - remaining));
            remaining = 0;
        }
        else
        {
            mask[i] = 0;
        }
    }

    printf("\nSubnet Mask: %d.%d.%d.%d\n",
           mask[0], mask[1], mask[2], mask[3]);
}


void networkID(int ip[4], int mask[4], int network[4])
{
    printf("\nEnter IP address: ");
    scanf("%d.%d.%d.%d",
          &ip[0], &ip[1], &ip[2], &ip[3]);

    for (int i = 0; i < 4; i++)
    {
        network[i] = ip[i] & mask[i];
    }

    printf("Network ID: %d.%d.%d.%d\n",
           network[0], network[1],
           network[2], network[3]);
}


void subnetRanges(int index, int basePrefix, int ip[4], int mask[4])
{
    int borrowedBits;
    int numberOfSubnets;
    int subnetOctet;
    int blockSize;
    int base[4];
    int start[4], end[4];

    borrowedBits = index - basePrefix;

    numberOfSubnets = 1 << borrowedBits;

    subnetOctet = basePrefix / 8;

    blockSize = 256 - mask[subnetOctet];

    for (int i = 0; i < 4; i++)
    {
        if (i < subnetOctet)
            base[i] = ip[i];
        else
            base[i] = 0;
    }

    printf("\nBorrowed Bits: %d", borrowedBits);
    printf("\nNumber of Subnets: %d", numberOfSubnets);

    printf("\n\n========== SUBNET RANGES ==========\n");

    for (int i = 0; i < numberOfSubnets; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            start[j] = base[j];
            end[j] = base[j];
        }

        start[subnetOctet] = i * blockSize;
        end[subnetOctet] = (i + 1) * blockSize - 1;

        for (int j = subnetOctet + 1; j < 4; j++)
        {
            start[j] = 0;
            end[j] = 255;
        }

        printf("\nSubnet %d: %d.%d.%d.%d - %d.%d.%d.%d",
               i + 1,
               start[0], start[1], start[2], start[3],
               end[0], end[1], end[2], end[3]);
    }

    printf("\n");
}


int main()
{
    int index, basePrefix;
    int ip[4], mask[4], network[4];

    printf("Enter CIDR prefix: ");
    scanf("%d", &index);

    if (index < 8 || index > 30)
    {
        printf("Invalid CIDR prefix!\n");
        return 0;
    }

    subnetMask(index, mask);

    if (index < 16)
        basePrefix = 8;
    else if (index < 24)
        basePrefix = 16;
    else
        basePrefix = 24;

    networkID(ip, mask, network);

    subnetRanges(index, basePrefix, ip, mask);

    return 0;
}







// 1. subnetMask()

// Variables → Receive index as argument → Remaining bits → Loop → 3 conditions → Print mask.

// 2. networkID()

// Accept IP → Loop → Bitwise AND → Print Network ID.

// 3. subnetRanges()

// Variables → Borrowed bits → Number of subnets → Subnet octet → Block size → Base address → Main loop → Start/end → Print ranges.

// 4. main()

// Variables → Accept CIDR → Validate CIDR → Call subnetMask(index, mask) → Calculate basePrefix → Call networkID() → Call subnetRanges() → Return 0.