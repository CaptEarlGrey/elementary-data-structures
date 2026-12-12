#include "bstree.h"

tnode *create_node(int val)
{
    tnode *newNode = malloc(sizeof(tnode));
    newNode->data = val;
    newNode->left = newNode->right = NULL;
    return newNode;
}

void destroy_tree(tnode *node)
{
    if(node != NULL){
        destroy_tree(node->left);
        destroy_tree(node->right);
        free(node);
    }
}

tnode *find(tnode *node, int val)
{
    if(node == NULL)
        return NULL;
    if(node->data < val)
        return find(node->right, val);
    else if(node->data > val)
        return find(node->left, val);
    else // node found
        return node;
}

tnode *find_min(tnode *node)
{
    if(node == NULL)
        return NULL;
    else if(node->left == NULL)
        return node;
    else
        find_min(node->left);
}

tnode *find_max(tnode *node)
{
    if(node == NULL)
        return NULL;
    else if(node->right == NULL)
        return node;
    else
        find_max(node->right);
}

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
            //1 right child case (though 0 child can also use this)
            if(node->left == NULL)
                node = node->right;
            //1 left child case
            else if(node->right == NULL)
                node = node->left;
            free(temp);
            return node;
        }
    }
    return node;
}

//root => left => right
void preorder(tnode *node)
{
    if(node != NULL){
        printf("%d ", node->data);
        preorder(node->left);
        preorder(node->right);
    }
}

//left => root => right
void inorder(tnode *node)
{
    if(node != NULL){
        preorder(node->left);
        printf("%d ", node->data);
        preorder(node->right);
    }
}

//left => right => root
void postorder(tnode *node)
{
    if(node != NULL){
        preorder(node->left);
        preorder(node->right);
        printf("%d ", node->data);
    }
}

int tree_height(tnode *node)
{
    if(node == NULL)
        return -1;
    int h_left = tree_height(node->left);
    int h_right = tree_height(node->right);
    return 1 + ((h_left > h_right) ? h_left : h_right);
}

bool has_path_sum(tnode *node, int sum)
{
    if(node == NULL)
        return false;
    if(node->left == NULL && node->right == NULL)
        return node->data == sum;
    bool left_path = has_path_sum(node->left, sum - node->data);
    bool right_path = has_path_sum(node->right, sum - node->data);
    return left_path || right_path;
}

tnode *mirror(tnode *node)
{
    if(node == NULL)
        return NULL;
    tnode *temp = node->left;
    node->left = mirror(node->right);
    node->right = mirror(temp);
    return node;
}