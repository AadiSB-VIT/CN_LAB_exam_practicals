// Write a program using UDP
// socket to swap two numbers

// Server

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int s;
    int n;
    char msg[100];
    struct sockaddr_in server, client;
    socklen_t len;

    int a, b, temp;

    // 1. Create socket
    s = socket(AF_INET, SOCK_DGRAM, 0);

    // 2. Set server address
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    // 3. Bind socket
    bind(s, (struct sockaddr *)&server, sizeof(server));

    printf("Server waiting...\n");

    len = sizeof(client);

    // 4. Receive message
    n = recvfrom(s, msg, sizeof(msg) - 1, 0,
                 (struct sockaddr *)&client, &len);

    // 5. End the string
    if (n > 0)
        msg[n] = '\0';
    else
        msg[0] = '\0';

    // 6. Display message
    printf("Message received: %s\n", msg);

    // 7. Extract two numbers
    sscanf(msg, "%d %d", &a, &b);

    // 8. Swap two numbers
    temp = a;
    a = b;
    b = temp;

    // 9. Prepare swapped numbers
    sprintf(msg, "%d %d", a, b);

    // 10. Send swapped numbers
    sendto(s, msg, strlen(msg) + 1, 0,
           (struct sockaddr *)&client, len);

    printf("Swapped numbers sent: %s\n", msg);

    // 11. Close socket
    close(s);

    return 0;
}





// Write a program using UDP
// socket to swap two numbers

// Client

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int s, n;
    struct sockaddr_in server;
    char msg[100];
    socklen_t len;

    int a, b;

    // 1. Create socket
    s = socket(AF_INET, SOCK_DGRAM, 0);

    // 2. Configure server address
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    len = sizeof(server);

    // 3. Enter two numbers
    printf("Enter first number: ");
    scanf("%d", &a);

    printf("Enter second number: ");
    scanf("%d", &b);

    // 4. Prepare message
    sprintf(msg, "%d %d", a, b);

    // 5. Send message
    sendto(s, msg, strlen(msg) + 1, 0,
           (struct sockaddr *)&server, len);

    printf("Message sent: %s\n", msg);

    // 6. Receive swapped numbers
    n = recvfrom(s, msg, sizeof(msg) - 1, 0,
                 (struct sockaddr *)&server, &len);

    // 7. End the string
    if (n > 0)
        msg[n] = '\0';
    else
        msg[0] = '\0';

    // 8. Display result
    printf("Swapped numbers received: %s\n", msg);

    // 9. Close socket
    close(s);

    return 0;
}












// Write a program using TCP
// socket to swap two numbers

// Server

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int s, c;
    int n;
    char msg[100];
    struct sockaddr_in server;

    int a, b, temp;

    // 1. Create socket
    s = socket(AF_INET, SOCK_STREAM, 0);

    // 2. Set server address
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    // 3. Bind socket
    bind(s, (struct sockaddr *)&server, sizeof(server));

    // 4. Listen for client
    listen(s, 5);

    printf("Server waiting...\n");

    // 5. Accept client
    c = accept(s, NULL, NULL);

    // 6. Receive numbers
    n = recv(c, msg, sizeof(msg) - 1, 0);

    if (n > 0)
        msg[n] = '\0';
    else
        msg[0] = '\0';

    printf("Numbers received: %s\n", msg);

    // 7. Extract numbers
    sscanf(msg, "%d %d", &a, &b);

    // 8. Swap numbers
    temp = a;
    a = b;
    b = temp;

    // 9. Send swapped numbers
    sprintf(msg, "%d %d", a, b);

    send(c, msg, strlen(msg) + 1, 0);

    printf("Swapped numbers sent: %s\n", msg);

    // 10. Close sockets
    close(c);
    close(s);

    return 0;
}



















// Write a program using TCP
// socket to swap two numbers

// Client

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int s, n;
    struct sockaddr_in server;
    char msg[100];

    int a, b;

    // 1. Create socket
    s = socket(AF_INET, SOCK_STREAM, 0);

    // 2. Configure server address
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // 3. Connect to server
    connect(s, (struct sockaddr *)&server, sizeof(server));

    // 4. Enter two numbers
    printf("Enter first number: ");
    scanf("%d", &a);

    printf("Enter second number: ");
    scanf("%d", &b);

    // 5. Send numbers
    sprintf(msg, "%d %d", a, b);

    send(s, msg, strlen(msg) + 1, 0);

    printf("Numbers sent: %s\n", msg);

    // 6. Receive swapped numbers
    n = recv(s, msg, sizeof(msg) - 1, 0);

    // 7. End the string
    if (n > 0)
        msg[n] = '\0';
    else
        msg[0] = '\0';

    // 8. Display swapped numbers
    sscanf(msg, "%d %d", &a, &b);

    printf("After swapping:\n");
    printf("First number = %d\n", a);
    printf("Second number = %d\n", b);

    // 9. Close socket
    close(s);

    return 0;
}