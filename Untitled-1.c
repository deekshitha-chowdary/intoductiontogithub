#include <stdio.h>
#include <string.h>

#define MAX_ROUTES 100
#define MAX_ROUTE_ID_LEN 10
#define MAX_LOCATION_LEN 50

typedef struct {
    char route_id[MAX_ROUTE_ID_LEN];
    char starting_point[MAX_LOCATION_LEN];
    char ending_point[MAX_LOCATION_LEN];
    int traffic_density;
} Route;

Route routes[MAX_ROUTES];
int route_count = 0;
void swap(Route* a, Route* b) {
    Route temp = *a;
    *a = *b;
    *b = temp;
}

void quick_sort(Route arr[], int low, int high) {
    if (low < high) {
        int pivot = arr[high].traffic_density;
        int i = low - 1;
        for (int j = low; j < high; j++) {
            if (arr[j].traffic_density <= pivot) {
                i++;
                swap(&arr[i], &arr[j]);
            }
        }
        swap(&arr[i + 1], &arr[high]);
        quick_sort(arr, low, i);
        quick_sort(arr, i + 2, high);
    }
}
void add_route() {
    if (route_count >= MAX_ROUTES) {
        printf("Route list is full!\n");
        return;
    }

    Route new_route;
    printf("Enter Route ID (max %d characters): ", MAX_ROUTE_ID_LEN - 1);
    scanf("%9s", new_route.route_id);  
    printf("Enter Starting Point (max %d characters): ", MAX_LOCATION_LEN - 1);
    scanf(" %[^\n]", new_route.starting_point);
    printf("Enter Ending Point (max %d characters): ", MAX_LOCATION_LEN - 1);
    scanf(" %[^\n]", new_route.ending_point);

    do {
        printf("Enter Traffic Density (1-10): ");
        if (scanf("%d", &new_route.traffic_density) != 1 || 
            new_route.traffic_density < 1 || 
            new_route.traffic_density > 10) {
            printf("Invalid input. Please enter a number between 1 and 10.\n");
            while (getchar() != '\n'); 
        } else {
            break;
        }
    } while (1);

    routes[route_count++] = new_route;
    printf("Route %s added.\n", new_route.route_id);
}

void display_routes() {
    if (route_count == 0) {
        printf("No routes available.\n");
        return;
    }

    printf("\nRoutes sorted by traffic density:\n");
    for (int i = 0; i < route_count; i++) {
        printf("Route ID: %s, %s to %s, Traffic Density: %d\n",
               routes[i].route_id, routes[i].starting_point,
               routes[i].ending_point, routes[i].traffic_density);
    }
}

void user_interface() {
    int choice;
    while (1) {
        printf("\nMenu:\n");
        printf("1. Add route\n");
        printf("2. Sort routes\n");
        printf("3. Display routes\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n');  // Clear invalid input
            continue;
        }

        switch (choice) {45
            case 1:
                add_route();
                break;
            case 2:
                quick_sort(routes, 0, route_count - 1);
                printf("Routes sorted.\n");
                break;
            case 3:
                display_routes();
                break;
            case 4:
                printf("Exiting...\n");
                return;
            default:
                printf("Invalid choice. Please select a valid option.\n");
        }
    }
}

int main() {
    user_interface();
    return 0;
}
[