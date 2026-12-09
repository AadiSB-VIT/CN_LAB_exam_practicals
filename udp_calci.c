// Write a program using UDP
// socket for wired/wireless network for Arithmetic Calculator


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

    float a, b, result;
    char op;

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

    // 7. Perform calculation
    sscanf(msg, "%f %c %f", &a, &op, &b);

    if (op == '+')
        result = a + b;
    else if (op == '-')
        result = a - b;
    else if (op == '*')
        result = a * b;
    else if (op == '/')
    {
        if (b == 0)
        {
            strcpy(msg, "Division by zero not possible");
            sendto(s, msg, strlen(msg) + 1, 0,
                   (struct sockaddr *)&client, len);
            close(s);
            return 0;
        }
        result = a / b;
    }
    else
    {
        strcpy(msg, "Invalid operator");
        sendto(s, msg, strlen(msg) + 1, 0,
               (struct sockaddr *)&client, len);
        close(s);
        return 0;
    }

    // 8. Send result
    sprintf(msg, "Result = %.2f", result);

    sendto(s, msg, strlen(msg) + 1, 0,
           (struct sockaddr *)&client, len);

    printf("Result sent: %s\n", msg);

    // 9. Close socket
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

    float a, b;
    char op;

    // 1. Create socket
    s = socket(AF_INET, SOCK_DGRAM, 0);

    // 2. Configure server address
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    len = sizeof(server);

    // 3. Enter calculation
    printf("Enter first number: ");
    scanf("%f", &a);

    printf("Enter operator (+, -, *, /): ");
    scanf(" %c", &op);

    printf("Enter second number: ");
    scanf("%f", &b);

    // 4. Send message
    sprintf(msg, "%.2f %c %.2f", a, op, b);

    sendto(s, msg, strlen(msg) + 1, 0,
           (struct sockaddr *)&server, len);

    printf("Message sent: %s\n", msg);

    // 5. Receive result
    n = recvfrom(s, msg, sizeof(msg) - 1, 0,
                 (struct sockaddr *)&server, &len);

    // 6. End the string
    if (n > 0)
        msg[n] = '\0';
    else
        msg[0] = '\0';

    // 7. Display result
    printf("Message received: %s\n", msg);

    // 8. Close socket
    close(s);

    return 0;
}

