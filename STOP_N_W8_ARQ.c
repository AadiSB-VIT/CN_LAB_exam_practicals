// Write a program to simulate Stop & wait and Stop & wait ARQ. Read input Tt and Tp. 
// Display Timers and total time in each sender and Receivers window.

// Stop and Wait ARQ
// Server (Receiver)

#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int s, c;
    int n, lost;
    int frame, ack;
    int i;
    int len;
    int dropped = 0;

    float Tt, Tp;
    float total = 0;

    struct sockaddr_in server, client;

    // Create socket
    s = socket(AF_INET, SOCK_STREAM, 0);

    // Set server address
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    // Bind
    bind(s, (struct sockaddr *)&server, sizeof(server));

    // Listen
    listen(s, 5);

    printf("Waiting for sender...\n");

    // Accept connection
    len = sizeof(client);
    c = accept(s, (struct sockaddr *)&client, &len);

    // Receive information
    recv(c, &n, sizeof(n), MSG_WAITALL);
    recv(c, &lost, sizeof(lost), MSG_WAITALL);
    recv(c, &Tt, sizeof(Tt), MSG_WAITALL);
    recv(c, &Tp, sizeof(Tp), MSG_WAITALL);

    printf("\nReceiver ready!\n");

    // Stop and Wait ARQ
    for (i = 1; i <= n; )
    {
        // Receive frame
        recv(c, &frame, sizeof(frame), MSG_WAITALL);

        printf("\nReceived Frame %d\n", frame);

        // Simulate frame loss only once
        if (frame == lost && dropped == 0)
        {
            printf("Frame %d lost! No ACK sent\n", frame);

            dropped = 1;
        }

        else
        {
            printf("Frame %d accepted\n", frame);

            // Calculate receiver time
            total = total + Tt + Tp;

            printf("Receiver time for Frame %d = %.2f\n",
                   frame, Tt + Tp);

            // Send ACK
            ack = frame;

            printf("Sending ACK %d\n", ack);

            send(c, &ack, sizeof(ack), 0);

            i++;
        }
    }

    printf("\nAll frames received successfully!\n");

    printf("Total time at Receiver = %.2f\n", total);

    close(c);
    close(s);

    return 0;
}
















// client


// Stop and Wait ARQ
// Client (Sender)

#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/time.h>

int main()
{
    int s;
    int n, lost;
    int frame, ack;
    int i;

    float Tt, Tp;
    float timer, total = 0;

    struct timeval timeout;
    struct sockaddr_in server;

    // Create socket
    s = socket(AF_INET, SOCK_STREAM, 0);

    // Set server address
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    connect(s, (struct sockaddr *)&server, sizeof(server));

    // Enter total frames
    printf("Enter total number of frames: ");
    scanf("%d", &n);

    // Enter lost frame
    printf("Enter frame to simulate loss (0 for no loss): ");
    scanf("%d", &lost);

    // Enter transmission and propagation time
    printf("Enter Tt: ");
    scanf("%f", &Tt);

    printf("Enter Tp: ");
    scanf("%f", &Tp);

    // Send information to server
    send(s, &n, sizeof(n), 0);
    send(s, &lost, sizeof(lost), 0);
    send(s, &Tt, sizeof(Tt), 0);
    send(s, &Tp, sizeof(Tp), 0);

    // Calculate timer
    timer = Tt + 2 * Tp;

    // Stop and Wait ARQ
    for (i = 1; i <= n; i++)
    {
        frame = i;

        while (1)
        {
            printf("\nSending Frame %d\n", frame);

            // Start timer
            printf("Timer started: %.2f\n", timer);

            // Set socket timeout
            timeout.tv_sec = (int)timer;
            timeout.tv_usec = (timer - (int)timer) * 1000000;

            setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
                       &timeout, sizeof(timeout));

            // Send frame
            send(s, &frame, sizeof(frame), 0);

            // Wait for ACK
            int result = recv(s, &ack, sizeof(ack), MSG_WAITALL);

            if (result <= 0)
            {
                printf("Timeout! No ACK received\n");

                total = total + timer;

                printf("Retransmitting Frame %d\n", frame);
            }

            else if (ack == frame)
            {
                printf("ACK %d received\n", ack);

                total = total + timer;

                break;
            }
        }
    }

    printf("\nAll frames sent successfully!\n");

    printf("Total time at Sender = %.2f\n", total);

    close(s);

    return 0;
}
