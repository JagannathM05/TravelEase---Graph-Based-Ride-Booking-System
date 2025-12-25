//Dsa project 2024

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <float.h>
#include <windows.h>

//define constants
#define maxnode 35
#define MAX_USERS 100



//structure to store the details of the rider
typedef struct rider
{
    char rider_name[50];
    char taxi_number[20];
    char vehicle[20];
    float rider_rating;
    struct rider *next;
} RIDER;


//structure to store the vertices
typedef struct node
{
    int src;
    char src_name[30];
    int dest;
    char dest_name[30];
    float dist;
    RIDER *riders; // to create a list of riders
    struct node *next;
} NODE;


//creating a list
typedef struct list
{
    struct node *head;
} ADJACENT_LIST;


//to create a graph
typedef struct graph
{
    int no_vertices;
    ADJACENT_LIST *arr;
} GRAPH;


// user id and passcode details
struct LOGIN_DETAILS
{
    char userid[20];
    char passcode[30];
};
typedef struct LOGIN_DETAILS user;


//structure to store the userid and number of trips for the printing of top customers
typedef struct {
    char userid[20];
    int trips;
} UserEntry;


 // structure to store the travel history of a particular user
typedef struct history
{
    char userid[20];
    char src_name[20];
    char dest_name[20];
    char ridername[20];
    char vehicleno[20];
    char vehicletype[20];
    float rating;
}travel;


 //travel_history structure variable
travel record;

 //userid passcode structure variable
user login[100];

//count of login records
int login_count = 0;


void pattern2();
void pattern();
void pattern3();
void addrider(GRAPH *graph, int vertex, char rider_name[], char taxi_number[], float rider_rating,char vehicle[]);
void insert_edge(GRAPH *graph, int src, char src_name[], int dest, char dest_name[], float dist);
void display_graph(GRAPH *graph);
int find_vertex_index(GRAPH *graph, char vertex_name[]);
int min_distance(float dist[], int spt_set[]);
float dijkstra(GRAPH *graph, int src, int dest);
void print_path(int parent[], int j, GRAPH *graph);
void print_solution(float dist[], int parent[], int src, int dest, GRAPH *graph);
void displayRidersSorted(GRAPH *graph, int vertex,float distance, char userid[],char src_name[],char dest_name[]);
void quicksort(RIDER *arr, int low, int high);
int partition(RIDER *arr, int low, int high);
float rateRider(GRAPH *graph, int vertex,char riderName[]);
float calculate_cost(char vehicle_type, float total_distance);
void travelhistory(char userid[]);
int bruteForcePatternMatching(char text[],  char pattern[]);
int authenticateUser(user *users, int numUsers,char username[], char password[]);


//pattern of car abd bike to print when displaying the rider information
void pattern3()
{
    printf(" ______          \n");
    printf("/|||_\\`._      \n");
    printf("(   _    _ _\\     \n");
    printf("=`-(_)--(_)-'       \n");
    printf("\n");
    printf(" ,                    \n");
    printf(".-/c-.,::              \n");
    printf("(_)'==(_)               \n");

}


//pattern to display WELCOME TO TRAVEL EASE at the starting
void pattern()
{
printf(" _    _ _____ _     _____ ________  ___ _____     _____ _____      \n");
printf("| |  | |  __| |   /  __ \\  _  |  \\/  ||  ___|   |   _|  _  |     \n");
printf("| |  | | |__ | |   | /  \\/ | | | .  . || |__       | | | | | |     \n");
printf("| |\\| |  __|| |   | |   | | | | |\\/| ||  __|      | | | | | |     \n");
printf("\\  /\\  / |__| |___| \\__/\\ \\_/ / |  | || |__      | | \\ \\_/ /     \n");
printf(" \\/  \\/\\____/\\_____/\\____/\\___/\\_|  |_|\\____/      \\_/  \\___/      \n");
printf("                                                                     \n");
printf("                                                                     \n");
printf(" ___________  ___  _   _ _____ _          _____  ___   _____ _____ \n");
printf("|_   _| ___ \\/ _ \\| | | |  ___| |        |  ___|/ _ \\ /  ___|  ___|\n");
printf("  | | | |/ / /_\\ \\ | | | |_ | |        | |__ / /\\ \\`--.| |_  \n");
printf("  | | |    /|  _  | | | |  __|| |        |  __||  _  |`--. \\  __| \n");
printf("  | | | |\\ \\| | | \\ \\/ / |___| |___    | |__| | | |\\__/ / |__ \n");
printf("  \\_/ \\_| \\_\\_| |_/\\___/\\____/\\_____/    \\____/\\_| |_/\\____/\\____/\n");
printf("                                                                     \n");
printf("                                                                     \n");

}


//pattern to display THANK YOU at the end of the code
void pattern2()
{
    printf(" _____ _   _   ___   _   _  _   __   __   _______ _   _ \n");
    printf("|_   _| | | | / _ \\ | \\ | || | / /   \\ \\ / /  _  | | | |\n");
    printf("  | | | |_| |/ /_\\ \\| \\| || |/ /     \\ V /| | | | | | |\n");
    printf("  | | |  _  ||  _  || . ` ||    \\      \\ / | | | | | | |\n");
    printf("  | | | | | || | | || |\\  || |\\  \\     | | \\ \\_/ / |_| |\n");
    printf("  \\_/ \\_| |_/\\_| |_/\\_| \\_/\\_| \\_/     \\_/  \\___/ \\___/\n");

}


//load all the userid and passcode from the file into a structure LOGIN_DETAILS
// Implementation to load user details
void load_from_file();


//bfsm pattern matching code
int bruteForcePatternMatching(char text[],  char pattern[])
{
    //this will return the length of the userid and passcode
    int textLen = strlen(text);
    int patternLen = strlen(pattern);

    for (int i = 0; i <= textLen - patternLen; ++i)
    {
        int j;
        for (j = 0; j < patternLen; ++j)
        {
            if (text[i + j] != pattern[j])
            {
                break;
            }
        }

        if (j == patternLen)
        {
            return 1;
        }
    }

    return -1;
}


/*it is used to check if the userid and password match with the existing userid and
password which is loaded from the file to the USER_DETAILS structure*/
 int authenticateUser(user *users, int numUsers,char username[], char password[])
{
    for (int i = 0; i < numUsers; ++i)
    {
        if (bruteForcePatternMatching(users[i].userid, username) != -1 &&
            bruteForcePatternMatching(users[i].passcode, password) != -1)
        {
            return i;
        }
    }
    return -1;
}


//function to create a node in the graph
NODE *create_node(int src, char src_name[], int dest, char dest_name[], float dist)
{
    NODE *newnode;
    newnode = (NODE *)malloc(sizeof(NODE));
    newnode->src = src;
    strcpy(newnode->src_name, src_name);
    newnode->dest = dest;
    strcpy(newnode->dest_name, dest_name);
    newnode->dist = dist;
    newnode->next = NULL;
    return newnode;
}


