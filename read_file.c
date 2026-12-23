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
        carPrint(car);
        listPush(list, car);
    }

    fclose(file);
    return list;
}


int main()
{   
    List* carList = loadDatabase("dataset_cars.csv");
    printf("Number of cars in the database: %d\n", listCount(carList));
    listDelete(carList);
    return 0;
}