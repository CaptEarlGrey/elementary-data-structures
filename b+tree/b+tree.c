#include "b+tree.h"

tnode *create_node(bool isLeaf)
{
    tnode *newNode = malloc(sizeof(tnode));
    newNode->size = 0;
    for (int i = 0; i < CAP + 1; i++)
        newNode->children[i] = NULL;
    newNode->next = NULL;
    newNode->isLeaf = isLeaf;
    return newNode;
}

//similar to split_node in B-tree (also assumes parent node is not yet full)
//however, leaf node copies instead of moves to parent
void split_node(tnode *parent, int idx)
{
    tnode *orig_c = parent->children[idx];
    int mid_idx = CAP / 2;
    int mid_val = orig_c->keys[mid_idx];

    //split leaf node case
    if(orig_c->isLeaf){
        //original child only have keys before the middle
        orig_c->size = mid_idx;

        //new child contains keys from middle to the end (including middle)
        tnode *new_c = create_node(true);
        new_c->size = CAP / 2 + 1;
        for (int i = mid_idx; i < CAP; i++)
            new_c->keys[i - mid_idx] = orig_c->keys[i];
        
        //copy middle value into parent
        parent->size++;
        for(int i = parent->size - 1; i >= idx + 1; i--)
            parent->keys[i] = parent->keys[i - 1]; // shift the keys right
        parent->keys[idx] = mid_val; // copy the value into it

        //insert new child into parent
        for (int i = parent->size; i >= idx + 2; i--)
            parent->children[i] = parent->children[i - 1]; // shift children
        parent->children[idx + 1] = new_c; // insert the new child 

        //update the pointers in the leaf linked list
        //orig_c => new_c => orig_c's next
        new_c->next = orig_c->next;
        orig_c->next = new_c;
    }
    //split internal (non-leaf) node case same as B-tree's split node 
    //except orig_c must be non-leaf here, comments are omitted
    else{
        orig_c->size = mid_idx;

        tnode *new_c = create_node(false);
        new_c->size = CAP / 2;
        for (int i = mid_idx + 1; i < CAP; i++)
            new_c->keys[i - mid_idx - 1] = orig_c->keys[i];

        for (int i = mid_idx + 1; i <= CAP; i++)
            new_c->children[i - mid_idx - 1] = orig_c->children[i];
        
        parent->size++;
        for(int i = parent->size - 1; i >= idx + 1; i--)
            parent->keys[i] = parent->keys[i - 1];
        parent->keys[idx] = mid_val;

        for (int i = parent->size; i >= idx + 2; i--)
            parent->children[i] = parent->children[i - 1];
        parent->children[idx + 1] = new_c;
    }
}

//assumes the first time its called, node is not full
void insert_non_full(tnode *node, int val)
{
    if(!node->isLeaf){
        //search which child to go down to next
        int idx = node->size - 1;
        while(idx >= 0 && node->keys[idx] > val)
            idx--;
        //checks if children is full
        if(node->children[idx + 1]->size == CAP){
            split_node(node, idx + 1);
            //determine which splitted children to go down to next
            if(val < node->keys[idx + 1])
                insert_non_full(node->children[idx + 1], val);
            if(val >= node->keys[idx + 1])
                insert_non_full(node->children[idx + 2], val);
        }
        else //not full, then insert directly
            insert_non_full(node->children[idx + 1], val);
    }
    else{ //current node is leaf, we can insert now
        //the first if already makes sure leaf is not full
        int idx = node->size - 1;
        node->size++;
        //search the insertion position
        while(idx >= 0 && node->keys[idx] > val){
            node->keys[idx + 1] = node->keys[idx];
            idx--;
        }
        node->keys[idx + 1] = val;
    }
}

//makes sure when insert_non_full is called, node is not full
void insert_val(tnode **root, int val)
{
    if(*root == NULL)
        *root = create_node(true);
    if((*root)->size == CAP){
        tnode *parent = create_node(false);
        parent->children[0] = *root;
        split_node(parent, 0);
        *root = parent;
    }
    insert_non_full(*root, val);
}

