#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"
#include "car.h"


List* loadDatabase(const char* filename){
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        printf("Unable to open file.\n");
        return NULL;
    }
    printf("File opened successfully.\n");
    
    char buffer[256];

    // check the file is not empty and skip header line all in one blow!
    if (fgets(buffer, sizeof(buffer), file) == NULL){
        printf("File is empty.\n");
        fclose(file);
        return NULL;
    }
    
    List* list = listCreate();

    // read other lines and parse them
    while (fgets(buffer, sizeof(buffer), file)) {
        
        buffer[strcspn(buffer, "\n")] = '\0';

        char* brand = strtok(buffer, ",");
        char* model = strtok(NULL, ",");
        char* displacement_str = strtok(NULL, ",");
        char* price_str = strtok(NULL, ",");

        // check if any field is missing 
        if (brand==NULL || model==NULL || displacement_str==NULL || price_str==NULL){
            printf("Invalid CSV row. Skipping\n");
            continue;
        }
        // convert numerical fields to double 
        char* endptr;
        double displacement = strtod(displacement_str, &endptr);
        double price = strtod(price_str, &endptr);

        // create Car object
        Car *car = carCreate(brand, model, displacement, price);
        // carPrint(car);
        listPush(list, car);
    }

    fclose(file);
    return list;
}


void displayDatabase(List* list, int nrows){
    if (list == NULL){
        printf("Cannot display database: the database might be empty or not loaded.\n");
        return;
    }

    if (list->root == NULL){
        printf("Cannot display database: the database might be empty or not loaded.\n");
        return;
    }

    if (nrows < 0){
        printf("Invalid number of rows to display. Please, provide a non-negative integer.\n");
        return;
    }

    ListElem* current = list->root;
    int count = 0;

    while (current != NULL && count < nrows) {
        carPrint((Car*)current->data);
        current = current->next; 
        count++;
    }
    printf("\n");
}


void deleteDatabase(List* database){
    if (database==NULL) return;

    ListElem* current = database->root;
    while(current != NULL){
        Car* car = (Car*)current->data;
        carDelete(car);
        current = current->next;
    }
    listDelete(database);
    printf("Database deleted successfully!\n");
}


int addEntry(List* database, Car* car){
    if (database ==NULL){
        printf("Cannot add entry: the database might be empty or not loaded.\n");
        return 0;
    }
    if(!listPush(database, car)){
        carDelete(car);
        printf("Failed to add entry to the database.\n");
        return 0;
    }
    return 1;
}


void deleteEntry(List* database, size_t entry_idx){
    if (database == NULL) return;

    Car* car = (Car*)listPopItem(database, entry_idx);
    if (car == NULL){
        printf("Invalid index.\n");
        return;
    }
    carDelete(car);
    printf("Entry deleted sucessfully!\n");

}


int main()
{   
    List* carDatabase = loadDatabase("dataset_cars.csv");
    
    printf("Number of cars in the database: %zu\n", listCount(carDatabase));
    
    int nrows = 15;
    printf("Displaying the first %d entries of the database:\n", nrows);
    displayDatabase(carDatabase, nrows);

    // create Car object
    Car *newCar = carCreate("Mazda", "MX-5 Miata", 1.6, 30000);
    addEntry(carDatabase, newCar);

    printf("Now there're %zu rows\n", listCount(carDatabase));
    displayDatabase(carDatabase, (nrows+1));

    // Delete car object 
    deleteEntry(carDatabase, 2);
    printf("Now there're %zu rows\n", listCount(carDatabase));
    displayDatabase(carDatabase, (nrows+1));

    // Delete first car object
    deleteEntry(carDatabase, 0);
    printf("Now there're %zu rows\n", listCount(carDatabase));
    displayDatabase(carDatabase, (nrows+1));

    deleteDatabase(carDatabase);
    return 0;
}