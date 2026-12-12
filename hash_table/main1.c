#include "hash1.h"

int main() {
    printf("=== Creating Hash Table ===\n");
    hash_t *my_hash = create_hash();

    printf("\n=== 1. Testing Insertion (Division Method) ===\n");
    insert(my_hash, 10, 100, hash_func_div);
    insert(my_hash, 23, 200, hash_func_div); // Might collide with 10 if TABLE_SIZE is 13
    insert(my_hash, 5,  500, hash_func_div);
    
    printf("Searching for key 23: %d (Expected: 200)\n", search(my_hash, 23, hash_func_div));
    printf("Searching for key 5:  %d (Expected: 500)\n", search(my_hash, 5, hash_func_div));

    printf("\n=== 2. Testing Insertion (Multiplication Method) ===\n");
    insert(my_hash, 105, 1050, hash_func_multi);
    insert(my_hash, 500, 5000, hash_func_multi);

    printf("Searching for key 105: %d (Expected: 1050)\n", search(my_hash, 105, hash_func_multi));
    printf("Searching for key 500: %d (Expected: 5000)\n", search(my_hash, 500, hash_func_multi));

    printf("\n=== 3. Testing Deletions ===\n");
    
    // Test deleting a regular/chained node
    printf("Removing key 5...\n");
    hash_remove(my_hash, 5, hash_func_div);
    printf("Searching for key 5 after removal: %d (Expected error and -1)\n", search(my_hash, 5, hash_func_div));

    // Test deleting the HEAD node of a chain
    printf("Removing key 10 (Head node)...\n");
    hash_remove(my_hash, 10, hash_func_div);
    printf("Searching for key 10 after removal: %d (Expected error and -1)\n", search(my_hash, 10, hash_func_div));
    
    // Ensure the rest of the chain at that bucket is still intact
    printf("Verifying key 23 still exists: %d (Expected: 200)\n", search(my_hash, 23, hash_func_div));

    printf("\n=== 4. Testing Invalid Key Search ===\n");
    int missing = search(my_hash, 999, hash_func_div);
    
    printf("\n=== 5. Cleaning Up Memory ===\n");
    // Free nodes bucket by bucket
    for (int i = 0; i < TABLE_SIZE; i++) {
        node *curr = my_hash->table[i];
        while (curr != NULL) {
            node *temp = curr;
            curr = curr->next;
            free(temp);
        }
    }
    // Free table structure pointers
    free(my_hash->table);
    free(my_hash);
    printf("Hash table memory fully freed. Test complete!\n");

    return 0;
}
