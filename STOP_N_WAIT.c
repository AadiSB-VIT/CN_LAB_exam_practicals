// Write a program to simulate Stop & wait and Stop & wait ARQ. Read input Tt and Tp. 
// Display Timers and total time in each sender and Receivers window.

// server

// Stop and Wait Protocol
// Server (Receiver)


// Stop and Wait Protocol
// Server (Receiver)

#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int s, c;
    int n, frame, ack;
    int i;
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

    // Receive total frames
    recv(c, &n, sizeof(n), MSG_WAITALL);

    printf("\nReceiver ready!\n");

    // Stop and Wait
    for (i = 1; i <= n; i++)
    {
        // Receive frame
        recv(c, &frame, sizeof(frame), MSG_WAITALL);

        printf("\nReceived Frame %d\n", frame);

        printf("Frame accepted\n");

        // Send ACK
        ack = frame;

        printf("Sending ACK %d\n", ack);

        send(c, &ack, sizeof(ack), 0);
    }

    printf("\nAll frames received successfully!\n");

    close(c);
    close(s);

    return 0;
}














// client


// Stop and Wait Protocol
// Client (Sender)

#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int s;
    int n, frame, ack;
    int i;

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

    // Send total frames
    send(s, &n, sizeof(n), 0);

    // Stop and Wait
    for (i = 1; i <= n; i++)
    {
        frame = i;

        printf("\nSending Frame %d\n", frame);

        // Send frame
        send(s, &frame, sizeof(frame), 0);

        // Wait for ACK
        recv(s, &ack, sizeof(ack), MSG_WAITALL);

        if (ack == frame)
        {
            printf("ACK %d received\n", ack);
        }
    }

    printf("\nAll frames sent successfully!\n");

    close(s);

    return 0;
}











// server
// 1. Create socket – socket()
// 2. Set address – IP, port 8080.
// 3. Bind – Attach socket to address.
// 4. Listen – Wait for client.
// 5. Accept – Accept client connection.
// 6. Receive information – Total frames (n).
// 7. Receive frame – Receive one frame at a time.
// 8. Accept frame – Display received frame.
// 9. Send ACK – Send ACK for received frame.
// 10. Repeat – Receive next frame until all n frames arrive.
// 11. Close sockets.






// client
// 1. Create socket – socket()
// 2. Set server address – IP and port 8080.
// 3. Connect – Connect to server.
// 4. Take input – Total frames (n).
// 5. Send information – Send n to server.
// 6. Start loop – Repeat for all n frames.
// 7. Select frame – frame = i.
// 8. Send frame – Send one frame to receiver.
// 9. Wait for ACK – Receive ACK from server.
// 10. Check ACK – If ACK == frame, transmission is successful.
// 11. Repeat – Send next frame only after receiving ACK.
// 12. Close socket.




