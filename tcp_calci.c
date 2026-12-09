// c. Calculator
// (Arithmetic) 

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

    // 6. Keep receiving requests
    while (1)
    {
        n = recv(c, msg, sizeof(msg) - 1, 0);

        if (n <= 0)
            break;

        msg[n] = '\0';

        int choice;
        float a, b, result;

        sscanf(msg, "%d %f %f", &choice, &a, &b);

        // 7. Perform calculation
        if (choice == 1)
        {
            result = a + b;
        }
        else if (choice == 2)
        {
            result = a - b;
        }
        else if (choice == 3)
        {
            result = a * b;
        }
        else if (choice == 4)
        {
            if (b == 0)
            {
                strcpy(msg, "Cannot divide by zero!");
                send(c, msg, strlen(msg) + 1, 0);
                continue;
            }
            result = a / b;
        }
        else if (choice == 5)
        {
            strcpy(msg, "END");
            send(c, msg, strlen(msg) + 1, 0);
            break;
        }
        else
        {
            strcpy(msg, "Invalid choice!");
            send(c, msg, strlen(msg) + 1, 0);
            continue;
        }

        // 8. Send result
        sprintf(msg, "Result = %.2f", result);
        send(c, msg, strlen(msg) + 1, 0);
    }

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

    printf("Connected to server!\n");

    // 4. Keep sending requests
    while (1)
    {
        int choice;
        float a, b;

        printf("\n--- ARITHMETIC CALCULATOR ---\n");
        printf("1. Addition\n");
        printf("2. Subtraction\n");
        printf("3. Multiplication\n");
        printf("4. Division\n");
        printf("5. End\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 5)
        {
            sprintf(msg, "%d 0 0", choice);
            send(s, msg, strlen(msg) + 1, 0);

            printf("Connection ended!\n");
            break;
        }

        if (choice < 1 || choice > 5)
        {
            printf("Invalid choice!\n");
            continue;
        }

        printf("Enter first number: ");
        scanf("%f", &a);

        printf("Enter second number: ");
        scanf("%f", &b);

        // 5. Send request
        sprintf(msg, "%d %f %f", choice, a, b);
        send(s, msg, strlen(msg) + 1, 0);

        // 6. Receive result
        n = recv(s, msg, sizeof(msg) - 1, 0);

        if (n > 0)
        {
            msg[n] = '\0';
            printf("Server reply: %s\n", msg);
        }
        else
        {
            printf("Server disconnected!\n");
            break;
        }
    }

    // 7. Close socket
    close(s);

    return 0;
}
