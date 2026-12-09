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
    FILE *fp;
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

    // 6. Open file to save received data
    fp = fopen("received.txt", "w");

    // 7. Receive file data
    while ((n = recv(c, msg, sizeof(msg), 0)) > 0)
    {
        fwrite(msg, 1, n, fp);
    }

    // 8. Close file
    fclose(fp);

    printf("File received successfully!\n");

    // 9. Close sockets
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
    int n;
    char msg[100];
    FILE *fp;
    struct sockaddr_in server;

    // 1. Create socket
    s = socket(AF_INET, SOCK_STREAM, 0);

    // 2. Configure server address
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // 3. Connect to server
    connect(s, (struct sockaddr *)&server, sizeof(server));

    printf("Connected to server!\n");

    // 4. Open file to send
    fp = fopen("send.txt", "r");

    if (fp == NULL)
    {
        printf("File not found!\n");
        close(s);
        return 0;
    }

    // 5. Read and send file data
    while ((n = fread(msg, 1, sizeof(msg), fp)) > 0)
    {
        send(s, msg, n, 0);
    }

    printf("File sent successfully!\n");

    // 6. Close file
    fclose(fp);

    // 7. Close socket
    close(s);

    return 0;
}