// Function to create a new graph with the given number of vertices
GRAPH *create_graph(int no_vertices)
{
    // Allocate memory for the graph structure
    GRAPH *graph = (GRAPH *)malloc(sizeof(GRAPH));

    // Set the number of vertices in the graph
    graph->no_vertices = no_vertices;

    // Allocate memory for the array of adjacent lists
    graph->arr = (ADJACENT_LIST *)malloc(no_vertices * sizeof(ADJACENT_LIST));

    // Loop through each vertex to initialize the adjacency list
    for (int i = 0; i < no_vertices; i++)
    {
        // Allocate memory for the head node of each adjacency list
        graph->arr[i].head = (NODE *)malloc(sizeof(NODE));

        // Initialize the properties of the head node
        graph->arr[i].head->src = i; // Source vertex
        strcpy(graph->arr[i].head->src_name, ""); // Source vertex name
        graph->arr[i].head->dest = -1; // Destination vertex (initialized to -1)
        strcpy(graph->arr[i].head->dest_name, ""); // Destination vertex name
        graph->arr[i].head->dist = 0.0; // Distance (initialized to 0.0)
        graph->arr[i].head->riders = NULL; // List of riders (initialized to NULL)
        graph->arr[i].head->next = NULL; // Next node in the adjacency list (initialized to NULL)
    }

    // Return the created graph
    return graph;
}



//function to insert nodes or vertices into the graph
void insert_edge(GRAPH *graph, int src, char src_name[], int dest, char dest_name[], float dist)
{
    NODE *newnode_src, *newnode_dest;

    // Insert edge from source to destination
    newnode_src = create_node(src, src_name, dest, dest_name, dist);
    newnode_src->next = graph->arr[src].head;
    graph->arr[src].head = newnode_src;

    // Insert edge from destination to source
    newnode_dest = create_node(dest, dest_name, src, src_name, dist);
    newnode_dest->next = graph->arr[dest].head;
    graph->arr[dest].head = newnode_dest;
}


//function to display the adjacency list(graph)
void display_graph(GRAPH *graph)
{
    // Display column headers
    printf("Location            |    | Destination        \n");
    printf("--------------------|    |---------------------\n");

    for (int i = 0; i < graph->no_vertices; i++)
    {
        NODE *temp = graph->arr[i].head;

        printf("\n%-19s |   |", temp->src_name);

        while (temp != NULL)
        {
            printf("%s(%.2f)", temp->dest_name, temp->dist);
            temp = temp->next;

            if (temp != NULL)
            {
                printf(", ");
            }
        }
        printf("\n");
    }
}


//function to create a list of riders at the specific vertex or location
// Function to add a rider to a specific vertex in the graph
void addrider(GRAPH *graph, int vertex, char rider_name[], char taxi_number[], float rider_rating, char vehicle[])
{
    // Allocate memory for the new rider
    RIDER *newrider = (RIDER *)malloc(sizeof(RIDER));

    // Set the details for the new rider
    strcpy(newrider->rider_name, rider_name);
    strcpy(newrider->taxi_number, taxi_number);
    strcpy(newrider->vehicle, vehicle);
    newrider->rider_rating = rider_rating;
    newrider->next = NULL;

    // Get the head node of the adjacency list for the specified vertex
    NODE *current_node = graph->arr[vertex].head;

    // Check if there are no riders yet for this vertex
    if (current_node->riders == NULL)
    {
        // If no riders exist, set the new rider as the first rider for this vertex
        current_node->riders = newrider;
    }
    else
    {
        // If riders already exist, traverse to the end of the list and add the new rider
        RIDER *last = current_node->riders;
        while (last->next != NULL)
        {
            last = last->next;
        }
        last->next = newrider;
    }
}



//function to find the vertex number of the specific vertex name
int find_vertex_index(GRAPH *graph, char vertex_name[])
{
    for (int i = 0; i < graph->no_vertices; i++)
    {
        NODE *temp = graph->arr[i].head;
        while (temp != NULL)
        {
            if (strcmp(temp->src_name, vertex_name) == 0)
                return i;    //if match is found then return i or you can return 1
            temp = temp->next;
        }
    }
    return -1; // Vertex not found
}



//this function will return the index with the minimun distance used in dijkstra
int min_distance(float dist[], int spt_set[])
{
    float min = FLT_MAX;
    int min_index;

    for (int v = 0; v < maxnode; v++)
    {
        if (spt_set[v] == 0 && dist[v] <= min)
        {
            min = dist[v];
            min_index = v;
        }
    }

    return min_index;
}


//
void print_path(int parent[], int j, GRAPH *graph)
{
    if (parent[j] == -1)
    {
        printf("%s ", graph->arr[j].head->src_name);
        return;
    }

    print_path(parent, parent[j], graph);

    printf("--> %s ", graph->arr[j].head->src_name);
}


//this function is used to print the path of the user given source and destination
void print_solution(float dist[], int parent[], int src, int dest, GRAPH *graph)
{

    printf("-----------------------------------------------------------------------\n");
    printf("| Your Path from %s to %s will be:\n", graph->arr[src].head->src_name, graph->arr[dest].head->src_name);
    printf("| Path: ");
    print_path(parent, dest, graph);
    printf("\n| And the total Distance you will be travelling is: %.2fKM \n", dist[dest]);
    printf("-----------------------------------------------------------------------\n");

}


//function to find the shortest path from the source and the destination
float dijkstra(GRAPH *graph, int src, int dest)
{
    float dist[maxnode];
    int spt_set[maxnode];
    int parent[maxnode];
    int rcount=0;

    for (int i = 0; i < maxnode; i++)
    {
        dist[i] = FLT_MAX;
        spt_set[i] = 0;
        parent[i] = -1;
    }

    dist[src] = 0;

    for (int count = 0; count < graph->no_vertices - 1; count++)
    {
        int u = min_distance(dist, spt_set);

        spt_set[u] = 1;

        for (NODE *temp = graph->arr[u].head; temp != NULL; temp = temp->next)
        {
            int v = temp->dest;

            if (!spt_set[v] && dist[u] != FLT_MAX && dist[u] + temp->dist < dist[v])
            {
                dist[v] = dist[u] + temp->dist;
                parent[v] = u;
            }
        }
    }

      print_solution(dist, parent, src, dest, graph);
      float distance=dist[dest];

     return distance;
}


// Function to calculate the cost of the ride based on the vehicle type
// Function to calculate the cost of a ride based on the vehicle type and total distance
float calculate_cost(char vehicle_type, float total_distance)
{
    // Declare variables to store the minimum fare and rate per kilometer
    float min_fare, rate_per_km;

    // Use a switch statement to set the minimum fare and rate per kilometer based on the vehicle type
    switch (vehicle_type)
    {
        //auto
    case 'A':
        min_fare = 25;
        rate_per_km = 13;
        break;

        //bike
    case 'B':
        min_fare = 20;
        rate_per_km = 10;
        break;

        //car
    case 'C':
        min_fare = 30;
        rate_per_km = 16;
        break;

        //sedan
    case 'S':
        min_fare = 40;
        rate_per_km = 20;
        break;

        //traveller
    case 'T':
        min_fare = 50;
        rate_per_km = 25;
        break;

    default:
        // Display an error message for an invalid vehicle type and return -1
        printf("Invalid vehicle type.\n");
        return -1;
    }

    // Calculate the total cost based on the minimum fare and rate per kilometer
    // The cost is determined by applying the rate_per_km to the distance (total_distance - 2),
    // as the first 2 kilometers are covered by the minimum fare
    float total_cost = min_fare + rate_per_km * (total_distance - 2);

    // Return the calculated total cost
    return total_cost;
}

