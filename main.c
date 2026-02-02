#include "stdio.h"
#include "stdlib.h"
#include "string.h"


#define MAX_CARS 30
#define MAX_SALES 30
#define MAX_FEEDBACK 49
#define MODEL_NAME_LENGTH 20
#define CUSTOMER_NAME_LENGTH 19

// Arrays to hold car stock data
char models[MAX_CARS][MODEL_NAME_LENGTH];
int prices[MAX_CARS];
int manufacture_years[MAX_CARS];
int stock_levels[MAX_CARS];
int total_cars = 0;

// Arrays to hold sales data
char buyer_names[MAX_SALES][CUSTOMER_NAME_LENGTH];
char car_models_sold[MAX_SALES][MODEL_NAME_LENGTH];
int quantities_sold[MAX_SALES];
int total_sales[MAX_SALES];
int total_sales_count = 0;

// Arrays to store customer feedback
char feedback_customers[MAX_FEEDBACK][CUSTOMER_NAME_LENGTH];
char feedback_models[MAX_FEEDBACK][MODEL_NAME_LENGTH];
char feedback_comments[MAX_FEEDBACK][100];
int feedback_ratings[MAX_FEEDBACK];
int feedback_count = 0;

// Function declarations
void load_car_data();
void save_sales_info();
void display_car_stock();
void process_car_purchase();
void show_sales_records();
void record_customer_feedback();
void save_feedback_info();
void load_feedback_info();
void showFeedback();

