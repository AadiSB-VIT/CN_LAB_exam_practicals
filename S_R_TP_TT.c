// Write a program to simulate Selective Repeat Modes of Sliding Window Protocol in peer
// to-peer mode.  Read input Tt and Tp. Display Timers and total time in each sender and 
// Receivers window. 



// server
// Write a program to simulate Selective Repeat Mode of Sliding
// Window Protocol in peer-to-peer mode

// SERVER (RECEIVER)

#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int s, c;
    int n, lost;
    int frame, ack;
    int received[101] = {0};
    int expected = 1;
    int dropped = 0;
    int count, i;
    int len, window = 0;

    float Tt, Tp;
    float timer, windowTime, totalTime = 0;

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

    timer = Tt + 2 * Tp;

    printf("\nTimer for each frame = %.2f ms\n", timer);

    while (1)
    {
        // Receive number of frames
        recv(c, &count, sizeof(count), MSG_WAITALL);

        if (count == 0)
        {
            break;
        }

        window++;

        printf("\n========== RECEIVER WINDOW %d ==========\n", window);

        windowTime = count * Tt + Tp;

        // Receive frames
        for (i = 1; i <= count; i++)
        {
            recv(c, &frame, sizeof(frame), MSG_WAITALL);

            printf("\nReceived Frame %d\n", frame);

            // Simulate frame loss only once
            if (frame == lost && dropped == 0)
            {
                printf("Frame %d lost! Sending NACK\n", frame);

                dropped = 1;
                ack = -frame;
            }

            else
            {
                // Check duplicate frame
                if (received[frame] == 1)
                {
                    printf("Frame %d rejected! Duplicate frame\n", frame);
                }

                else
                {
                    // Accept and store frame
                    received[frame] = 1;

                    if (frame == expected)
                    {
                        printf("Frame %d accepted\n", frame);
                    }
                    else
                    {
                        printf("Frame %d accepted and buffered (out of order)\n", frame);
                    }

                    // Update expected frame
                    while (expected <= n && received[expected] == 1)
                    {
                        expected++;
                    }
                }

                // Send individual ACK
                ack = frame;
            }

            if (ack < 0)
            {
                printf("Sending NACK %d\n", -ack);
            }
            else
            {
                printf("Sending ACK %d\n", ack);
            }

            send(c, &ack, sizeof(ack), 0);
        }

        printf("\nReceiver Window Time = %.2f ms\n", windowTime);

        totalTime = totalTime + windowTime;

        printf("Total Receiver Time = %.2f ms\n", totalTime);
    }

    printf("\nAll frames received successfully!\n");

    printf("Total Receiver Time = %.2f ms\n", totalTime);

    close(c);
    close(s);

    return 0;
}




















// client

// CLIENT (SENDER)

#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int s;
    int n, w, lost;
    int frame, ack;
    int base = 1;
    int end, j;
    int count;
    int window = 0;

    int acked[101] = {0};

    float Tt, Tp;
    float timer, windowTime, totalTime = 0;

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

    // Enter window size
    printf("Enter window size: ");
    scanf("%d", &w);

    // Enter lost frame
    printf("Enter frame to simulate loss (0 for no loss): ");
    scanf("%d", &lost);

    // Enter transmission and propagation time
    printf("Enter Tt (Transmission Time): ");
    scanf("%f", &Tt);

    printf("Enter Tp (Propagation Time): ");
    scanf("%f", &Tp);

    // Calculate timer
    timer = Tt + 2 * Tp;

    printf("\nTimer for each frame = %.2f ms\n", timer);

    // Send information to server
    send(s, &n, sizeof(n), 0);
    send(s, &lost, sizeof(lost), 0);
    send(s, &Tt, sizeof(Tt), 0);
    send(s, &Tp, sizeof(Tp), 0);

    // Selective Repeat
    while (base <= n)
    {
        end = base + w - 1;

        if (end > n)
        {
            end = n;
        }

        window++;

        printf("\n========== SENDER WINDOW %d ==========\n", window);

        printf("Window from Frame %d to Frame %d\n", base, end);

        count = 0;

        // Count unacknowledged frames
        for (j = base; j <= end; j++)
        {
            if (acked[j] == 0)
            {
                count++;
            }
        }

        // Send number of frames
        send(s, &count, sizeof(count), 0);

        // Send only unacknowledged frames
        for (j = base; j <= end; j++)
        {
            if (acked[j] == 0)
            {
                frame = j;

                printf("\nSending Frame %d\n", frame);

                printf("Timer for Frame %d = %.2f ms\n", frame, timer);

                send(s, &frame, sizeof(frame), 0);
            }
        }

        // Calculate sender window time
        windowTime = count * Tt + 2 * Tp;

        // Receive ACK or NACK
        for (j = 1; j <= count; j++)
        {
            recv(s, &ack, sizeof(ack), MSG_WAITALL);

            if (ack < 0)
            {
                printf("\nReceived NACK %d\n", -ack);

                acked[-ack] = 0;
            }
            else
            {
                printf("\nReceived ACK %d\n", ack);

                acked[ack] = 1;
            }
        }

        printf("\nSender Window Time = %.2f ms\n", windowTime);

        totalTime = totalTime + windowTime;

        printf("Total Sender Time = %.2f ms\n", totalTime);

        // Move window forward
        while (base <= n && acked[base] == 1)
        {
            base++;
        }

        // Show retransmission
        if (base <= n)
        {
            printf("\nNext window starts from Frame %d\n", base);
        }
    }

    // Tell server transmission is complete
    count = 0;
    send(s, &count, sizeof(count), 0);

    printf("\nAll frames sent successfully!\n");

    printf("Total Sender Time = %.2f ms\n", totalTime);

    close(s);

    return 0;
}