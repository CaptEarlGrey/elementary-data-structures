#include "btree.h"

tnode *create_node(bool isLeaf)
{
    tnode *newNode = malloc(sizeof(tnode));
    newNode->size = 0;
    for (int i = 0; i < CAP + 1; i++)
        newNode->children[i] = NULL;
    newNode->isLeaf = isLeaf;
    return newNode;
}

//idx is the parent->children index of the to be splitted node
//this function assumes the parent node is not yet full
void split_node(tnode *parent, int idx)
{
    tnode *orig_c = parent->children[idx]; // to be splitted child
    int mid_idx = CAP / 2; // orig child middle index
    int mid_val = orig_c->keys[mid_idx]; // orig child middle value

    //orig_c contains only elements before middle
    orig_c->size = CAP / 2; 

    //new_c contains element after middle in orig
    tnode *new_c = create_node(orig_c->isLeaf);
    new_c->size = CAP / 2;
    for (int i = mid_idx + 1; i < CAP; i++)
        new_c->keys[i - mid_idx - 1] = orig_c->keys[i];

    //add children from orig_c to new_c if orig_c is not leaf
    if(!orig_c->isLeaf){
        for (int i = mid_idx + 1; i <= CAP; i++)
            new_c->children[i - mid_idx - 1] = orig_c->children[i];
    }

    //insert orig middle element into parent
    parent->size++;
    for (int i = parent->size - 1; i >= idx + 1; i--)
        parent->keys[i] = parent->keys[i - 1]; // shift parent keys
    parent->keys[idx] = mid_val;

    //insert new_c into parent->children
    int c_size = parent->size + 1; // children size = parent size + 1
    for (int i = c_size - 1; i >= idx + 2; i--)
        parent->children[i] = parent->children[i - 1];
    parent->children[idx + 1] = new_c;
}

//it assumes during the first function call, node is not full
//on the way down, if a child node is full, split it before inserting
void insert_non_full(tnode *node, int val)
{
    if(!node->isLeaf){ // searched to a non leaf node
        int idx = node->size - 1;
        while(idx >= 0 && node->keys[idx] > val)
            idx--;
        //to be inserted child node is full
        if(node->children[idx + 1]->size == CAP){
            split_node(node, idx + 1);
            if(val < node->keys[idx + 1])
                insert_non_full(node->children[idx + 1], val);
            else
                insert_non_full(node->children[idx + 2], val);
        }
        //directly insert recursively if child node is not full
        else
            insert_non_full(node->children[idx + 1], val);
    }
    else{ // searched to a leaf node
        int idx = node->size - 1;
        while(idx >= 0 && node->keys[idx] > val){
            node->keys[idx + 1] = node->keys[idx];
            idx--;
        }
        node->keys[idx + 1] = val;
        node->size++;
    }
}

//this function guarantee the starting node of insert_non_full is not full
//so insert_non_full can be safely used
void insert_val(tnode **root, int val)
{
    if(*root == NULL)
        *root = create_node(true);
    if ((*root)->size == CAP){
        tnode *parent = create_node(false);
        parent->children[0] = *root;
        split_node(parent, 0);
        *root = parent;
    }
    insert_non_full(*root, val);
}

//check if a key exists in current node
//if true, return the index, else, return -1
int find_key(tnode *node, int key)
{
    if(node == NULL)
        return -1;
    for (int i = 0; i < node->size; i++){
        if(node->keys[i] == key)
            return i;
    }
    return -1;
}

//return the predecessor's value
int predecessor(tnode *node)
{
    if(node == NULL || node->size == 0)
        return -1;
    if(node->isLeaf)
        return node->keys[node->size - 1];
    else
        return predecessor(node->children[node->size]);
}

//return the successor's value
int successor(tnode *node)
{
    if(node == NULL || node->size == 0)
        return -1;
    if(node->isLeaf)
        return node->keys[0];
    else
        return successor(node->children[0]);
}

