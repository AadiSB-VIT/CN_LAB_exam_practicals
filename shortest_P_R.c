// Write a program to implement: a. Network Routing: Shortest path routing



#include <stdio.h>

int main()
{
    int n, i, j, source;
    int cost[10][10], distance[10];
    int visited[10], min, next;

    printf("Enter number of routers: ");
    scanf("%d", &n);

    printf("Enter cost matrix:\n");

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            scanf("%d", &cost[i][j]);
        }
    }

    printf("Enter source router (0 to %d): ", n-1);
    scanf("%d", &source);

    for(i = 0; i < n; i++)
    {
        distance[i] = cost[source][i];
        visited[i] = 0;
    }

    distance[source] = 0;
    visited[source] = 1;

    for(i = 1; i < n; i++)
    {
        min = 999;
        next = -1;

        for(j = 0; j < n; j++)
        {
            if(visited[j] == 0 && distance[j] < min)
            {
                min = distance[j];
                next = j;
            }
        }

        if(next == -1)
            break;

        visited[next] = 1;

        for(j = 0; j < n; j++)
        {
            if(visited[j] == 0 && cost[next][j] != 999)
            {
                if(distance[next] + cost[next][j] < distance[j])
                {
                    distance[j] = distance[next] + cost[next][j];
                }
            }
        }
    }

    printf("\nShortest distances from Router %d:\n", source);

    for(i = 0; i < n; i++)
    {
        printf("Router %d = %d\n", i, distance[i]);
    }

    return 0;
}
