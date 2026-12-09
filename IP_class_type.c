// Write a program to find class and type of a given IP address.


#include <stdio.h>

int main()
{
    int a, b, c, d;
    char ch1, ch2, ch3;

    printf("Enter IP Address: ");
    scanf("%d%c%d%c%d%c%d", &a, &ch1, &b, &ch2, &c, &ch3, &d);

    // Check valid format
    if (ch1 != '.' || ch2 != '.' || ch3 != '.')
    {
        printf("Invalid IP Address");
        return 0;
    }

    // Check valid range
    if (a < 0 || a > 255 ||
        b < 0 || b > 255 ||
        c < 0 || c > 255 ||
        d < 0 || d > 255)
    {
        printf("Invalid IP Address");
        return 0;
    }

    printf("\nValid IP Address\n");

    // Find IP Class
    if (a >= 1 && a <= 126)
        printf("Class: A\n");
    else if (a == 127)
        printf("Class: A\n");
    else if (a >= 128 && a <= 191)
        printf("Class: B\n");
    else if (a >= 192 && a <= 223)
        printf("Class: C\n");
    else if (a >= 224 && a <= 239)
        printf("Class: D\n");
    else if (a >= 240 && a <= 255)
        printf("Class: E\n");
    else
        printf("Class: Not Defined\n");

    // Find IP Type
    if (a == 0 && b == 0 && c == 0 && d == 0)
    {
        printf("This Host Address\n");
    }
    else if (a == 255 && b == 255 && c == 255 && d == 255)
    {
        printf("Broadcast Address\n");
    }
    else if (a == 127)
    {
        printf("Loopback Address\n");
    }
    else if (a == 10 ||
            (a == 172 && b >= 16 && b <= 31) ||
            (a == 192 && b == 168))
    {
        printf("Private Address\n");
    }
    else if (a >= 224 && a <= 239)
    {
        printf("Multicast Address\n");
    }
    else if (a >= 240 && a <= 254)
    {
        printf("Reserved Address\n");
    }
    else
    {
        printf("Public Address\n");
    }

    return 0;
}








Class	First Octet Range	            Type
A	    1–126 (also 127 in your code)	Unicast
B	    128–191	                        Unicast
C	    192–223	                        Unicast
D	    224–239	                        Multicast
E	    240–255	                        Reserved / Experimental








// IP Type	    C condition
// This Host	a==0 && b==0 && c==0 && d==0
// Broadcast	a==255 && b==255 && c==255 && d==255
// Loopback	    a==127
// Private A	a==10
// Private B	a==172 && b>=16 && b<=31
// Private C	a==192 && b==168
// Multicast	a>=224 && a<=239
// Reserved	    a>=240 && a<=254
// Public	    else