//remove a key from the key array
int remove_key(int *arr, int *size, int idx)
{
    int removed_key = arr[idx];
    for (int i = idx; i < (*size) - 1; i++)
        arr[i] = arr[i + 1];
    (*size)--;
    return removed_key;
}

//remove a child from a children array (won't free it)
//idx is the index in parent->children array
tnode *remove_child(tnode *node, int idx)
{
    if(node == NULL)
        return NULL;
    tnode *remove_child = node->children[idx];
    for (int i = idx; i <= node->size - 1; i++)
        node->children[i] = node->children[i + 1];
    return remove_child;
}

//merge parent's idx key and its right child into its left child
void merge_node(tnode *parent, int idx)
{
    tnode *l_child = parent->children[idx];
    tnode *r_child = parent->children[idx + 1];
    //store left child's original size
    int orig_size = l_child->size;
    l_child->size += (1 + r_child->size);
    //merge parent's idx key into left child
    l_child->keys[orig_size] = parent->keys[idx];
    //merge right child into left child
    for (int i = 0; i < r_child->size; i++)
        l_child->keys[i + orig_size + 1] = r_child->keys[i];
    //if right child is non-leaf, move its children to left node
    if (!r_child->isLeaf){
        for (int i = 0; i < r_child->size + 1; i++)
            l_child->children[i + orig_size + 1] = r_child->children[i];
    }
    //delete right child from parent's children array
    free(remove_child(parent, idx + 1));
    //delete parent's idx key from key array
    remove_key(parent->keys, &(parent->size), idx);
}

//case 3.1.1
void rotate_left(tnode *parent, int target_idx)
{
    if(parent == NULL)
        return;
    tnode *target = parent->children[target_idx];
    tnode *r_sibling = parent->children[target_idx + 1];
    //increment target's node size, move parent's target_idx key to its end
    target->keys[target->size++] = parent->keys[target_idx];
    //move the first child of right sibling to target node's end
    target->children[target->size] = remove_child(r_sibling, 0);
    //replace parent's target_idx key with first key of right sibling
    parent->keys[target_idx] = remove_key(r_sibling->keys, &r_sibling->size, 0);
}

//case 3.1.2
void rotate_right(tnode *parent, int target_idx)
{
    if(parent == NULL)
        return;
    tnode *target = parent->children[target_idx];
    tnode *l_sibling = parent->children[target_idx - 1];
    //increment target's node size, move parent's target_idx - 1 key to its front
    target->size++;
    for(int i = target->size; i >= 1; i--){ // shift target to the right
        target->keys[i] = target->keys[i - 1]; // since we wont't access outside array, so no harms done
        target->children[i] = target->children[i - 1];
    }
    target->keys[0] = parent->keys[target_idx - 1];
    //move last child of left sibling to target node's front
    target->children[0] = remove_child(l_sibling, l_sibling->size);
    //replace parent's target_idx - 1 key with last key of left sibling
    parent->keys[target_idx - 1] = remove_key(l_sibling->keys, &l_sibling->size, l_sibling->size - 1);
}

