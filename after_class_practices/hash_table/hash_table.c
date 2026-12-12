#include "hash_table.h"

item DELETED_MARKER = {-1, -1, NULL};
item *DELETED = &DELETED_MARKER;
item DUMMY_MARKER = {-2, -2, NULL};
item *DUMMY = &DUMMY_MARKER;

item *create_item(int key, int val){
    item *newItem = malloc(sizeof(item));
    newItem->key = key;
    newItem->val = val;
    newItem->next = NULL;
    return newItem;
}

table *create_table(int capacity){
    table *newTable = malloc(sizeof(table));
    newTable->size = 0;
    newTable->capacity = capacity;
    newTable->arr = calloc(capacity, sizeof(item *));
    return newTable;
}

//rehashing for separate chaining
void rehash_sc(table **t){
    table *newTable = create_table((*t)->capacity * 2);
    for (int i = 0; i < (*t)->capacity; i++){
        if((*t)->arr[i] != NULL){
            item *curr = (*t)->arr[i];
            while(curr != NULL){
                insert_sc(&newTable, curr->key, curr->val);
                curr = curr->next;
            }
        }
    }
    table *temp = *t;
    *t = newTable;
    free(temp);
}

//rehashing for open addressing
void rehash_oa(table **t){
    table *newTable = create_table((*t)->capacity * 2);
    for (int i = 0; i < (*t)->capacity; i++){
        if((*t)->arr[i] != NULL && (*t)->arr[i] != DELETED)
            insert_oa(&newTable, (*t)->arr[i]->key, (*t)->arr[i]->val);
    }
    table *temp = *t;
    *t = newTable;
    free(temp);
}

//insertion for separate chaining
void insert_sc(table **t, int key, int val){
    if(load_factor(*t) > 0.75)
        rehash_sc(t);
    item *newItem = create_item(key, val);
    int pos = hash_func1(key, (*t)->capacity);
    if((*t)->arr[pos] == NULL){
        (*t)->arr[pos] = newItem;
        (*t)->size++;
        return;
    }
    newItem->next = (*t)->arr[pos];
    (*t)->arr[pos] = newItem;
    (*t)->size++;
}

//insertion for open addressing
void insert_oa(table **t, int key, int val){
    if(load_factor(*t) > 0.75)
        rehash_oa(t);
    item *newItem = create_item(key, val);
    int pos = hash_func1(key, (*t)->capacity);
    int i = 1;
    while((*t)->arr[pos] != DELETED && (*t)->arr[pos] != NULL)
        pos = (pos + (i++) * hash_func2(key, (*t)->capacity)) % (*t)->capacity;
    (*t)->arr[pos] = newItem;
    (*t)->size++;
}

//deletion for separate chaining
void delete_sc(table *t, int key){
    int pos = hash_func1(key, t->capacity);
    item **curr = &t->arr[pos];
    while((*curr) != NULL){
        if((*curr)->key == key){
            item *temp = *curr;
            *curr = (*curr)->next;
            free(temp);
            t->size--;
            return;
        }
        curr = &((*curr)->next);
    }
    printf("Key not found!\n");
}

//deletion for open addressing
void delete_oa(table *t, int key){
    int pos = hash_func1(key, t->capacity);
    int i = 1;
    while(t->arr[pos] != NULL){
        if(t->arr[pos] != DELETED && t->arr[pos]->key == key){
            item *temp = t->arr[pos];
            t->arr[pos] = DELETED;
            free(temp);
            t->size--;
            return;
        }
        pos = (pos + (i++) * hash_func2(key, t->capacity)) % t->capacity;
    }
    printf("Key not found!\n");
}