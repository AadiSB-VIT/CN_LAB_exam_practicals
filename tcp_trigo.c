// server
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <math.h>

int main()
{
    int s, c;
    int n;
    int choice;
    float angle, result;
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

    while (1)
    {
        // 6. Receive choice
        n = recv(c, msg, sizeof(msg) - 1, 0);

        if (n <= 0)
            break;

        msg[n] = '\0';

        sscanf(msg, "%d", &choice);

        if (choice == 4)
        {
            printf("Client disconnected.\n");
            break;
        }

        // 7. Receive angle
        n = recv(c, msg, sizeof(msg) - 1, 0);

        if (n <= 0)
            break;

        msg[n] = '\0';

        sscanf(msg, "%f", &angle);

        // 8. Calculate result
        float radian = angle * 3.14159 / 180;

        if (choice == 1)
            result = sin(radian);
        else if (choice == 2)
            result = cos(radian);
        else if (choice == 3)
            result = tan(radian);
        else
            result = 999999;

        // 9. Prepare reply
        if (result == 999999)
            strcpy(msg, "Invalid choice!");
        else
            sprintf(msg, "Result = %.4f", result);

        // 10. Send reply
        send(c, msg, strlen(msg) + 1, 0);

        printf("Reply sent: %s\n", msg);
    }

    // 11. Close sockets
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
    int choice;
    float angle;
    char msg[100];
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

    while (1)
    {
        // 4. Display menu
        printf("\n--- Trigonometric Calculator ---\n");
        printf("1. Sin\n");
        printf("2. Cos\n");
        printf("3. Tan\n");
        printf("4. End\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        // 5. Send choice
        sprintf(msg, "%d", choice);
        send(s, msg, strlen(msg) + 1, 0);

        if (choice == 4)
        {
            printf("Connection ended.\n");
            break;
        }

        if (choice < 1 || choice > 4)
        {
            printf("Invalid choice!\n");
            continue;
        }

        // 6. Enter angle
        printf("Enter angle in degrees: ");
        scanf("%f", &angle);

        // 7. Send angle
        sprintf(msg, "%.2f", angle);
        send(s, msg, strlen(msg) + 1, 0);

        // 8. Receive result
        n = recv(s, msg, sizeof(msg) - 1, 0);

        if (n <= 0)
            break;

        msg[n] = '\0';

        // 9. Display result
        printf("Server reply: %s\n", msg);
    }

    // 10. Close socket
    close(s);

    return 0;
}
