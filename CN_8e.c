// Write a program using UDP Sockets to enable file transfer (Video) between two machines.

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
    FILE *fp;

    // 1. Create socket
    s = socket(AF_INET, SOCK_DGRAM, 0);

    // 2. Set server address
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    // 3. Bind socket
    bind(s, (struct sockaddr *)&server, sizeof(server));

    printf("Server waiting...\n");

    // 4. Open file
    fp = fopen("received_video.mp4", "wb");

    len = sizeof(client);

    // 5. Receive file data
    while (1)
    {
        n = recvfrom(s, msg, sizeof(msg), 0,
                     (struct sockaddr *)&client, &len);

        // 6. Stop when empty packet is received
        if (n == 0)
            break;

        // 7. Write data into file
        fwrite(msg, 1, n, fp);
    }

    printf("Video received successfully!\n");

    // 8. Close file and socket
    fclose(fp);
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
    FILE *fp;

    // 1. Create socket
    s = socket(AF_INET, SOCK_DGRAM, 0);

    // 2. Configure server address
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    len = sizeof(server);

    // 3. Open video file
    fp = fopen("video.mp4", "rb");

    // 4. Read and send video data
    while ((n = fread(msg, 1, sizeof(msg), fp)) > 0)
    {
        sendto(s, msg, n, 0,
               (struct sockaddr *)&server, len);
    }

    // 5. Send empty packet to end transfer
    sendto(s, msg, 0, 0,
           (struct sockaddr *)&server, len);

    printf("Video sent successfully!\n");

    // 6. Close file and socket
    fclose(fp);
    close(s);

    return 0;
}
