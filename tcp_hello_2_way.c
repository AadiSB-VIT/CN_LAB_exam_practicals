// server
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

    // 1. Create socket
    s = socket(AF_INET, SOCK_STREAM, 0);

    // 2. Set server address
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    // 3. Bind socket
    bind(s, (struct sockaddr *)&server, sizeof(server));

    // 4. Listen for client
    listen(s, 1);

    printf("Server waiting...\n");

    // 5. Accept client connection
    c = accept(s, NULL, NULL);

    printf("Client connected!\n");

    // 6. Receive message
    n = recv(c, msg, sizeof(msg) - 1, 0);

    // 7. End the string
    if (n > 0)
        msg[n] = '\0';
    else
        msg[0] = '\0';

    // 8. Display message
    printf("Message received: %s\n", msg);

    // 9. Send reply
    strcpy(msg, "Hello Client!");
    send(c, msg, strlen(msg) + 1, 0);

    // 10. Close sockets
    close(c);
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
    int s;
    struct sockaddr_in server;
    char msg[100];

    // 1. Create socket
    s = socket(AF_INET, SOCK_STREAM, 0);

    // 2. Configure server address
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // 3. Connect to server
    connect(s, (struct sockaddr *)&server, sizeof(server));

    // 4. Send message
    strcpy(msg, "Hello Server!");
    send(s, msg, strlen(msg) + 1, 0);

    printf("Message sent: %s\n", msg);

    // 5. Receive reply
    int n;
    n = recv(s, msg, sizeof(msg) - 1, 0);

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

