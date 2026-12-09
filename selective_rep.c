// Write a program to simulate Selective Repeat Mode of Sliding
// Window Protocol in peer-to-peer mode

// server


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
    int len;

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

    // Receive total frames and lost frame
    recv(c, &n, sizeof(n), MSG_WAITALL);
    recv(c, &lost, sizeof(lost), MSG_WAITALL);

    printf("\nReceiver ready!\n");

    while (1)
    {
        // Receive number of frames
        recv(c, &count, sizeof(count), MSG_WAITALL);

        if (count == 0)
        {
            break;
        }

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
    }

    printf("\nAll frames received successfully!\n");

    close(c);
    close(s);

    return 0;
}










// client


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

    int acked[101] = {0};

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

    // Send information to server
    send(s, &n, sizeof(n), 0);
    send(s, &lost, sizeof(lost), 0);

    // Selective Repeat
    while (base <= n)
    {
        end = base + w - 1;

        if (end > n)
        {
            end = n;
        }

        printf("\nWindow from Frame %d to Frame %d\n", base, end);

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

                printf("Sending Frame %d\n", frame);

                send(s, &frame, sizeof(frame), 0);
            }
        }

        // Receive ACK or NACK
        for (j = 1; j <= count; j++)
        {
            recv(s, &ack, sizeof(ack), MSG_WAITALL);

            if (ack < 0)
            {
                printf("Received NACK %d\n", -ack);

                acked[-ack] = 0;
            }
            else
            {
                printf("Received ACK %d\n", ack);

                acked[ack] = 1;
            }
        }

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

    close(s);

    return 0;
}












// server
// Code flow – Remember in this order
// 1. Create socket – socket()
// 2. Set address – IP, port 8080
// 3. Bind – Attach socket to address
// 4. Listen – Wait for client
// 5. Accept – Accept client connection
// 6. Receive information – Total frames and lost frame
// 7. Receive batch count – Number of frames coming
// 8. Receive frames – Check each frame:
//    - If frame == lost and dropped == 0: Simulate loss and send NACK.
//    - If received[frame] == 1: Reject duplicate.
//    - Otherwise: Accept and store frame.
//    - If frame is out of order: Buffer it.
// 9. Update expected – Move to the next missing frame.
// 10. Send ACK/NACK – Send individual response.
// 11. Close sockets.











// client
// Code flow – Remember in this order
// 1. Create socket – socket()
// 2. Set server address – IP and port 8080
// 3. Connect – Connect to server.
// 4. Take input – Total frames, window size, lost frame.
// 5. Send information – Send n and lost.
// 6. Calculate window – end = base + w - 1.
// 7. Count unacknowledged frames – Count frames where acked[j] == 0.
// 8. Send count – Tell server how many frames are coming.
// 9. Send frames – Send only unacknowledged frames.
// 10. Receive ACK/NACK:
//     - Negative ACK → NACK, frame not acknowledged.
//     - Positive ACK → Mark acked[ack] = 1.
// 11. Move window – Move base forward while consecutive frames are acknowledged.
// 12. Repeat – Retransmit unacknowledged frames in the next batch.
// 13. Send count = 0 – Inform server transmission is complete.
// 14. Close socket.