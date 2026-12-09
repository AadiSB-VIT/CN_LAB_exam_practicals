// // RIP
// #include <stdio.h>

// int main()
// {
//     int n, i, j, k;
//     int cost[10][10], distance[10][10];

//     printf("Enter number of routers: ");
//     scanf("%d", &n);

//     printf("Enter cost matrix:\n");

//     for(i = 0; i < n; i++)
//     {
//         for(j = 0; j < n; j++)
//         {
//             scanf("%d", &cost[i][j]);

//             if(i == j)
//                 cost[i][j] = 0;
//         }
//     }

//     // Copy cost matrix into distance matrix

//     for(i = 0; i < n; i++)
//     {
//         for(j = 0; j < n; j++)
//         {
//             distance[i][j] = cost[i][j];
//         }
//     }

//     // RIP Distance Vector Algorithm

//     for(k = 0; k < n; k++)
//     {
//         for(i = 0; i < n; i++)
//         {
//             for(j = 0; j < n; j++)
//             {
//                 if(distance[i][j] > cost[i][k] + distance[k][j])
//                 {
//                     distance[i][j] = cost[i][k] + distance[k][j];
//                 }
//             }
//         }
//     }

//     // Display routing tables

//     for(i = 0; i < n; i++)
//     {
//         printf("\nRouting Table of Router %d\n", i + 1);
//         printf("Destination\tCost\n");

//         for(j = 0; j < n; j++)
//         {
//             printf("%d\t\t%d\n", j + 1, distance[i][j]);
//         }
//     }

//     return 0;
// }






























// RIP BELLMAN FORD

#include <stdio.h>

int main()
{
    int n, i, j, k;
    int cost[10][10], distance[10][10];

    printf("Enter number of routers: ");
    scanf("%d", &n);

    printf("Enter cost matrix:\n");

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            scanf("%d", &cost[i][j]);

            if(i == j)
                cost[i][j] = 0;
        }
    }

    // Copy cost matrix into distance matrix

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            distance[i][j] = cost[i][j];
        }
    }

    // Bellman-Ford Algorithm

    for(k = 0; k < n - 1; k++)
    {
        for(i = 0; i < n; i++)
        {
            for(j = 0; j < n; j++)
            {
                if(cost[i][j] != 999 &&
                   distance[i][j] > distance[i][k] + cost[k][j])
                {
                    distance[i][j] = distance[i][k] + cost[k][j];
                }
            }
        }
    }

    // Display routing tables

    for(i = 0; i < n; i++)
    {
        printf("\nRouting Table of Router %d\n", i + 1);
        printf("Destination\tCost\n");

        for(j = 0; j < n; j++)
        {
            printf("%d\t\t", j + 1);

            if(distance[i][j] == 999)
                printf("INF\n");
            else
                printf("%d\n", distance[i][j]);
        }
    }

    return 0;
}
