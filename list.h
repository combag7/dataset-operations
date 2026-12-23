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
    free(list);
}

void listPush(List* list, void* object){
    if(list->root == NULL){
        list->root = malloc(sizeof(ListElem));
        list->root->next = NULL;
        list->root->data = object;
    } else {
        ListElem* last = list->root;
        while(last->next){
            last = last->next;
        }
        last->next = malloc(sizeof(ListElem));
        last->next->data = object;
        last->next->next = NULL;
    }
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