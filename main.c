#include <stdio.h>

#include <string.h>

#define MAX 50


struct Car

{

    int id;

    char name[30];

    float ratePerHour;

    int available;

};


struct Customer

{

    char name[30];

    char password[30];

};


// ─────────────────────────────────────────

//  FILE HELPERS  (Cars.txt)

// ─────────────────────────────────────────


// Load all cars from Cars.txt into array, return count

int loadCarsFromFile(struct Car cars[])

{

    FILE *fp;

    int count = 0;


    fp = fopen("Cars.txt", "r");

    if(fp == NULL)

        return 0;


    while(fscanf(fp, "%d %s %f %d",

                 &cars[count].id,

                 cars[count].name,

                 &cars[count].ratePerHour,

                 &cars[count].available) == 4)

    {

        count++;

        if(count >= MAX) break;

    }


    fclose(fp);

    return count;

}


// Save entire array back to Cars.txt (overwrites)

void saveCarsToFile(struct Car cars[], int totalCars)

{

    FILE *fp;

    int i;


    fp = fopen("Cars.txt", "w");

    if(fp == NULL)

    {

        printf("Error: Could not save to Cars.txt!\n");

        return;

    }


    for(i = 0; i < totalCars; i++)

    {

        fprintf(fp, "%d %s %.2f %d\n",

                cars[i].id,

                cars[i].name,

                cars[i].ratePerHour,

                cars[i].available);

    }


    fclose(fp);

}


// Write default 15 cars only if Cars.txt doesn't exist yet

void initCarsFile()

{

    FILE *fp;


    fp = fopen("Cars.txt", "r");

    if(fp != NULL)

    {

        fclose(fp);

        return; // file already exists, don't overwrite

    }


    fp = fopen("Cars.txt", "w");

    if(fp == NULL)

    {

        printf("Error: Could not create Cars.txt!\n");

        return;

    }


    fprintf(fp, "1 Suzuki_Mehran 300.00 1\n");

    fprintf(fp, "2 Suzuki_Alto 350.00 1\n");

    fprintf(fp, "3 Honda_City 500.00 1\n");

    fprintf(fp, "4 Honda_Civic 700.00 1\n");

    fprintf(fp, "5 Toyota_Corolla 600.00 1\n");

    fprintf(fp, "6 Toyota_Yaris 550.00 1\n");

    fprintf(fp, "7 Toyota_Fortuner 1200.00 1\n");

    fprintf(fp, "8 Toyota_Hilux 1000.00 1\n");

    fprintf(fp, "9 Hyundai_Tucson 900.00 1\n");

    fprintf(fp, "10 KIA_Sportage 850.00 1\n");

    fprintf(fp, "11 KIA_Stonic 750.00 1\n");

    fprintf(fp, "12 MG_HS 950.00 1\n");

    fprintf(fp, "13 Changan_Alsvin 450.00 1\n");

    fprintf(fp, "14 DFSK_Glory_580 800.00 1\n");

    fprintf(fp, "15 Prince_Pearl 320.00 1\n");


    fclose(fp);

    printf("Cars.txt created with 15 default cars.\n");

}


// Count how many cars are currently rented in the file

int countRentedCars()

{

    struct Car cars[MAX];

    int total, i, count = 0;


    total = loadCarsFromFile(cars);

    for(i = 0; i < total; i++)

        if(cars[i].available == 0)

            count++;


    return count;

}


// ─────────────────────────────────────────

//  AUTH

// ─────────────────────────────────────────


int adminLogin()

{

    char username[20];

    char password[20];


    printf("\n===== ADMIN LOGIN =====\n");

    printf("Enter Username: ");

    scanf("%s", username);

    printf("Enter Password: ");

    scanf("%s", password);


    if(strcmp(username, "admin") == 0 &&

       strcmp(password, "4321") == 0)

    {

        printf("\nLogin Successful!\n");

        return 1;

    }


    printf("\nInvalid Username or Password!\n");

    return 0;

}


void customerSignup()

{

    FILE *fp;

    struct Customer c;


    fp = fopen("Customers.txt", "a");

    if(fp == NULL)

    {

        printf("File could not be opened!\n");

        return;

    }


    printf("\n===== CUSTOMER SIGNUP =====\n");

    printf("Enter Name: ");

    scanf("%s", c.name);

    printf("Enter Password: ");

    scanf("%s", c.password);


    fprintf(fp, "%s %s\n", c.name, c.password);

    fclose(fp);


    printf("Signup Successful!\n");

}


int customerLogin()