// Function to print the top customers based on the number of trips from a file
void printTopCustomers(FILE *file) {
    // Declare an array to store user entries and initialize it to zero
    UserEntry userTrips[MAX_USERS];
    memset(userTrips, 0, sizeof(userTrips)); // Initialize array to zero

    // Declare a structure to hold travel entry details
    travel entry;

    // Read travel entries from the file
    while (fscanf(file, "%s %s %s %s %s %s %f",
                  entry.userid, entry.src_name, entry.dest_name,
                  entry.ridername, entry.vehicleno, entry.vehicletype,
                  &entry.rating) == 7) {
        // Find or create an entry in the hash table
        int found = 0;
        for (int i = 0; i < MAX_USERS; i++) {
            // Check if the user entry already exists
            if (strcmp(userTrips[i].userid, entry.userid) == 0) {
                // Increment the number of trips for the existing user
                userTrips[i].trips++;
                found = 1;
                break;
            } else if (userTrips[i].userid[0] == '\0') {
                // If the entry is empty, create a new entry for the user
                strcpy(userTrips[i].userid, entry.userid);
                userTrips[i].trips = 1;
                found = 1;
                break;
            }
        }

        // Handle the case where there are too many users
        if (!found) {
            printf("Too many users. Increase MAX_USERS.\n");
            return;
        }
    }



    // Find the top 5 customers
    printf("Top 5 Customers:\n");
    for (int j = 0; j < 5; j++) {
        int maxTrips = 0;
        char topCustomer[20];

        for (int i = 0; i < MAX_USERS; i++) {
            if (userTrips[i].userid[0] != '\0' && userTrips[i].trips > maxTrips) {
                maxTrips = userTrips[i].trips;
                strcpy(topCustomer, userTrips[i].userid);
            }
        }

        if (maxTrips > 0) {
            printf("User ID %s with %d trips.\n", topCustomer, maxTrips);
            // Set the trips of the top customer to 0 to find the next one
            for (int i = 0; i < MAX_USERS; i++) {
                if (strcmp(userTrips[i].userid, topCustomer) == 0) {
                    userTrips[i].trips = 0;
                    break;
                }
            }
        } else {
            printf("No more users with travel history found.\n");
            break;
        }
    }
}



/*this function is used to display the riders in sorted manner according to the ratings
also this function is used to select which type of vehicle you want and also displays the total cost of different vehicle types
also this function is used to rate a particular rider of which the customer has selected*/
// Function to display and connect to sorted riders based on ratings
void displayRidersSorted(GRAPH *graph, int vertex, float distance, char userid[], char src_name[], char dest_name[]) {
    int riderFound = 0;  // Flag to check if a matching rider is found

    // Get the list of riders at the specified location
    RIDER *riders = graph->arr[vertex].head->riders;
    float rating;

    // Count the number of riders
    int riderCount = 0;
    RIDER *tempRider = riders;
    while (tempRider != NULL)
    {
        riderCount++;
        tempRider = tempRider->next;
    }

    // Create an array to store rider information
    RIDER *riderArray = (RIDER *)malloc(riderCount * sizeof(RIDER));
    tempRider = riders;
    int i = 0;
    while (tempRider != NULL)
     {
        riderArray[i] = *tempRider;
        tempRider = tempRider->next;
        i++;
    }

    // Quicksort the array based on rider ratings
    quicksort(riderArray, 0, riderCount - 1);

    // Display the sorted riders
    printf("\nRiders available at %s (Sorted by Ratings):\n", graph->arr[vertex].head->src_name);
    printf("%-20s %-15s %-15s %-15s\n", "Rider Name", "Taxi Number", "Rider Ratings", "Vehicle Type");

    for (int j = 0; j < riderCount; j++)
    {
        printf("%-20s %-15s %-15.2f %-15s\n",
               riderArray[j].rider_name,
               riderArray[j].taxi_number,
               riderArray[j].rider_rating,
               riderArray[j].vehicle);
        printf("----------------------------------------------------\n");
        Sleep(1000);
    }


    int vehicle;

    //variable to store the vehicle name
    char vehiclename[30];

    //variables to store the cost of each vehicle type
    /*A=auto
       C=Car
       S=Sedan
       T=traveller
       B=Bike*/
    float A, C, S, T, B;


    //function calls to store the cost of every vehicle type into their respective vehicles
    A = calculate_cost('A', distance);
    C = calculate_cost('C', distance);
    S = calculate_cost('S', distance);
    T = calculate_cost('T', distance);
    B = calculate_cost('B', distance);

    printf("\n\nSelect your vehicle type:");
    printf("\n1.AUTO      Total cost will be :%.2f\n", A);
    printf("2.CAR        Total cost will be :%.2f\n", C);
    printf("3.SEDAN      Total cost will be :%.2f\n", S);
    printf("4.TRAVELLER Total cost will be :%.2f\n", T);
    printf("5.BIKE       Total cost will be :%.2f\n", B);

    scanf("%d", &vehicle);

    switch (vehicle)
    {
        case 1: strcpy(vehiclename, "AUTO");
            break;

        case 2: strcpy(vehiclename, "CAR");
            break;

        case 3: strcpy(vehiclename, "SEDAN");
            break;

        case 4: strcpy(vehiclename, "TRAVELLER");
            break;

        case 5: strcpy(vehiclename, "BIKE");
            break;

        default: printf("Invalid choice\n");

            return;
    }

    //variable to store the ridername
    char ridername[20] = "";

    //variable to store the riders car number
    char vehicleno[20];

   //for loop which will store the ridername and the vehicle number
    for (int k = 0; k < riderCount; k++)
     {
        if (strcmp(riderArray[k].vehicle, vehiclename) == 0) {
            strcpy(ridername, riderArray[k].rider_name);
            strcpy(vehicleno, riderArray[k].taxi_number);
            riderFound = 1;  // Set the flag to indicate a match
            break;
        }
    }

    printf("\n\nConnecting to the rider..............");
    Sleep(4000);

    system("cls");

    if (riderFound)
     {
        printf("\n|-------------------------------------------\n");
        printf("|Rider name: %s\n", ridername);
        printf("|Vehicle type: %s\n", vehiclename);
        printf("|Vehicle number:%s\n\n", vehicleno);
        printf("|-------------------------------------------\n");
        int choice = 0;

        if (strcmp(vehiclename, "AUTO") == 0)
         {
            printf("\n|-----------------------------------------------\n");
            printf("|Your total amount wil be %.2f                  \n", A);
            printf("|Please pay the amount in cash or online      \n");
            printf("|Your Auto will be arriving shortly              \n");
            printf("|-----------------------------------------------\n");
            pattern3();
            Sleep(7000);
            printf("\n\nYour Auto has Arrived at your location\n");
        }

         else if (strcmp(vehiclename, "CAR") == 0)
        {
            printf("\n|-----------------------------------------------\n");
            printf("|Your total amount wil be %.2f\n", C);
            printf("|Please pay the amount in cash or online\n");
            printf("|Your Car will be arriving shortly\n");
            printf("|-----------------------------------------------\n");
            pattern3();
            Sleep(7000);
            printf("\n\n\nYour Car has Arrived at your location\n");
        }

        else if (strcmp(vehiclename, "SEDAN") == 0)
         {
            printf("\n|-----------------------------------------------\n");
            printf("|Your total amount wil be %.2f\n", S);
            printf("|Please pay the amount in cash or online\n");
            printf("|Your Sedan will be arriving shortly\n");
            printf("|-----------------------------------------------\n");
            pattern3();
            Sleep(5000);
            printf("\n\n\nYour Sedan has Arrived at your location\n");
        }

        else if (strcmp(vehiclename, "TRAVELLER") == 0)
         {
            printf("\n|-----------------------------------------------\n");
            printf("|Your total amount wil be %.2f\n", T);
            printf("|Please pay the amount in cash or online\n");
            printf("|Your Traveller will be arriving shortly\n");
            printf("|-----------------------------------------------\n");
            pattern3();
            Sleep(7000);
            printf("\n\n\nYour Traveller has Arrived at your location\n");
        }

        else if (strcmp(vehiclename, "BIKE") == 0)
         {
            printf("\n|-----------------------------------------------\n");
            printf("|Your total amount wil be %.2f\n", B);
            printf("|Please pay the amount in cash or online\n");
            printf("|Your Bike will be arriving shortly\n");
            printf("|-----------------------------------------------\n");
            pattern3();
            Sleep(7000);
            printf("\n\n\nYour Bike has Arrived at your location\n");
        }


        // Put a delay of 6 seconds
        Sleep(7000);
        system("cls");
        printf("\nYou have arrived at your destination:\n");

        printf("\nWould you like to rate %s", ridername);
        printf("\n1.YES\n2.Maybe sometime later\n");


        scanf("%d", &choice);
        switch (choice) {
            case 1:
                rating = rateRider(graph, vertex, ridername);
                break;
            case 2:
                rating = 0;
                break;
        }
    }

    else
     {
        printf("No rider found with the selected vehicle type.\n");
    }

    FILE *fp;  // Used to store the travel history
    fp = fopen("travel_history.txt", "a");

    if (fp == NULL)
     {
        printf("Error opening travel history file.\n");
        return;
    }

    fprintf(fp, "%-20s%-30s%-30s%-20s%-20s%-20s%-10.2f\n", userid, src_name, dest_name, ridername, vehiclename, vehicleno, rating);
    fprintf(fp, " \n");

    fclose(fp);

    // Free the allocated memory
    free(riderArray);
}



