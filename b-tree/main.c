#include "btree.h"

/* recursive search, unlike find_key which only checks one node */
static bool contains(tnode *node, int key)
{
    if (node == NULL)
        return false;

    int i = 0;
    while (i < node->size && key > node->keys[i])
        i++;

    if (i < node->size && node->keys[i] == key)
        return true;
    if (node->isLeaf)
        return false;

    return contains(node->children[i], key);
}

static void free_tree(tnode *node)
{
    if (node == NULL)
        return;

    if (!node->isLeaf)
        for (int i = 0; i <= node->size; i++)
            free_tree(node->children[i]);

    free(node);
}

static int read_int(const char *prompt, int *out)
{
    char line[128];
    printf("%s", prompt);
    if (fgets(line, sizeof line, stdin) == NULL)
        return 0;
    return sscanf(line, "%d", out) == 1;
}

int main(void)
{
    tnode *root = NULL;
    char line[128];

    for (;;) {
        printf("\n--- B-Tree (CAP=%d, MIN=%d) ---\n", CAP, MIN_KEYS);
        printf("1 insert   2 delete   3 preorder   4 inorder   5 search   0 exit\n> ");

        if (fgets(line, sizeof line, stdin) == NULL)
            break;

        int op;
        if (sscanf(line, "%d", &op) != 1)
            continue;
        if (op == 0)
            break;

        if (op == 3) {
            if (root == NULL)
                printf("(empty)\n");
            else
                preorder(root);
            continue;
        }
        if (op == 4) {
            if (root == NULL)
                printf("(empty)\n");
            else {
                inorder(root);
                printf("\n");
            }
            continue;
        }
        if (op < 1 || op > 5) {
            printf("invalid option\n");
            continue;
        }

        int key;
        if (!read_int("key: ", &key))
            continue;

        switch (op) {
        case 1:
            insert_val(&root, key);
            printf("inserted %d\n", key);
            break;
        case 2:
            delete_val(&root, key);
            printf("deleted %d (if it existed)\n", key);
            break;
        case 5:
            printf("%d is %s\n", key, contains(root, key) ? "present" : "absent");
            break;
        }
    }

    free_tree(root);
    printf("bye\n");
    return 0;
}