{

    FILE *fp;

    struct Customer c;

    char name[30], password[30];


    fp = fopen("Customers.txt", "r");

    if(fp == NULL)

    {

        printf("No customers found!\n");

        return 0;

    }


    printf("\n===== CUSTOMER LOGIN =====\n");

    printf("Enter Name: ");

    scanf("%s", name);

    printf("Enter Password: ");

    scanf("%s", password);


    while(fscanf(fp, "%s %s", c.name, c.password) != EOF)

    {

        if(strcmp(name, c.name) == 0 &&

           strcmp(password, c.password) == 0)

        {

            fclose(fp);

            printf("\nLogin Successful!\n");

            return 1;

        }

    }


    fclose(fp);

    printf("\nInvalid Username or Password!\n");

    return 0;

}


// ─────────────────────────────────────────

//  CAR OPERATIONS  (all via file)

// ─────────────────────────────────────────


void addCar()

{

    struct Car cars[MAX];

    int totalCars;

    struct Car newCar;


    totalCars = loadCarsFromFile(cars);


    if(totalCars >= MAX)

    {

        printf("Cannot add more cars.\n");

        return;

    }


    printf("Enter Car ID: ");

    scanf("%d", &newCar.id);

    printf("Enter Car Name (no spaces): ");

    scanf("%s", newCar.name);

    printf("Enter Rate Per Hour (PKR): ");

    scanf("%f", &newCar.ratePerHour);

    newCar.available = 1;


    cars[totalCars] = newCar;

    totalCars++;


    saveCarsToFile(cars, totalCars);

    printf("Car Added Successfully and saved to Cars.txt!\n");

}


void displayAvailableCars()

{

    struct Car cars[MAX];

    int totalCars, i, found = 0;


    totalCars = loadCarsFromFile(cars);


    printf("\n===== AVAILABLE CARS =====\n");

    for(i = 0; i < totalCars; i++)

    {

        if(cars[i].available == 1)

        {

            printf("\nID   : %d", cars[i].id);

            printf("\nName : %s", cars[i].name);

            printf("\nRate : %.2f PKR/hr", cars[i].ratePerHour);

            printf("\n--------------------------\n");

            found = 1;

        }

    }


    if(!found)

        printf("No cars available right now.\n");

}


void viewAllCarsAdmin()

{

    struct Car cars[MAX];

    int totalCars, i;


    totalCars = loadCarsFromFile(cars);


    printf("\n===== ALL CARS (Cars.txt) =====\n");

    printf("%-5s %-22s %-15s %-10s\n", "ID", "Name", "Rate/Hr(PKR)", "Status");

    printf("--------------------------------------------------------------\n");


    for(i = 0; i < totalCars; i++)

    {

        printf("%-5d %-22s %-15.2f %-10s\n",

               cars[i].id,

               cars[i].name,

               cars[i].ratePerHour,

               cars[i].available ? "Available" : "Rented");

    }

}


void searchCar()

{

    struct Car cars[MAX];

    int totalCars, id, i;


    totalCars = loadCarsFromFile(cars);


    printf("Enter Car ID: ");

    scanf("%d", &id);


    for(i = 0; i < totalCars; i++)

    {

        if(cars[i].id == id)

        {

            printf("\nCar Found!\n");

            printf("Name   : %s\n", cars[i].name);

            printf("Rate   : %.2f PKR/hr\n", cars[i].ratePerHour);

            printf("Status : %s\n", cars[i].available ? "Available" : "Rented");

            return;

        }

    }


    printf("Car Not Found!\n");

}


void updateCarStatus()

{

    struct Car cars[MAX];

    int totalCars, id, i, statusChoice;


    totalCars = loadCarsFromFile(cars);


    printf("Enter Car ID to Update Status: ");

    scanf("%d", &id);


    for(i = 0; i < totalCars; i++)

    {

        if(cars[i].id == id)

        {

            printf("\nCar    : %s\n", cars[i].name);

            printf("Status : %s\n", cars[i].available ? "Available" : "Rented");


            printf("\nSet Status To:\n");

            printf("1. Available\n");

            printf("2. Rented\n");

            printf("Enter Choice: ");

            scanf("%d", &statusChoice);


            if(statusChoice == 1)

            {

                if(cars[i].available == 1)

                    printf("Car is already Available.\n");

                else

                {

                    cars[i].available = 1;

                    saveCarsToFile(cars, totalCars);

                    printf("Status updated to Available and saved to Cars.txt!\n");

                }

            }

            else if(statusChoice == 2)

            {

                if(cars[i].available == 0)

                    printf("Car is already Rented.\n");

                else

                {

                    cars[i].available = 0;

                    saveCarsToFile(cars, totalCars);

                    printf("Status updated to Rented and saved to Cars.txt!\n");

                }

            }

            else

                printf("Invalid choice!\n");


            return;

        }

    }


    printf("Car Not Found!\n");

}


