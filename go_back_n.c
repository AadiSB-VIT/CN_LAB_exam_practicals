// Write a program to simulate Go back N  Mode of Sliding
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
    int expected = 1;
    int dropped = 0;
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

    // Receive total frames and lost frame number
    recv(c, &n, sizeof(n), MSG_WAITALL);
    recv(c, &lost, sizeof(lost), MSG_WAITALL);

    printf("\nReceiver ready!\n");

    while (expected <= n)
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

        // Accept only expected frame
        else if (frame == expected)
        {
            printf("Frame %d accepted\n", frame);
            expected++;
        }

        // Reject out-of-order frame
        else
        {
            printf("Frame %d rejected! Expected Frame %d\n", frame, expected);
        }

        // Send cumulative acknowledgement
        ack = expected;

        send(c, &ack, sizeof(ack), 0);

        printf("Sending ACK %d\n", ack);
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
    int newbase;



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

    // Go-Back-N
    while (base <= n)
    {
        end = base + w - 1;

        if (end > n)
        {
            end = n;
        }

        // Retransmit until the current window is acknowledged
        while (base <= end)
        {
            printf("\nSending window from Frame %d to Frame %d\n", base, end);

            // Send frames
            for (j = base; j <= end; j++)
            {
                frame = j;

                printf("Sending Frame %d\n", frame);

                send(s, &frame, sizeof(frame), 0);
            }

            newbase = base;

            // Receive acknowledgements
            for (j = base; j <= end; j++)
            {
                recv(s, &ack, sizeof(ack), MSG_WAITALL);

                printf("Received ACK %d\n", ack);

                if (ack > newbase)
                {
                    newbase = ack;
                }
            }

            // Check whether retransmission is required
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








    //  while (base <= n)
    //     while (base <= end)
    //         for (j = base; j <= end; j++)
    //         for (j = base; j <= end; j++)
    //             if (ack > newbase)
    //  if (newbase == base)
    //         {
    //             printf("\nNo new acknowledgement received!\n");
    //             printf("Retransmitting from Frame %d\n", base);
    //         }
    //         else if (newbase <= end)
    //         {
    //             printf("\nFrame %d was lost!\n", newbase);
    //             printf("Go-Back-N: Retransmitting from Frame %d to Frame %d\n",
    //                    newbase, end);

    //             base = newbase;
    //         }
    //         else
    //         {
    //             // Entire window acknowledged
    //             base = end + 1;
    //         }
































// server
// Code flow – Remember in this order
// 1. Create socket – socket()
// 2. Set address – IP, port 8080
// 3. Bind – Attach socket to address
// 4. Listen – Wait for client
// 5. Accept – Accept client connection
// 6. Receive information – Total frames (n) and lost frame (lost)
// 7. Initialize expected = 1 and dropped = 0
// 8. Receive frames – Receive one frame at a time.
// 9. Check each frame:
//    - If frame == lost && dropped == 0:
//        Simulate frame loss.
//        Set dropped = 1.
//    - Else if frame == expected:
//        Accept frame.
//        Increment expected.
//    - Else:
//        Reject out-of-order frame.

// 10. Update ACK – ack = expected
//     ACK indicates the next expected frame
// 11. Send ACK – Send cumulative ACK to client.
// 12. Repeat – Continue until expected > n.
// 13. Close sockets.







// client
// Code flow – Remember in this order
// 1. Create socket – socket()
// 2. Set server address – IP and port 8080
// 3. Connect – Connect to server.
// 4. Take input – Total frames (n), window size (w),
//    and lost frame (lost).
// 5. Send information – Send n and lost to server.
// 6. Initialize base = 1.
// 7. Calculate window – end = base + w - 1.
//    If end > n, set end = n.
// 8. Send frames – Send all frames from base to end.
// 9. Initialize newbase = base.
// 10. Receive ACKs – Receive one ACK for each sent frame.
// 11. Update newbase:
//     - If ack > newbase, set newbase = ack.
//     - Keep the highest cumulative ACK.
// 12. Check acknowledgement:
//     - If newbase == base:
//         No progress; retransmit from base.
//     - Else if newbase <= end:
//         Frames from newbase to end are retransmitted.
//         Set base = newbase.
//     - Else:
//         Entire window acknowledged.
//         Set base = end + 1.
// 13. Repeat – Continue until base > n.
// 14. Close socket.