void delete_helper(tnode *node, int val)
{
    int idx = find_key(node, val);
    //key is inside current node (case 1 / 2)
    if(idx != -1){
        //case 1: current node is leaf
        if(node->isLeaf){
            remove_key(node->keys, &(node->size), idx);
            return;
        }

        //case 2.1: left >= MIN_KEYS + 1
        //replace val with predecessor (largest in left subtree)
        if(node->children[idx]->size >= MIN_KEYS + 1){
            int pred_key = predecessor(node->children[idx]);
            if(pred_key == -1)
                return;
            node->keys[idx] = pred_key;
            //recurse so the replaced node can be safely deleted
            delete_helper(node->children[idx], pred_key);
            return;
        }

        //case 2.2: left <= MIN_KEYS, right >= MIN_KEYS + 1
        //replace val with successor (smallest in right subtree)
        else if(node->children[idx]->size <= MIN_KEYS && 
            node->children[idx + 1]->size >= MIN_KEYS + 1){
            int succ_key = successor(node->children[idx + 1]);
            if(succ_key == -1)
                return;
            node->keys[idx] = succ_key;
            //delete successor from successor node
            delete_helper(node->children[idx + 1], succ_key);
            return;
        }

        //case 2.3: left <= MIN_KEYS, right <= MIN_KEYS
        //merge the node with its right child and left child
        //then delete such node from the merged node
        else if(node->children[idx]->size <= MIN_KEYS && 
            node->children[idx + 1]->size <= MIN_KEYS){
            merge_node(node, idx);
            delete_helper(node->children[idx], val);
        }
    }

    //key is not inside current node (case 3)
    //this case is to ensure parent node >= MIN_KEYS + 1
    else{
        if(node->isLeaf)
            return;
        //target child: the subtree's root which to be deleted node resides
        int target_idx;
        for (target_idx = 1; target_idx < node->size; target_idx++){
            if(val < node->keys[target_idx] && val > node->keys[target_idx - 1])
                break;
        }
        if(target_idx == node->size){
            if(val < node->keys[0])
                target_idx = 0;
            if(val > node->keys[node->size -1])
                target_idx = node->size;
        }
        tnode *target = node->children[target_idx];

        //target child's left and right sibling
        tnode *l_sibling = NULL;
        if (target_idx != 0)
            l_sibling = node->children[target_idx - 1];
        tnode *r_sibling = NULL;
        if(target_idx != node->size)
            r_sibling = node->children[target_idx + 1];

        //case 3.0: target_child >= MIN_KEYS, do nothing, just recurse down
        //other cases assumes target_child == MIN_KEYS
        if(target->size > MIN_KEYS){
            delete_helper(target, val);
            return;
        }

        //case 3.1: at least one adjacent sibling >= MIN_KEYS + 1
        if(((l_sibling != NULL) ? l_sibling->size >= MIN_KEYS + 1 : false) || 
            ((r_sibling != NULL) ? r_sibling->size >= MIN_KEYS + 1 : false)){
            if(r_sibling == NULL || ((l_sibling != NULL && 
                r_sibling != NULL) && l_sibling->size >= r_sibling->size))
                rotate_right(node, target_idx);
            else
                rotate_left(node, target_idx);
            //recurse down so tree structure can be maintained
            delete_helper(node->children[target_idx], val);
            return;
        }

        //case 3.2: both siblings == MIN_KEYS
        //select one of the sibling, and merge, along with target, into parent
        else{
            if(l_sibling == NULL){
                merge_node(node, target_idx);
                delete_helper(node->children[target_idx], val);
            }
            else{
                merge_node(node, target_idx - 1);
                delete_helper(node->children[target_idx - 1], val);
            }
        }
    }
}

void delete_val(tnode **root, int val)
{
    if(*root == NULL)
        return;
    delete_helper(*root, val);
    if ((*root)->size == 0){
        tnode *old = *root;
        *root = old->isLeaf ? NULL : old->children[0];
        free(old);
    }
}

void preorder(tnode *root)
{
    if(root != NULL){
        for (int i = 0; i < root->size; i++)
            printf("%d ", root->keys[i]);
        printf("\n");
        for (int i = 0; i <= root->size; i++)
            preorder(root->children[i]);
    }
}

void postorder(tnode *root)
{
    if(root != NULL){
        for (int i = 0; i <= root->size; i++)
            preorder(root->children[i]);
        for (int i = 0; i < root->size; i++)
            printf("%d ", root->keys[i]);
        printf("\n");
    }
}

void inorder(tnode *root)
{
    if(root != NULL){
        for (int i = 0; i < root->size; i++){
            inorder(root->children[i]);
            printf("%d ", root->keys[i]);
        }
        inorder(root->children[root->size]);
    }
}