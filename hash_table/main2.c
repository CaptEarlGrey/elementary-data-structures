#include "hash2.h"

int main() 
{
    printf("=== 1. Initializing Open-Addressed Hash Table ===\n");
    hash_t *my_hash = create_hash();

    // Verify all slots initialized to NULL by calloc
    for (int i = 0; i < TABLE_SIZE; i++) {
        assert(my_hash->table[i] == NULL);
    }
    printf("Table initialized successfully.\n\n");

    printf("=== 2. Testing Linear Probing & Collision Handling ===\n");
    // Keys 2, 10, and 18 all yield (Key % 8 == 2). They will collide perfectly!
    insert(my_hash, 2,  200,  hash_func_div, probe_linear); // Goes to index 2
    insert(my_hash, 10, 1000, hash_func_div, probe_linear); // Collides -> Goes to index 3
    insert(my_hash, 18, 1800, hash_func_div, probe_linear); // Collides -> Goes to index 4

    printf("Searching key 10: %d (Expected: 1000)\n", search(my_hash, 10, hash_func_div, probe_linear));
    printf("Searching key 18: %d (Expected: 1800)\n", search(my_hash, 18, hash_func_div, probe_linear));

    printf("\n=== 3. Testing Deletion & Tombstone Placement ===\n");
    // Remove the middle element "10" at index 3
    hash_remove(my_hash, 10, hash_func_div, probe_linear);
    
    // Ensure "10" is gone
    int search_deleted = search(my_hash, 10, hash_func_div, probe_linear);
    printf("Searching for deleted key 10: %d (Expected: -1 / Search failed)\n", search_deleted);

    // CRITICAL TEST: Search past the tombstone to find key 18 at index 4
    printf("Searching key 18 past tombstone...\n");
    int search_past = search(my_hash, 18, hash_func_div, probe_linear);
    printf("Found value: %d (Expected: 1800)\n", search_past);
    assert(search_past == 1800); 


    printf("\n=== 4. Testing Reusing Tombstone Slots ===\n");
    // Insert a new key that hashes to index 2. It should notice index 3 is a tombstone and claim it!
    insert(my_hash, 26, 2600, hash_func_div, probe_linear); // 26 % 8 = 2 -> shifts to index 3
    printf("Searching key 26 in reclaimed slot: %d (Expected: 2600)\n", search(my_hash, 26, hash_func_div, probe_linear));

    printf("\n=== 5. Testing Quadratic Probing (Triangular) ===\n");
    // Clear out our table hooks manually to reset for a clean quadratic test
    for(int i = 0; i < TABLE_SIZE; i++) {
        if(my_hash->table[i] != NULL && my_hash->table[i] != tombstone) {
            free(my_hash->table[i]);
        }
        my_hash->table[i] = NULL;
    }

    // Keys 0, 8, and 16 all yield (Key % 8 == 0).
    insert(my_hash, 0,  99,  hash_func_div, probe_quadratic); // Index: (0 + 0) % 8 = 0
    insert(my_hash, 8,  88,  hash_func_div, probe_quadratic); // Index: (0 + 1*(2)/2) % 8 = 1
    insert(my_hash, 16, 166, hash_func_div, probe_quadratic); // Index: (0 + 2*(3)/2) % 8 = 3 (Skips index 2!)

    printf("Quadratic Search key 16: %d (Expected: 166)\n", search(my_hash, 16, hash_func_div, probe_quadratic));

    printf("\n=== 6. Global Memory Cleanup ===\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (my_hash->table[i] != NULL && my_hash->table[i] != tombstone) {
            free(my_hash->table[i]);
        }
    }
    free(my_hash->table);
    free(my_hash);
    printf("All memory cleared successfully. Open addressing testing complete!\n");

    return 0;
}
