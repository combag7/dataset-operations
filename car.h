#include <stdlib.h>
#include <stdio.h>
#include <string.h>


struct Car{
    char brand[20];
    char model[20];
    double engine_displacement;
    double price;
} typedef Car;

void carInit(
    Car* car, 
    const char* brand, 
    const char* model, 
    double engine_displacement, 
    double price)
{
    strcpy(car->brand, brand);
    strcpy(car->model, model);
    car->engine_displacement = engine_displacement;
    car->price = price;
}

Car* carCreate(
    const char* brand, 
    const char* model, 
    double engine_displacement, 
    double price)
{
    Car* car = (Car*) malloc(sizeof(Car));
    carInit(car, brand, model, engine_displacement, price);
    return car;
}

void carDelete(Car* car){
    free(car);
}

void carPrint(Car* car){
    printf("Brand: %s\tModel: %s\tEngine Displacement: %.2f\tPrice: %.2f\n", car->brand, car->model, car->engine_displacement, car->price);
}

// int main(){
//     Car *car1 = carCreate("Toyota", "Camry", 2.5, 30000);
//     Car *car2 = carCreate("Lada", "Niva", 1.5, 5000);

//     List* list = listCreate();
    
//     listPush(list, car1);
//     listPush(list, car2);
    
//     carPrint(car1);
//     carPrint(car2);

//     return 0;
// }


