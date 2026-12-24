#include <stdlib.h>


typedef struct ListElem ListElem;
struct ListElem{
    void* data;
    ListElem* next;
};

struct List {
    ListElem* root;
} typedef List;

List* listCreate(){
    List* list = (List*)malloc(sizeof(List));
    list->root = NULL;
    return list;
}

void listDelete(List* list){
    if(list==NULL) return;

    ListElem* current = list->root;
    while(current != NULL){
        ListElem* next = current->next;
        free(current);
        current = next;
    }
    free(list);
}

int listPush(List* list, void* object){
    if (list == NULL || object == NULL) return 0;

    ListElem* newElem = malloc(sizeof(ListElem));
    if(newElem == NULL) return 0;
    newElem->data = object;
    newElem->next = NULL;
    
    if(list->root == NULL){
        list->root = newElem;
    } else {
        ListElem* last = list->root;
        while(last->next){
            last = last->next;
        }
        last->next = newElem;
    }
    return 1;
}

size_t listCount(List* list){
    if(list == NULL) return 0;
    if(list->root == NULL) return 0;
    
    ListElem* last = list->root; 
    size_t count = 0;
    
    while (last->next){
        last = last->next;
        count++;
    }
    count++;
    return count;
}