//borrow the last key in parent->children[idx - 1] to parent->children[idx]
void borrow_left(tnode *parent, int idx)
{
    tnode *left = parent->children[idx - 1];

    //modify the idx - 1 separator key in parent
    parent->keys[idx - 1] = left->keys[left->size - 1];

    //add the last key in left into left->next
    left->next->size++;
    for (int i = left->next->size - 1; i >= 1; i--)
        left->next->keys[i] = left->next->keys[i - 1];
    left->next->keys[0] = left->keys[left->size - 1];

    //remove the last key from left
    left->size--;
}

//borrow the first key in parent->children[idx + 1] to parent->children[idx]
void borrow_right(tnode *parent, int idx)
{
    tnode *curr = parent->children[idx];

    //modify the idx separator key in parent
    parent->keys[idx] = curr->next->keys[0];

    //add the first key in curr->right into curr
    curr->size++;
    curr->keys[curr->size - 1] = curr->next->keys[0];

    //remove the first key from right
    for (int i = 0; i <= curr->next->size - 2; i++)
        curr->next->keys[i] = curr->next->keys[i + 1];
    curr->size--;
}

//suppose curr is parent->children[idx], this function merge curr->next 
//into curr, also modifies the separators in the parent keys
void merge_node(tnode *parent, int idx)
{
    tnode *curr = parent->children[idx];

    //merge the values in curr->next into curr
    curr->size += curr->next->size;
    for (int i = 0; i < curr->next->size; i++)
        curr->keys[curr->size - 1 + i] = curr->next->keys[i];
    
    //remove the idx key in parent and shift the keys after it
    for (int i = idx; i <= parent->size - 2; i++)
        parent->keys[idx] = parent->keys[idx + 1];
    
    //remove and free curr->next from the linked list
    tnode *temp = curr->next;
    curr->next = temp->next;
    free(temp);

    //shift the children after idx + 1 in parent
    for (int i = idx + 1; i <= parent->size - 1; i++)
        parent->children[i] = parent->children[i + 1];
    parent->size--;
}

//remove a key at this exact node
void remove_key(tnode *node, int key)
{
    for(int i = 0; i < node->size; i++){
        if(node->keys[i] == key){
            for(int j = i; j <= node->size - 2; j++)
                node->keys[j] = node->keys[j + 1];
            node->size--;
            return;
        }
    }
}

//assume node is not a leaf at first
void delete_helper(tnode *node, int val)
{
    //find the target child
    int idx = node->size - 1;
    while(idx >= 0 && node->keys[idx] > val)
        idx--;

    tnode *left = (idx != -1) ? node->children[idx] : NULL;
    tnode *target = node->children[idx + 1];
    tnode *right = (idx != node->size - 1) ? node->children[idx + 2] : NULL;

    //the target child is leaf
    if(target->isLeaf){
        //remove the key directly (consider underflow later)
        remove_key(target, val);

        //underflowed
        if(target->size < MIN_KEYS){
            //case 1: both left and right child's keys count are MIN_KEYS
            //  we merge target into left or right into target
            if ((left != NULL) ? (left->size == MIN_KEYS) : true && 
                (right != NULL) ? (right->size == MIN_KEYS) : true){
                if(left == NULL){ // left is NULL case
                    //merge right into target
                    merge_node(node, idx + 1);
                    delete_helper(target, val);
                }
                else{ // right is NULL or both are not NULL case
                    //merge target into left
                    merge_node(node, idx);
                    delete_helper(node->children[idx], val);
                }
            }
            //case 2: at least one child's key count is larger than MIN_KEYS
            //  if that child is left: we borrow the last key in left
            //  if that child is right: we borrow the first key in right
            else{
                if(left == NULL)
                    borrow_right(node, idx + 1);
                else
                    borrow_left(node, idx + 1);
                delete_helper(target, val);
            }
        }
    }

    //recurse downward
    delete_helper(target, val);

}

void delete_val(tnode **root, int val)
{
    if(*root == NULL)
        return;

    //if root is leaf, just delete the value without calling helper
    if((*root)->isLeaf){
        remove_key(*root, val);
        return;
    }

    //safe to call helper now
    delete_helper(*root, val);
}