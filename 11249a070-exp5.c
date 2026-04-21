#include <stdio.h>
int matrix[25][25], visited_cities[10], limit, cost = 0;
int tsp(int c) {
    int count, nearest_city = 999;
    int minimum = 999, temp_dist = 999;
    for(count = 0; count < limit; count++) {
        if((matrix[c][count] != 0) && (visited_cities[count] == 0)) {
            if(matrix[c][count] < minimum) {
                minimum = matrix[count][0] + matrix[c][count];
                temp_dist = matrix[c][count];
                nearest_city = count;
            }
        }
    }
    if(minimum != 999) cost += temp_dist;
    return nearest_city;
}
void minimum_cost(int city) {
    visited_cities[city] = 1;
    printf("%d ", city + 1);
    int next_city = tsp(city);
    if(next_city == 999) {
        next_city = 0;
        printf("%d", next_city + 1);
        cost += matrix[city][next_city];
        return;
    }
    minimum_cost(next_city);
}
int main() {
    printf("Enter Total Number of Cities: ");
    scanf("%d", &limit);
    printf("Enter Cost Matrix:\n");
    for(int i = 0; i < limit; i++) {
        for(int j = 0; j < limit; j++) {
            scanf("%d", &matrix[i][j]);
        }
        visited_cities[i] = 0;
    }
    printf("\nPath: ");
    minimum_cost(0);
    printf("\nMinimum Cost: %d\n", cost);
    return 0;
}