int main() {
    int user_choice;

    // Welcome Message
    printf("\n**\n");
    printf("*      Welcome to My Crown Car Showroom!         *\n");
    printf("\n");

    load_car_data();  // Load car information from file
    load_feedback_info(); // Load any feedback data

    do {
        // Display Options
        printf("\n**\n");
        printf("*          Dealership Menu             *\n");
        printf("* 1. Cars available in stock              *\n");
        printf("* 2. Purchase a Car                       *\n");
        printf("* 3. Car's Sale Records                   *\n");
        printf("* 4. Provide Feedback                     *\n");
        printf("* 5. Feedback Records                     *\n");
        printf("* 0. Exit                                 *\n");
        printf("\n");
        printf("Please select an option: ");
        scanf("%d", &user_choice);

        switch (user_choice) {
            case 1: display_car_stock(); break;
            case 2: process_car_purchase(); break;
            case 3: show_sales_records(); break;
            case 4: record_customer_feedback("","",0); break;
            case 5: showFeedback(); break;
            case 0: printf("Exiting...\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (user_choice != 0);

    save_sales_info(); // Save any new sales data
    save_feedback_info(); // Save new feedback to file
    return 0;
}
// model,s data
void load_car_data() {
    FILE *file = fopen("car_inventory.txt", "r");
    if (!file) {
        printf("No previous data found. Initializing with default cars...\n");

        // Add default cars to the system

           strcpy(models[total_cars], "Ford");
        prices[total_cars] = 15000;
        manufacture_years[total_cars] = 2017;
        stock_levels[total_cars++] = 8;

         strcpy(models[total_cars], "Honda");
        prices[total_cars] = 25000;
        manufacture_years[total_cars] = 2018;
        stock_levels[total_cars++] = 7;

        strcpy(models[total_cars], "Toyota");
        prices[total_cars] = 20000;
        manufacture_years[total_cars] = 2019;
        stock_levels[total_cars++] = 10;

        strcpy(models[total_cars], "BMW");
        prices[total_cars] = 30000;
        manufacture_years[total_cars] = 2020;
        stock_levels[total_cars++] = 5;


        strcpy(models[total_cars], "Mercedes");
        prices[total_cars] = 40000;
        manufacture_years[total_cars] = 2021;
        stock_levels[total_cars++] = 3;



        save_sales_info(); // Save the default car data to file
        return;
    }

    // Read car data from the file
    while (fscanf(file, "%s %d %d %d", models[total_cars], &prices[total_cars], &manufacture_years[total_cars], &stock_levels[total_cars]) == 4) {
        total_cars++;
    }

    fclose(file);
    printf("Car inventory loaded successfully.\n");
}

void save_sales_info() {
    FILE *file = fopen("car_inventory.txt", "w");
    if (!file) {
        printf("Error saving car inventory.\n");
        return;
    }

    for (int i = 0; i < total_cars; i++) {
        fprintf(file, "%s %d %d %d\n", models[i], prices[i], manufacture_years[i], stock_levels[i]);
    }

    fclose(file);
    printf("Car inventory saved.\n");
}

void display_car_stock() {
    printf("\nAvailable Car Stock:\n");
    printf("%-15s %-10s %-10s %-10s\n", "Model", "Year", "Price", "Stock");

    for (int i = 0; i < total_cars; i++) {
        printf("%-15s %-10d %-10d %-10d\n", models[i], manufacture_years[i], prices[i], stock_levels[i]);
    }
}
// model car ka
void process_car_purchase() {
    char model[MODEL_NAME_LENGTH];
    int quantity;
    char customer_name[CUSTOMER_NAME_LENGTH];
    int age;
    char discount_card[4];
    int discount_applied = 0;

    display_car_stock();

    printf("Please enter your name: ");
    scanf(" %[^\n]s", customer_name);
    to_lowercase(customer_name); // Convert customer name to lowercase for consistency

    printf("Please enter your age: ");
    scanf("%d", &age);
    if (age < 18) {
        printf("Sorry, you must be at least 18 years old to purchase a car.\n");
        return;
    }

    printf("Enter the car's model you'd like to buy: ");
    scanf(" %[^\n]s", model);
    to_lowercase(model); // Convert input model to lowercase

    printf("How many cars do you need: ");
    scanf("%d", &quantity);

    for (int i = 0; i < total_cars; i++) {
        char stored_model[MODEL_NAME_LENGTH];
        strcpy(stored_model, models[i]);
        to_lowercase(stored_model); // Convert stored model to lowercase for comparison

        if (strcmp(stored_model, model) == 0) {
            if (stock_levels[i] < quantity) {
                printf("Sorry, not enough stock available.\n");
                return;
            }

            float price = quantity * prices[i];
            if (age >= 25 && age <= 30) {
                price *= 0.90; // Apply age-based discount
                discount_applied = 1;
            }


            printf(" Do you have a discount card? (yes/no): ");
            scanf("%s", discount_card);
            to_lowercase(discount_card); // Convert discount card input to lowercase

            if (strcmp(discount_card, "yes") == 0) {
                price *= 0.90; // Apply additional discount
                discount_applied = 1;
            }

            stock_levels[i] -= quantity;
            printf("Purchase successful!\nFinal price after discounts: %.2f\n", price);
            if (discount_applied)
                printf("Discounts applied to your purchase.\n");
            else
                printf("No discounts applied.\n");

            // Record sale
            strcpy(buyer_names[total_sales_count], customer_name);
            strcpy(car_models_sold[total_sales_count], models[i]); // Use original case
            quantities_sold[total_sales_count] = quantity;
            total_sales[total_sales_count++] = price;

            // Optionally record feedback
            printf("Would you like to provide feedback about your purchase? (yes/no): ");
            char response[4];
            scanf("%s", response);
            to_lowercase(response);
            if (strcmp(response, "yes") == 0)
                record_customer_feedback( customer_name,model,1);
            else (strcmp(response, "NO")== 0);
             printf( "  Thank you for trusting us!");
            return;
        }
    }

    printf("Sorry, We don't have this model of Car.\n");
    printf("Please go to the manu and select a vehicle.\n" );
}

// void for no baki
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}



void show_sales_records() {
    if (total_sales_count == 0) {
        printf("\nNo sales recorded yet.\n");
        return;
    }

    int total_cars_sold = 0;
    int total_income = 0;

    printf("\nSales Records:\n");
    printf("%-15s %-15s %-10s %-10s\n", "Customer", "Car Model", "Quantity", "Total");

    for (int i = 0; i < total_sales_count; i++) {
        printf("%-15s %-15s %-10d %-10d\n", buyer_names[i], car_models_sold[i], quantities_sold[i], total_sales[i]);
        total_cars_sold += quantities_sold[i];  // Accumulate total cars sold
        total_income += total_sales[i];        // Accumulate total income
    }

    printf("\nTotal Cars Sold: %d\n", total_cars_sold);
    printf("Total Income: %d\n", total_income);
}


void record_customer_feedback(const char *input_customer_name, const char *input_car_model, int check) {
    char customer_name[CUSTOMER_NAME_LENGTH] = "";
    char car_model[MODEL_NAME_LENGTH] = "";
    char comment[100];
    int rating;

    // If check is true, use provided parameters; otherwise, take input from user
    if (check) {
        strcpy(customer_name, input_customer_name);
        strcpy(car_model, input_car_model);
    } else {
        printf("\nEnter your name: ");
        scanf(" %[^\n]s", customer_name);

        printf("Enter car model: ");
        scanf(" %[^\n]s", car_model);
    }

    // Convert car model to lowercase for comparison
    // use AI as a helper
    char lower_car_model[MODEL_NAME_LENGTH];
    strcpy(lower_car_model, car_model);
    to_lowercase(lower_car_model);

    // Check if car model exists in stock
    int car_exists = 0;
    for (int i = 0; i < total_cars; i++) {
        char lower_stock_model[MODEL_NAME_LENGTH];
        strcpy(lower_stock_model, models[i]);
        to_lowercase(lower_stock_model);

        if (strcmp(lower_car_model, lower_stock_model) == 0) {
            car_exists = 1;
            break;
        }
    }

    if (!car_exists) {
        printf("Sorry we don't have this model of car.\n");
        printf( " Please provide feedback on any Car from the manu");
        return;
    }

    // If check is false, take the rest of the input from user

        printf("Enter rating (1-5): ");
        scanf("%d", &rating);

        if (rating < 1 || rating > 5) {
            printf("Invalid rating. Rating should be between 1 and 5.\n");
            return;
        }

        printf("Please entre your comment about the car: ");
        scanf(" %[^\n]s", comment);


    // Store feedback
    if (feedback_count < MAX_FEEDBACK) {
        strcpy(feedback_customers[feedback_count], customer_name);
        strcpy(feedback_models[feedback_count], car_model);
        strcpy(feedback_comments[feedback_count], comment);
        feedback_ratings[feedback_count++] = rating;
        printf("Feedback successfully recorded. \n");

    } else {
        printf("Feedback storage is full.\n");
    }
}


void showFeedback() {
    if (feedback_count == 0) {
        printf("No feedback available.\n");
        return;
    }

    printf("\nCustomer Feedback:\n");
    for (int i = 0; i < feedback_count; i++) {
        printf("Customer: %s\n", feedback_customers[i]);
        printf("Car Model: %s\n", feedback_models[i]);
        printf("Rating: %d/5\n", feedback_ratings[i]);
        printf("Comment: %s\n", feedback_comments[i]);
        printf("----------------------------------------\n");
    }
}
// FEEDBACK BO K
void save_feedback_info() {
    FILE *file = fopen("feedback_data.txt", "w");
    if (!file) {
        printf("Error saving feedback information.\n");
        return;
    }

    for (int i = 0; i < feedback_count; i++) {
        fprintf(file, "%s|%s|%d|%s\n", feedback_customers[i], feedback_models[i], feedback_ratings[i], feedback_comments[i]);
    }

    fclose(file);
    printf("Feedback data saved.\n");
}

void load_feedback_info() {
    FILE *file = fopen("feedback_data.txt", "r");
    if (!file) {
        printf("No feedback found. Starting fresh...\n");
        return;
    }

    char line[200];
    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "%[^|]|%[^|]|%d|%[^\n]", feedback_customers[feedback_count], feedback_models[feedback_count], &feedback_ratings[feedback_count], feedback_comments[feedback_count]);
        feedback_count++;
    }

    fclose(file);
    printf("Feedback data loaded.\n");
}