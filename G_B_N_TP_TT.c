Write a program to simulate Go Back N sliding window protocol. Read input Tt and Tp. Display Timers and total time in each sender and Receivers window. 


//sender


#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int s, c;
    int n, w, lost;
    int frame, ack;
    int expected = 1;
    int dropped = 0;
    int count, i, len;

    float Tt, Tp, total;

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
    recv(c, &w, sizeof(w), MSG_WAITALL);
    recv(c, &lost, sizeof(lost), MSG_WAITALL);
    recv(c, &Tt, sizeof(Tt), MSG_WAITALL);
    recv(c, &Tp, sizeof(Tp), MSG_WAITALL);

    printf("\nReceiver ready!\n");

    while (expected <= n)
    {
        // Receive number of frames in window
        recv(c, &count, sizeof(count), MSG_WAITALL);

        printf("\n--- RECEIVER WINDOW ---\n");

        for (i = 0; i < count; i++)
        {
            // Receive frame
            recv(c, &frame, sizeof(frame), MSG_WAITALL);

            printf("\nReceived Frame %d\n", frame);

            // Simulate frame loss only once
            if (frame == lost && dropped == 0)
            {
                printf("Frame %d lost!\n", frame);
                dropped = 1;
            }

            // Accept expected frame
            else if (frame == expected)
            {
                printf("Frame %d accepted\n", frame);
                expected++;
            }

            // Reject out-of-order frame
            else
            {
                printf("Frame %d rejected! Expected Frame %d\n",
                       frame, expected);
            }

            // Send cumulative ACK
            ack = expected;

            send(c, &ack, sizeof(ack), 0);

            printf("Sending ACK %d\n", ack);
        }

        // Receiver timing
        total = count * Tt;

        printf("\nReceiver Timer = %.2f seconds\n", Tt);
        printf("Receiver Window Time = %.2f seconds\n", total);
        printf("Total Arrival Time = %.2f seconds\n", Tp + total);
    }

    printf("\nAll frames received successfully!\n");

    close(c);
    close(s);

    return 0;
}




















//client

#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int s;
    int n, w, lost;
    int frame, ack;
    int base = 1;
    int end, j, count;
    int newbase;

    float Tt, Tp, total, timer;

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

    // Send information to server
    send(s, &n, sizeof(n), 0);
    send(s, &w, sizeof(w), 0);
    send(s, &lost, sizeof(lost), 0);
    send(s, &Tt, sizeof(Tt), 0);
    send(s, &Tp, sizeof(Tp), 0);

    // Go-Back-N
    while (base <= n)
    {
        end = base + w - 1;

        if (end > n)
        {
            end = n;
        }

        // Retransmit if required
        while (base <= end)
        {
            count = end - base + 1;

            printf("\n--- SENDER WINDOW ---\n");
            printf("Sending window from Frame %d to Frame %d\n",
                   base, end);

            // Send number of frames
            send(s, &count, sizeof(count), 0);

            // Send frames
            for (j = base; j <= end; j++)
            {
                frame = j;

                printf("Sending Frame %d\n", frame);

                send(s, &frame, sizeof(frame), 0);
            }

            // Sender timer
            timer = Tt + 2 * Tp;

            // Receive acknowledgements
            newbase = base;

            for (j = base; j <= end; j++)
            {
                recv(s, &ack, sizeof(ack), MSG_WAITALL);

                printf("Received ACK %d\n", ack);

                if (ack > newbase)
                {
                    newbase = ack;
                }
            }

            // Total window time
            total = count * Tt + 2 * Tp;

            printf("\nSender Timer = %.2f seconds\n", timer);
            printf("Sender Window Time = %.2f seconds\n", total);

            // Check retransmission
            if (newbase == base)
            {
                printf("\nNo new acknowledgement received!\n");
                printf("Retransmitting from Frame %d\n", base);
            }
            else if (newbase <= end)
            {
                printf("\nFrame %d was lost!\n", newbase);

                printf("Go-Back-N: Retransmitting from Frame %d to Frame %d\n",
                       newbase, end);

                base = newbase;
            }
            else
            {
                // Entire window acknowledged
                base = end + 1;
            }
        }
    }

    printf("\nAll frames sent successfully!\n");

    close(s);

    return 0;
}