// Quicksort implementation
void quicksort(RIDER *arr, int low, int high) {
    if (low < high) {
        int pivot = partition(arr, low, high);
        quicksort(arr, low, pivot - 1);
        quicksort(arr, pivot + 1, high);
    }
}



// Partition function for quicksort
int partition(RIDER *arr, int low, int high) {
    RIDER pivot = arr[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (arr[j].rider_rating >= pivot.rider_rating) {
            i++;
            // Swap arr[i] and arr[j]
            RIDER temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    // Swap arr[i + 1] and arr[high] (put the pivot in its correct place)
    RIDER temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    return i + 1;
}




//this is used to load all the contents of the file ie the userid and passwords of various users
void load_from_file()
{
    FILE *fp;
    fp = fopen("LOGIN_DET.txt", "r");

    if (fp == NULL)
    {
        printf("File Not found\n");
        return;
    }

    while (!feof(fp) && login_count < 100)
    {
        fscanf(fp, "%s\t%s", login[login_count].userid, login[login_count].passcode);
        login_count++;
    }

    fclose(fp);
}



/*this function is used to change the origanl rating of the rider with the new rating given by the user
   by taking the avg of ratings
   also this function is used to create a file rider_ratings and inserts the name and rating of the rider given by the customer
   the file is then used to change the orignal ratiing of the rider with the changed rating according to the customer's rating*/
float rateRider(GRAPH *graph, int vertex,char riderName[])
{
     float userRating;
    // Get the list of riders at the specified location
    RIDER *riders = graph->arr[vertex].head->riders;

    // Search for the rider in the list
    RIDER *tempRider = riders;
    while (tempRider != NULL && strcmp(tempRider->rider_name, riderName) != 0) {
        tempRider = tempRider->next;
    }

    // Check if the rider was found
    if (tempRider != NULL)
     {
        // Ask the user to input a rating

        printf("Enter your rating (0-5) for %s: ", riderName);
        scanf("%f", &userRating);

        // Update the rider's rating (taking the average with the previous rating)
        tempRider->rider_rating = (tempRider->rider_rating + userRating) / 2;

        FILE *file = fopen("RIDER_RATINGS.txt", "a");               //used to store the rating and ridername in the file
        if (file == NULL) {
            printf("Error opening file.\n");
            return;
        }

        // Write the updated rating to the file
        fprintf(file, "%s %.2f\n", tempRider->rider_name, tempRider->rider_rating);


        fclose(file);

        printf("Thank you for rating %s!\n", riderName);
    }
     else
     {
        printf("Rider not found at %s\n", graph->arr[vertex].head->src_name);

    }

    return userRating;
}



/*this function will read the name and rating of the riders whose ratings
were changed it changes the ratings of the riders from the orignal graph*/
void read_rating_from_file(GRAPH *graph)
{
    FILE *file = fopen("rider_ratings.txt", "r");
    if (file != NULL) {
        char name[50];
        float rating;

        while (fscanf(file, "%s %f", name, &rating) == 2) {
            for (int i = 0; i < graph->no_vertices; i++) {
                RIDER *tempRider = graph->arr[i].head->riders;
                while (tempRider != NULL) {
                    if (strcmp(tempRider->rider_name, name) == 0) {
                        tempRider->rider_rating = rating;
                        break;
                    }
                    tempRider = tempRider->next;
                }
            }
        }

        fclose(file);
    } else {
        printf("Error opening file for reading.\n");
    }
}


//this function is used to store the travel history of every customer
void travelhistory(char userid[])
{
    FILE *fp;
    fp = fopen("travel_history.txt", "r");
    if (fp == NULL)
    {
        printf("Unable to open the file");
    }
    rewind(fp);
    int found=0;
    printf("%-20s%-30s%-30s%-20s%-20s%-20s%-10s\n", "Username", "Source Location", "Destination Location", "Selected Rider", "Vehicle Type","Vehicleno", "Rating Given");

    while (fscanf(fp,"%s%s%s%s%s%s%f",record.userid,record.src_name,record.dest_name,record.ridername,record.vehicletype,record.vehicleno,&record.rating)==7)
    {

        if (strcmp(record.userid, userid) == 0)
        {
            found=1;
            printf("%-20s%-30s%-30s%-20s%-20s%-20s%-10.2f\n",record.userid, record.src_name, record.dest_name,record.ridername, record.vehicletype,record.vehicleno,record.rating);
        }
    }
   if(found==0)
   {
    printf("Travel history not found for %s",userid);
   }
    fclose(fp);
}


//this function is used to print **** while entering the passcode ie typecasting
void getPassword(char password[], int max_length) {
    int i = 0;
    char ch;

    while (1) {
        ch = getch(); // Get a single character without displaying it
        if (ch == 13 || ch == 10) { // Enter key
            password[i] = '\0';
            break;
        } else if (ch == 8 && i > 0) { // Backspace key
            i--;
            printf("\b \b"); // Move the cursor back and erase the character
        } else if (i < max_length - 1) {
            password[i] = ch;
            i++;
            printf("*");
        }
    }
    printf("\n");
}

//this function is used to change the orignal graph ratings with the ratings present in the file
 void initializeriderratings(GRAPH *graph)
 {
    read_rating_from_file(graph);
 }


int main()
{
    system("cls");
    int no_vertices = 35; // Number of vertices
    GRAPH *graph = create_graph(no_vertices); // Creates a graph
     load_from_file();
     pattern();


    // Inserting the edges
    insert_edge(graph, 0, "VTU", 1, "Machhe", 4);

    insert_edge(graph, 1, "Machhe", 2, "Peeranwadi", 1);

    insert_edge(graph, 2, "Peeranwadi", 3, "Brahmanagar", 1);
    insert_edge(graph, 2, "Peeranwadi", 4, "Majgaon", 2.5);
    insert_edge(graph, 2, "Peeranwadi", 5, "Udyambagh", 3);
    insert_edge(graph, 2, "Peeranwadi", 6, "Khadarwadi", 3);

    insert_edge(graph, 3, "Brahma nagar", 4, "Majgaon", 1);
    insert_edge(graph, 4, "Majgaon", 5, "Udyambagh", 2);

    insert_edge(graph, 5, "Udyambagh", 6, "Khadarwadi", 2.6);
    insert_edge(graph, 5, "Udyambagh", 7, "Angol", 1.7);
    insert_edge(graph, 5, "Udyambagh", 8, "Thirdgate", 1.6);
    insert_edge(graph, 5, "Udyambagh", 9, "RaniChennammanagar", 1.8);
    insert_edge(graph, 5, "Udyambagh", 10, "Parwati nagar", 1.6);

    insert_edge(graph, 8, "Third gate", 11, "Hindwadi", 2.3);
    insert_edge(graph, 8, "Third gate", 12, "Tilakwadi", 2);

    insert_edge(graph, 11, "Hindwadi", 13, "Vadagaon", 2);
    insert_edge(graph, 11, "Hindwadi", 14, "Shahapur", 2);

    insert_edge(graph, 12, "Tilakwadi", 11, "Hindwadi", 1.6);
    insert_edge(graph, 12, "Tilakwadi", 14, "Shahapur", 2);
    insert_edge(graph, 12, "Tilakwadi", 15, "RLYStation", 2.3);
    insert_edge(graph, 12, "Tilakwadi", 16, "Nanawadi", 3);

    insert_edge(graph, 13, "Vadagaon", 17, "Khasbag", 1);
    insert_edge(graph, 13, "Vadagaon", 14, "Shahapur", 2.5);

    insert_edge(graph, 14, "Shahapur", 17, "Khasbag", 1.8);
    insert_edge(graph, 14, "Shahapur", 18, "BelgaumFort", 2.4);
    insert_edge(graph, 14, "Shahapur", 19, "CBT", 2.8);
    insert_edge(graph, 14, "Shahapur", 15, "RLY Station", 2);

    insert_edge(graph, 15, "RLYStation", 19, "CBT", 2.2);
    insert_edge(graph, 15, "RLYStation", 20, "KhadeBazar", 2.2);
    insert_edge(graph, 15, "RLYStation", 21, "CAMP", 1.7);

    insert_edge(graph, 16, "Nanawadi", 21, "CAMP", 2);
    insert_edge(graph, 16, "Nanawadi", 22, "Ganeshpur", 8);

    insert_edge(graph, 17, "Khasbag", 18, "Belgaum Fort", 3);

    insert_edge(graph, 18, "BelgaumFort", 23, "GandhiNagar", 1.8);
    insert_edge(graph, 18, "BelgaumFort", 19, "CBT", 0.8);

    insert_edge(graph, 19, "CBT", 24, "MalmarutiPoliceStation", 3.1);
    insert_edge(graph, 19, "CBT", 25, "North PS Belgaum", 1.6);
    insert_edge(graph, 19, "CBT", 20, "Khade Bazar", 0.75);

    insert_edge(graph, 20, "KhadeBazar", 25, "NorthPSBelgaum", 1);
    insert_edge(graph, 20, "KhadeBazar", 26, "AyodhyaNagar", 1.5);
    insert_edge(graph, 20, "KhadeBazar", 27, "MarketPSBelgaum", 0.5);
    insert_edge(graph, 20, "KhadeBazar", 28, "APMC", 3.7);
    insert_edge(graph, 20, "KhadeBazar", 21, "CAMP", 1.7);

    insert_edge(graph, 21, "CAMP", 29, "HanumanNagar", 3.7);
    insert_edge(graph, 21, "CAMP", 30, "Hindalga", 4);

    insert_edge(graph, 22, "Ganeshpur", 30, "Hindalga", 1.3);

    insert_edge(graph, 23, "GandhiNagar", 24, "MalmarutiPoliceStation", 3.2);

    insert_edge(graph, 24, "MalmarutiPoliceStation", 25, "NorthPSBelgaum", 3);
    insert_edge(graph, 24, "MalmarutiPoliceStation", 26, "AyodhyaNagar", 2.3);
    insert_edge(graph, 24, "MalmarutiPoliceStation", 31, "NehruNagar", 1.8);

    insert_edge(graph, 25, "NorthPSBelgaum", 26, "AyodhyaNagar", 0.5);
    insert_edge(graph, 26, "AyodhyaNagar", 31, "NehruNagar", 2);
    insert_edge(graph, 26, "AyodhyaNagar", 28, "APMC", 2.2);

    insert_edge(graph, 27, "MarketPSBelgaum", 28, "APMC", 3.8);

    insert_edge(graph, 28, "APMC", 32, "Kangrali", 4);
    insert_edge(graph, 28, "APMC", 29, "HanumanNagar", 4);

    insert_edge(graph, 29, "Hanuman Nagar", 30, "Hindalga", 2);

    insert_edge(graph, 31, "NehruNagar", 33, "Kakati", 5.7);
    insert_edge(graph, 31, "NehruNagar", 32, "Kangrali", 4);

    insert_edge(graph, 32, "Kangrali", 33, "Kakati", 4);
    insert_edge(graph, 33, "Kakati", 34, "Honaga", 3.5);


//inserting rider information

//VTU
addrider(graph, 0, "Pratik", "KA22HF6552", 4.5,"AUTO");
addrider(graph, 0, "Sandesh", "KA22HF6245", 4.9,"CAR");
addrider(graph, 0, "Amogh", "KA22HF6598", 4.2,"SEDAN");
addrider(graph, 0, "Aarya", "KA22HF6752", 4.1,"TRAVELLER");
addrider(graph, 0, "Manish", "KA22HF6587", 4.6,"BIKE");

//Machhe
addrider(graph, 1, "Rahul", "KA01AB1234", 4.8, "CAR");
addrider(graph, 1, "Sneha", "KA01BC5678", 4.5, "AUTO");
addrider(graph, 1, "Akshay", "KA01XY9876", 4.7, "BIKE");
addrider(graph, 1, "Priya", "KA01DE3456", 4.2, "SEDAN");
addrider(graph, 1, "Neha", "KA01FG6789", 4.9, "TRAVELLER");

//Peeranwadi
addrider(graph, 2, "Raj", "KA02AB1234", 4.6, "BIKE");
addrider(graph, 2, "Shreya", "KA02BC5678", 4.4, "AUTO");
addrider(graph, 2, "Vijay", "KA02XY9876", 4.8, "CAR");
addrider(graph, 2, "Aishwarya", "KA02DE3456", 4.3, "SEDAN");
addrider(graph, 2, "Anand", "KA02FG6789", 4.7, "TRAVELLER");
addrider(graph, 2, "Liam", "KA02AB6789", 4.8, "TRAVELLER");
addrider(graph, 2, "Ethan", "KA02CD1234", 4.5, "AUTO");
addrider(graph, 2, "Ava", "KA02EF5678", 4.4, "SEDAN");
addrider(graph, 2, "Sophia", "KA02GH9876", 4.9, "BIKE");


//Bramha nagar
addrider(graph, 3, "Amit", "KA03AB1234", 4.5, "SEDAN");
addrider(graph, 3, "Pooja", "KA03BC5678", 4.9, "CAR");
addrider(graph, 3, "Ganesh", "KA03XY9876", 4.2, "BIKE");
addrider(graph, 3, "Kavita", "KA03DE3456", 4.7, "TRAVELLER");
addrider(graph, 3, "Sachin", "KA03FG6789", 4.4, "AUTO");

//Majgaon
addrider(graph, 4, "Rohit", "KA04AB1234", 4.8, "CAR");
addrider(graph, 4, "Shweta", "KA04BC5678", 4.5, "AUTO");
addrider(graph, 4, "Ankit", "KA04XY9876", 4.7, "BIKE");
addrider(graph, 4, "Nisha", "KA04DE3456", 4.2, "SEDAN");
addrider(graph, 4, "Riya", "KA04FG6789", 4.9, "TRAVELLER");
addrider(graph, 4, "Rahul", "KA04GH9876", 4.6, "BIKE");
addrider(graph, 4, "Tanvi", "KA04IJ2345", 4.3, "AUTO");
addrider(graph, 4, "Karan", "KA04KL6789", 4.5, "CAR");
addrider(graph, 4, "Pooja", "KA04MN1234", 4.8, "TRAVELLER");


//udyambagh
addrider(graph, 5, "Vikram", "KA05AB1234", 4.6, "BIKE");
addrider(graph, 5, "Sapna", "KA05BC5678", 4.4, "AUTO");
addrider(graph, 5, "Yogesh", "KA05XY9876", 4.8, "CAR");
addrider(graph, 5, "Ananya", "KA05DE3456", 4.3, "SEDAN");
addrider(graph, 5, "Rajni", "KA05FG6789", 4.7, "TRAVELLER");
addrider(graph, 5, "John", "KA05AB6789", 4.7, "CAR");
addrider(graph, 5, "Emily", "KA05CD1234", 4.6, "BIKE");
addrider(graph, 5, "Michael", "KA05EF5678", 4.8, "TRAVELLER");
addrider(graph, 5, "Sophia", "KA05GH9876", 4.5, "AUTO");


//Khadarwadi
addrider(graph, 6, "Arjun", "KA06AB1234", 4.5, "SEDAN");
addrider(graph, 6, "Swati", "KA06BC5678", 4.9, "CAR");
addrider(graph, 6, "Kiran", "KA06XY9876", 4.2, "BIKE");
addrider(graph, 6, "Preeti", "KA06DE3456", 4.7, "TRAVELLER");
addrider(graph, 6, "Avinash", "KA06FG6789", 4.4, "AUTO");

//Angol
addrider(graph, 7, "Suresh", "KA07AB1234", 4.8, "CAR");
addrider(graph, 7, "Ritu", "KA07BC5678", 4.5, "AUTO");
addrider(graph, 7, "Vinay", "KA07XY9876", 4.7, "BIKE");
addrider(graph, 7, "Meera", "KA07DE3456", 4.2, "SEDAN");
addrider(graph, 7, "Alok", "KA07FG6789", 4.9, "TRAVELLER");

//Third gate
addrider(graph, 8, "Aparna", "KA08AB1234", 4.6, "BIKE");
addrider(graph, 8, "Rajesh", "KA08BC5678", 4.4, "AUTO");
addrider(graph, 8, "Geeta", "KA08XY9876", 4.8, "CAR");
addrider(graph, 8, "Kishan", "KA08DE3456", 4.3, "SEDAN");
addrider(graph, 8, "Nandini", "KA08FG6789", 4.7, "TRAVELLER");

//Rani Chennamma nagar
addrider(graph, 9, "Amita", "KA09AB1234", 4.5, "SEDAN");
addrider(graph, 9, "Rajat", "KA09BC5678", 4.9, "CAR");
addrider(graph, 9, "Sonali", "KA09XY9876", 4.2, "BIKE");
addrider(graph, 9, "Nitin", "KA09DE3456", 4.7, "TRAVELLER");
addrider(graph, 9, "Kavish", "KA09FG6789", 4.4, "AUTO");

//Parwati nagar
addrider(graph, 10, "Akash", "KA10AB1234", 4.8, "CAR");
addrider(graph, 10, "Kirti", "KA10BC5678", 4.5, "AUTO");
addrider(graph, 10, "Vishal", "KA10XY9876", 4.7, "BIKE");
addrider(graph, 10, "Anjali", "KA10DE3456", 4.2, "SEDAN");
addrider(graph, 10, "Surya", "KA10FG6789", 4.9, "TRAVELLER");

//Hindwadi
addrider(graph, 11, "Shivam", "KA11AB1234", 4.6, "BIKE");
addrider(graph, 11, "Preeti", "KA11BC5678", 4.4, "AUTO");
addrider(graph, 11, "Rohini", "KA11XY9876", 4.8, "CAR");
addrider(graph, 11, "Santosh", "KA11DE3456", 4.3, "SEDAN");
addrider(graph, 11, "Ananya", "KA11FG6789", 4.7, "TRAVELLER");

//Tilakwadi
addrider(graph, 12, "Vikas", "KA12AB1234", 4.5, "SEDAN");
addrider(graph, 12, "Monika", "KA12BC5678", 4.9, "CAR");
addrider(graph, 12, "Rajat", "KA12XY9876", 4.2, "BIKE");
addrider(graph, 12, "Neha", "KA12DE3456", 4.7, "TRAVELLER");
addrider(graph, 12, "Amit", "KA12FG6789", 4.4, "AUTO");

//Vadagaon
addrider(graph, 13, "Suman", "KA13AB1234", 4.8, "CAR");
addrider(graph, 13, "Rahul", "KA13BC5678", 4.5, "AUTO");
addrider(graph, 13, "Ankita", "KA13XY9876", 4.7, "BIKE");
addrider(graph, 13, "Kunal", "KA13DE3456", 4.2, "SEDAN");
addrider(graph, 13, "Ritu", "KA13FG6789", 4.9, "TRAVELLER");

//Shahapur
addrider(graph, 14, "Abhishek", "KA14AB1234", 4.6, "BIKE");
addrider(graph, 14, "Pooja", "KA14BC5678", 4.4, "AUTO");
addrider(graph, 14, "Amita", "KA14XY9876", 4.8, "CAR");
addrider(graph, 14, "Rajesh", "KA14DE3456", 4.3, "SEDAN");
addrider(graph, 14, "Anshu", "KA14FG6789", 4.7, "TRAVELLER");

//RLY Station
addrider(graph, 15, "Nehal", "KA15AB1234", 4.5, "SEDAN");
addrider(graph, 15, "Ankit", "KA15BC5678", 4.9, "CAR");
addrider(graph, 15, "Sneha", "KA15XY9876", 4.2, "BIKE");
addrider(graph, 15, "Aarti", "KA15DE3456", 4.7, "TRAVELLER");
addrider(graph, 15, "Vishnu", "KA15FG6789", 4.4, "AUTO");

//Nanawadi
addrider(graph, 16, "Arvind", "KA16AB1234", 4.8, "CAR");
addrider(graph, 16, "Sapna", "KA16BC5678", 4.5, "AUTO");
addrider(graph, 16, "Santosh", "KA16XY9876", 4.7, "BIKE");
addrider(graph, 16, "Kavita", "KA16DE3456", 4.2, "SEDAN");
addrider(graph, 16, "Rahul", "KA16FG6789", 4.9, "TRAVELLER");

//Khasbag
addrider(graph, 17, "Ashish", "KA17AB1234", 4.6, "BIKE");
addrider(graph, 17, "Neha", "KA17BC5678", 4.4, "AUTO");
addrider(graph, 17, "Vikram", "KA17XY9876", 4.8, "CAR");
addrider(graph, 17, "Savita", "KA17DE3456", 4.3, "SEDAN");
addrider(graph, 17, "Rajat", "KA17FG6789", 4.7, "TRAVELLER");

//Belgaum Fort
addrider(graph, 18, "Nitin", "KA18AB1234", 4.8, "CAR");
addrider(graph, 18, "Anjali", "KA18BC5678", 4.5, "AUTO");
addrider(graph, 18, "Vivek", "KA18XY9876", 4.7, "BIKE");
addrider(graph, 18, "Snehal", "KA18DE3456", 4.2, "SEDAN");
addrider(graph, 18, "Rajni", "KA18FG6789", 4.9, "TRAVELLER");

//CBT
addrider(graph, 19, "Suman", "KA19AB1234", 4.6, "BIKE");
addrider(graph, 19, "Rahul", "KA19BC5678", 4.4, "AUTO");
addrider(graph, 19, "Ankita", "KA19XY9876", 4.8, "CAR");
addrider(graph, 19, "Kunal", "KA19DE3456", 4.3, "SEDAN");
addrider(graph, 19, "Ritu", "KA19FG6789", 4.7, "TRAVELLER");

//Khade Bazar
addrider(graph, 20, "Abhishek", "KA20AB1234", 4.5, "SEDAN");
addrider(graph, 20, "Pooja", "KA20BC5678", 4.9, "CAR");
addrider(graph, 20, "Amita", "KA20XY9876", 4.2, "BIKE");
addrider(graph, 20, "Rajesh", "KA20DE3456", 4.7, "TRAVELLER");
addrider(graph, 20, "Anshu", "KA20FG6789", 4.4, "AUTO");

//CAMP
addrider(graph, 21, "Rahul", "KA21AB1234", 4.8, "CAR");
addrider(graph, 21, "Preeti", "KA21BC5678", 4.5, "AUTO");
addrider(graph, 21, "Rohini", "KA21XY9876", 4.7, "BIKE");
addrider(graph, 21, "Santosh", "KA21DE3456", 4.2, "SEDAN");
addrider(graph, 21, "Ananya", "KA21FG6789", 4.9, "TRAVELLER");

//Ganeshpur
addrider(graph, 22, "Vikas", "KA22AB1234", 4.6, "BIKE");
addrider(graph, 22, "Monika", "KA22BC5678", 4.4, "AUTO");
addrider(graph, 22, "Rajat", "KA22XY9876", 4.8, "CAR");
addrider(graph, 22, "Neha", "KA22DE3456", 4.3, "SEDAN");
addrider(graph, 22, "Amit", "KA22FG6789", 4.7, "TRAVELLER");

//Gandhi Nagar
addrider(graph, 23, "Suman", "KA23AB1234", 4.5, "SEDAN");
addrider(graph, 23, "Rahul", "KA23BC5678", 4.9, "CAR");
addrider(graph, 23, "Ankita", "KA23XY9876", 4.2, "BIKE");
addrider(graph, 23, "Kunal", "KA23DE3456", 4.7, "TRAVELLER");
addrider(graph, 23, "Ritu", "KA23FG6789", 4.4, "AUTO");

//Malmaruti Police Station
addrider(graph, 24, "Abhishek", "KA24AB1234", 4.8, "CAR");
addrider(graph, 24, "Pooja", "KA24BC5678", 4.5, "AUTO");
addrider(graph, 24, "Amita", "KA24XY9876", 4.7, "BIKE");
addrider(graph, 24, "Rajesh", "KA24DE3456", 4.2, "SEDAN");
addrider(graph, 24, "Anshu", "KA24FG6789", 4.9, "TRAVELLER");
addrider(graph, 24, "Emma", "KA24AB6789", 4.4, "SEDAN");
addrider(graph, 24, "Liam", "KA24CD1234", 4.9, "BIKE");
addrider(graph, 24, "Ava", "KA24EF5678", 4.7, "CAR");
addrider(graph, 24, "Ethan", "KA24GH9876", 4.6, "BIKE");


//North PS Belgaum
addrider(graph, 25, "Nehal", "KA25AB1234", 4.6, "BIKE");
addrider(graph, 25, "Ankit", "KA25BC5678", 4.4, "AUTO");
addrider(graph, 25, "Sneha", "KA25XY9876", 4.8, "CAR");
addrider(graph, 25, "Aarti", "KA25DE3456", 4.3, "SEDAN");
addrider(graph, 25, "Vishnu", "KA25FG6789", 4.7, "TRAVELLER");

//Ayodhya Nagar
addrider(graph, 26, "Arvind", "KA26AB1234", 4.5, "SEDAN");
addrider(graph, 26, "Sapna", "KA26BC5678", 4.9, "CAR");
addrider(graph, 26, "Santosh", "KA26XY9876", 4.2, "BIKE");
addrider(graph, 26, "Kavita", "KA26DE3456", 4.7, "TRAVELLER");
addrider(graph, 26, "Rahul", "KA26FG6789", 4.4, "AUTO");
addrider(graph, 26, "Sophia", "KA26AB6789", 4.8, "TRAVELLER");
addrider(graph, 26, "Michael", "KA26CD1234", 4.5, "AUTO");
addrider(graph, 26, "Emily", "KA26EF5678", 4.4, "SEDAN");
addrider(graph, 26, "Daniel", "KA26GH9876", 4.9, "BIKE");

//Market PS Belgaum
addrider(graph, 27, "Ashish", "KA27AB1234", 4.8, "CAR");
addrider(graph, 27, "Neha", "KA27BC5678", 4.5, "AUTO");
addrider(graph, 27, "Vikram", "KA27XY9876", 4.7, "BIKE");
addrider(graph, 27, "Savita", "KA27DE3456", 4.2, "SEDAN");
addrider(graph, 27, "Rajat", "KA27FG6789", 4.9, "TRAVELLER");

//APMC
addrider(graph, 28, "Nitin", "KA28AB1234", 4.6, "BIKE");
addrider(graph, 28, "Anjali", "KA28BC5678", 4.4, "AUTO");
addrider(graph, 28, "Vivek", "KA28XY9876", 4.8, "CAR");
addrider(graph, 28, "Snehal", "KA28DE3456", 4.3, "SEDAN");
addrider(graph, 28, "Rajni", "KA28FG6789", 4.7, "TRAVELLER");

//Hanuman Nagar
addrider(graph, 29, "Suman", "KA29AB1234", 4.8, "CAR");
addrider(graph, 29, "Rahul", "KA29BC5678", 4.5, "AUTO");
addrider(graph, 29, "Ankita", "KA29XY9876", 4.7, "BIKE");
addrider(graph, 29, "Kunal", "KA29DE3456", 4.2, "SEDAN");
addrider(graph, 29, "Ritu", "KA29FG6789", 4.9, "TRAVELLER");

//Hindalga
addrider(graph, 30, "Abhishek", "KA30AB1234", 4.6, "BIKE");
addrider(graph, 30, "Pooja", "KA30BC5678", 4.4, "AUTO");
addrider(graph, 30, "Amita", "KA30XY9876", 4.8, "CAR");
addrider(graph, 30, "Rajesh", "KA30DE3456", 4.3, "SEDAN");
addrider(graph, 30, "Anshu", "KA30FG6789", 4.7, "TRAVELLER");
addrider(graph, 30, "Ethan", "KA30AB6789", 4.7, "CAR");
addrider(graph, 30, "Ava", "KA30CD1234", 4.6, "BIKE");
addrider(graph, 30, "Mia", "KA30EF5678", 4.8, "TRAVELLER");
addrider(graph, 30, "Liam", "KA30GH9876", 4.5, "AUTO");


//Nehru Nagar
addrider(graph, 31, "Rahul", "KA31AB1234", 4.8, "CAR");
addrider(graph, 31, "Preeti", "KA31BC5678", 4.5, "AUTO");
addrider(graph, 31, "Rohini", "KA31XY9876", 4.7, "BIKE");
addrider(graph, 31, "Santosh", "KA31DE3456", 4.2, "SEDAN");
addrider(graph, 31, "Ananya", "KA31FG6789", 4.9, "TRAVELLER");

//Kangrali
addrider(graph, 32, "Vikas", "KA32AB1234", 4.6, "BIKE");
addrider(graph, 32, "Monika", "KA32BC5678", 4.4, "AUTO");
addrider(graph, 32, "Rajat", "KA32XY9876", 4.8, "CAR");
addrider(graph, 32, "Neha", "KA32DE3456", 4.3, "SEDAN");
addrider(graph, 32, "Amit", "KA32FG6789", 4.7, "TRAVELLER");

//Kakati
addrider(graph, 33, "Suman", "KA33AB1234", 4.5, "SEDAN");
addrider(graph, 33, "Rahul", "KA33BC5678", 4.9, "CAR");
addrider(graph, 33, "Ankita", "KA33XY9876", 4.2, "BIKE");
addrider(graph, 33, "Kunal", "KA33DE3456", 4.7, "TRAVELLER");
addrider(graph, 33, "Ritu", "KA33FG6789", 4.4, "AUTO");

//Honaga
addrider(graph, 34, "Abhishek", "KA34AB1234", 4.8, "CAR");
addrider(graph, 34, "Pooja", "KA34BC5678", 4.5, "AUTO");
addrider(graph, 34, "Amita", "KA34XY9876", 4.7, "BIKE");
addrider(graph, 34, "Rajesh", "KA34DE3456", 4.2, "SEDAN");
addrider(graph, 34, "Anshu", "KA34FG6789", 4.9, "TRAVELLER");


   initializeriderratings(graph);
   FILE *file;


    char src_name[30], dest_name[30];  //to get the source and dest name
    int login_choice = 0;
    char userid[20], passcode[30];    //to get the userid and passcode from the user
    int display=0;
    float distance;
    int choice2;


    while(display!=3)
    {
        printf("1.Display the graph\n2.Continue to Travel ease\n");
        scanf("%d",&display);
        switch(display)
        {
            case 1: display_graph(graph);
                  break;
            case 2:system("cls");
                pattern();



            while (login_choice != 3)
         {
        printf("\n1. Login\n2. Register\n3. Exit\n");
        scanf("%d", &login_choice);

        switch (login_choice)
        {
        case 1:
            load_from_file();
            printf("Enter your user_id: ");
            scanf("%s", userid);

            printf("Enter your passcode: ");
            getPassword(passcode,sizeof(passcode));

            if (authenticateUser(login, login_count, userid, passcode) != -1)
            {
                system("cls");
                printf("Authentication successful\n");
                printf("Welcome %s\n",userid);

                int auth_choice = 0;
                while (auth_choice != 2)
                {
                    printf("\n1. Book a ride\n2. Exit\n");
                    scanf("%d", &auth_choice);
                    getchar();

                    switch (auth_choice)
                    {
                    case 1:system("cls");

                        // Get source and destination names from the user

                        printf("Enter current location: ");
                        scanf("%s",src_name);

                        printf("Enter destination location: ");
                        scanf("%s",dest_name);


                        // Find the vertex indices based on the source and destination names
                        int src = find_vertex_index(graph, src_name);
                        int dest = find_vertex_index(graph, dest_name);

                        // Check if both source and destination are valid
                        if (src == -1 || dest == -1)
                        {
                            printf("Invalid source or destination location.\n");
                            break;
                        }

                        else
                        {
                            system("cls");
                            // Run Dijkstra's algorithm
                           distance=dijkstra(graph, src, dest);
                        }
                           Sleep(4000);
                            displayRidersSorted(graph,src,distance,userid,src_name,dest_name);

                            Sleep(4000);
                            system("cls");

                            while(choice2!=3)
                            {
                                  printf("1.See your travel history\n2.See top customers\n3.exit\n");
                         scanf("%d",&choice2);


                         switch(choice2)
                         {
                            case 1:travelhistory(userid);
                                  break;

                            case 2:

                                file= fopen("travel_history.txt", "r");


                          printTopCustomers(file);

                          fclose(file);
                           break;
                         }
                            }


                    }
                }
            }
            else
            {
                printf("Authentication failed: Please check your login credentials or register yourself\n");
            }
            break;



        case 2:
            printf("Enter your user_id: ");
            scanf("%s",userid);

            for(int b=0;b<login_count;b++)
            {
                if(strcmp(login[b].userid,userid)==0)
                {
                    printf("\nUsername already taken\nPlease enter a different username:\n");
                    Sleep(500);
                    printf("Enter your user_id: ");
                    scanf("%s",userid);
                    break;
                }
            }

            printf("Enter your passcode: ");
            scanf("%s",passcode);

           for(int a=0;a<login_count;a++)
           {
            if(strcmp(login[a].userid,userid)==0 && strcmp(login[a].passcode,passcode)==0)
            {
                printf("User already exist");
                break;
            }
           }

            FILE *fp;                                       //stores the userid and passcode in the file
            fp = fopen("LOGIN_DET.txt", "a");
            if (fp == NULL)
            {
                printf("File Not found\n");
            }
            else
            {
                fprintf(fp, "\n%s\t%s", userid, passcode);
                fclose(fp);
            }
            break;

                case 3:system("cls");
                       pattern2();
                 return 0;
        }
    }


        }
    }

}