void deleteCar()

{

    struct Car cars[MAX];

    int totalCars, id, i, j;


    totalCars = loadCarsFromFile(cars);


    printf("Enter Car ID to Delete: ");

    scanf("%d", &id);


    for(i = 0; i < totalCars; i++)

    {

        if(cars[i].id == id)

        {

            for(j = i; j < totalCars - 1; j++)

                cars[j] = cars[j + 1];


            totalCars--;

            saveCarsToFile(cars, totalCars);

            printf("Car Deleted Successfully and Cars.txt updated!\n");

            return;

        }

    }


    printf("Car Not Found!\n");

}


void rentCar()

{

    struct Car cars[MAX];

    int totalCars, id, i, hours;

    float cost;


    totalCars = loadCarsFromFile(cars);


    printf("Enter Car ID to Rent: ");

    scanf("%d", &id);


    for(i = 0; i < totalCars; i++)

    {

        if(cars[i].id == id)

        {

            if(cars[i].available == 0)

            {

                printf("Car is already rented.\n");

                return;

            }


            printf("Enter Hours: ");

            scanf("%d", &hours);


            cost = hours * cars[i].ratePerHour;

            cars[i].available = 0;


            saveCarsToFile(cars, totalCars);


            printf("Car Rented Successfully!\n");

            printf("Total Cost = %.2f PKR\n", cost);

            return;

        }

    }


    printf("Car Not Found!\n");

}


void returnCar()

{

    struct Car cars[MAX];

    int totalCars, id, i;


    totalCars = loadCarsFromFile(cars);


    printf("Enter Car ID to Return: ");

    scanf("%d", &id);


    for(i = 0; i < totalCars; i++)

    {

        if(cars[i].id == id)

        {

            if(cars[i].available == 1)

            {

                printf("This car is not currently rented.\n");

                return;

            }


            cars[i].available = 1;

            saveCarsToFile(cars, totalCars);


            printf("Car Returned Successfully and Cars.txt updated!\n");

            return;

        }

    }


    printf("Car Not Found!\n");

}


// ─────────────────────────────────────────

//  MENUS

// ─────────────────────────────────────────


void adminMenu()

{

    int choice;


    do

    {

        printf("\n====== ADMIN MENU ======\n");

        printf("1. Add Car\n");

        printf("2. Display Available Cars\n");

        printf("3. View All Cars (with Status)\n");

        printf("4. Search Car by ID\n");

        printf("5. Update Car Status\n");

        printf("6. Delete Car\n");

        printf("7. Total Cars Rented\n");

        printf("8. Logout\n");


        printf("Enter Choice: ");

        scanf("%d", &choice);


        switch(choice)

        {

            case 1: addCar();            break;

            case 2: displayAvailableCars(); break;

            case 3: viewAllCarsAdmin();  break;

            case 4: searchCar();         break;

            case 5: updateCarStatus();   break;

            case 6: deleteCar();         break;

            case 7:

                printf("Total Cars Currently Rented = %d\n", countRentedCars());

                break;

            case 8:

                printf("Logging out...\n");

                break;

            default:

                printf("Invalid Choice!\n");

        }


    } while(choice != 8);

}


void customerMenu()

{

    int choice;


    do

    {

        printf("\n====== CUSTOMER MENU ======\n");

        printf("1. View Available Cars\n");

        printf("2. Rent a Car\n");

        printf("3. Return a Car\n");

        printf("4. Logout\n");


        printf("Enter Choice: ");

        scanf("%d", &choice);


        switch(choice)

        {

            case 1: displayAvailableCars(); break;

            case 2: rentCar();              break;

            case 3: returnCar();            break;

            case 4: printf("Logging out...\n"); break;

            default: printf("Invalid Choice!\n");

        }


    } while(choice != 4);

}


// ─────────────────────────────────────────

//  MAIN

// ─────────────────────────────────────────


int main()

{

    int choice;


    initCarsFile(); // create Cars.txt with defaults if not present


    do

    {

        printf("\n====== SMART CAR RENTAL MANAGEMENT SYSTEM ======\n");

        printf("1. Admin Login\n");

        printf("2. Customer Signup\n");

        printf("3. Customer Login\n");

        printf("4. Exit\n");


        printf("Enter Choice: ");

        scanf("%d", &choice);


        switch(choice)

        {

            case 1:

                if(adminLogin())

                    adminMenu();

                break;

            case 2:

                customerSignup();

                break;

            case 3:

                if(customerLogin())

                    customerMenu();

                break;

            case 4:

                printf("Thank you for using the system.\n");

                break;

            default:

                printf("Invalid Choice!\n");

        }


    } while(choice != 4);


    return 0;

}


