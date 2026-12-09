// Write a program using UDP Socket programming to
// create Client and Server for wired/wireless to send Hello message

// server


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

    // 7. Send reply
    strcpy(msg, "Hello Client!");
    sendto(s, msg, strlen(msg) + 1, 0,
           (struct sockaddr *)&client, len);

    // 8. Close socket
    close(s);

    return 0;
}













// client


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

    // 1. Create socket
    s = socket(AF_INET, SOCK_DGRAM, 0);

    // 2. Configure server address
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    len = sizeof(server);

    // 3. Send message
    strcpy(msg, "Hello Server!");
    sendto(s, msg, strlen(msg) + 1, 0,
           (struct sockaddr *)&server, len);

    printf("Message sent: %s\n", msg);

    // 4. Receive reply
    n = recvfrom(s, msg, sizeof(msg) - 1, 0,
                 (struct sockaddr *)&server, &len);

    // 5. End the string
    if (n > 0)
        msg[n] = '\0';
    else
        msg[0] = '\0';

    // 6. Display reply
    printf("Message received: %s\n", msg);

    // 7. Close socket
    close(s);

    return 0;
}
