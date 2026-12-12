# Binary Search Tree

-----------------

## tree structure

```clike
typedef struct tnode{
    int data;
    struct tnode *left;
    struct tnode *right;
} tnode;
```

## insertion

```clike
tnode *insert_node(tnode *node, int val)
{
    if(node == NULL){
        tnode *newNode = create_node(val);
        //node was found, return it so it can be added to the tree
        return newNode;
    }
    else if(node->data < val)
        node->right = insert_node(node->right, val);
    else if(node->data > val)
        node->left = insert_node(node->left, val);
    //node wasn't found, return current node to maintain tree structure
    return node;
}
```

## deletion

```clike
tnode *delete_node(tnode *node, int val)
{
    if(node == NULL)
        return NULL;
    else if(node->data < val)
        node->right = delete_node(node->right, val);
    else if(node->data > val)
        node->left = delete_node(node->left, val);
    else{ // reached deletion node
        //two children case
        if (node->left != NULL && node->right != NULL){
            tnode *temp = find_min(node->right);
            node->data = temp->data;
            node->right = delete_node(node->right, temp->data);
            return node;
        }
        //zero or one child case
        else{
            tnode *temp = node;
            if(node->left == NULL)
                node = node->right;
            else if(node->right == NULL)
                node = node->left;
            free(temp);
            return node;
        }
    }
}
```
