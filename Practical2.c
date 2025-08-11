#include <stdio.h>
#include <math.h>
#include <string.h>

#define MAX 10
#define INF 1e9

typedef struct{
    char name[50];
    double lat;
    double lon;
} City;

City cities[MAX];
double cost[MAX][MAX];
int nearArr[MAX];

double euclidean(double lat1, double lon1, double lat2, double lon2){
    double dx = lat1 - lat2;
    double dy = lon1 - lon2;
    return sqrt(dx * dx + dy * dy);
}

int main(){
    int n;
    printf("Enter number of cities (4-6): ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++){
        printf("Enter name, latitude, longitude for city %d: ", i + 1);
        scanf("%s %lf %lf", cities[i].name, &cities[i].lat, &cities[i].lon);
    }

    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            if (i == j) cost[i][j] = INF;
            else cost[i][j] = euclidean(cities[i].lat, cities[i].lon, cities[j].lat, cities[j].lon);
        }
    }

    double min = INF;
    int u = -1, v = -1;
    for (int i = 0; i < n; i++){
        for (int j = i + 1; j < n; j++){
            if (cost[i][j] < min){
                min = cost[i][j];
                u = i;
                v = j;
            }
        }
    }

    printf("\nEdges in MST:\n");
    printf("%s - %s : %.4lf\n", cities[u].name, cities[v].name, cost[u][v]);
    double totalCost = cost[u][v];

    nearArr[u] = 0;
    nearArr[v] = 0;

    for (int i = 0; i < n; i++){
        if (i != u && i != v){
            if (cost[i][u] < cost[i][v])
                nearArr[i] = u;
            else
                nearArr[i] = v;
        }
    }

    for (int edges = 1; edges < n - 1; edges++){
        min = INF;
        int k = -1;

        for (int i = 0; i < n; i++){
            if (nearArr[i] != 0 && cost[i][nearArr[i]] < min){
                min = cost[i][nearArr[i]];
                k = i;
            }
        }

        printf("%s - %s : %.4lf\n", cities[k].name, cities[nearArr[k]], cost[k][nearArr[k]]);
        totalCost += cost[k][nearArr[k]];
        nearArr[k] = 0;

        for (int i = 0; i < n; i++){
            if (nearArr[i] != 0 && cost[i][k] < cost[i][nearArr[i]]){
                nearArr[i] = k;
            }
        }
    }

    printf("\nTotal cost of MST: %.4lf\n", totalCost);

    return 0;
}