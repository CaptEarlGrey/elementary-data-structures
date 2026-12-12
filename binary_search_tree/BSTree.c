#include "BSTree.h"

TNode* create(int val)
{
	TNode* newTNode = (TNode*)malloc(sizeof(TNode));
	newTNode->left = newTNode->right = NULL;
	newTNode->data = val;
	newTNode->count = 1;
	return newTNode;
}

TNode* insert(TNode* root, int val)
{
	TNode* current = root;
	TNode* parent = NULL;
	while (current != NULL) {
		if (val < current->data) {
			parent = current;
			current = current->left;
		}
		else if (val > current->data) {
			parent = current;
			current = current->right;
		}
		else if (val == current->data){
			current->count++;
			return root;
		}
	}
	TNode* newTNode = create(val);
	if (root == NULL) {
		root = newTNode;
		return root;
	}
	if (val < parent->data)
		parent->left = newTNode;
	else if (val > parent->data)
		parent->right = newTNode;
	return root;
}

/**
* @brief recursively search the binary tree
* @return return pointer to a tree node if found, otherwise return NULL
*/
TNode* recursive_search(TNode* root, int val)
{
	if (root == NULL || val == root->data)
		return root;
	if (val < root->data)
		return recursive_search(root->left, val);
	else
		return recursive_search(root->right, val);
}

/**
* @brief iteratively search the binary tree (more efficient)
* @return return pointer to a tree node if found, otherwise return NULL
*/
TNode* iterative_search(TNode* root, int val)
{
	TNode* current = root;
	while (current != NULL) {
		if (val < current->data)
			current = current->left;
		else if (val > current->data)
			current = current->right;
		else if (val == current->data)
			break;
	}
	return current;
}

TNode* minimum(TNode* root)
{
	TNode* current = root;
	while (current != NULL && current->left != NULL)
		current = current->left;
	return current;
}

TNode* maximum(TNode* root)
{
	TNode* current = root;
	while (current != NULL && current->right != NULL)
		current = current->right;
	return current;
}

TNode* parent(TNode* root, TNode* node)
{
	TNode* current = root;
	TNode* parent = NULL;
	while (current != NULL && current != node) {
		parent = current;
		if (node->data < current->data)
			current = current->left;
		else if (node->data > current->data)
			current = current->right;
	}
	if (current == NULL)
		return NULL;
	return parent;
}

//remove subtree u, move subtree v to u's position
//this function does not check whether moving the subtree follows BSTree rules
TNode* transplant(TNode* root, TNode* u, TNode* v)
{
	TNode* u_parent = parent(root, u);
	if (u_parent == NULL)
		root = v;
	else if (u == u_parent->left)
		u_parent->left = v;
	else
		u_parent->right = v;
	return root;
}

TNode* iterative_delete(TNode* root, int val)
{
	TNode* node = iterative_search(root, val);
	if (node == NULL)
		return root;
	if (node->count > 1) {
		node->count--;
		return root;
	}
	if (node->right == NULL)
		root = transplant(root, node, node->left);
	else if (node->left == NULL)
		root = transplant(root, node, node->right);
	else {
		TNode* right_min = minimum(node->right);
		if (node->right != right_min) {
			root = transplant(root, right_min, right_min->right);
			right_min->right = node->right;
		}
		root = transplant(root, node, right_min);
		right_min->left = node->left;
	}
	free(node);
	return root;
}

TNode* recursive_delete(TNode* root, int val)
{
	if (root == NULL)
		return root;
	if (root->data < val)
		root->right = recursive_delete(root->right, val);
	else if (root->data > val)
		root->left = recursive_delete(root->left, val);
	else {
		if (root->count > 1) {
			root->count--;
			return root;
		}
		if (root->left == NULL) {
			TNode* temp = root->right;
			free(root);
			return temp;
		}
		else if (root->right == NULL) {
			TNode* temp = root->left;
			free(root);
			return temp;
		}
		//right and left node are both not NULL
		else {
			TNode* temp = minimum(root->right);
			root->data = temp->data;
			root->count = temp->count;
			//if the tree doesn't have duplicates, the following single line would suffice:
			//root->right = recursive_delete(root->right, temp->data);
			root->right = remove_min_node(root->right);
		}
	}
	return root;
}

TNode* remove_min_node(TNode* root)
{
	if (root->left == NULL) {
		TNode* right = root->right;
		free(root);
		return right;
	}
	root->left = remove_min_node(root->left);
	return root;
}

//preorder traversal: root -> left -> right
void preorder(TNode* root, TNode** TNodeArr, int* index)
{
	if (root == NULL)
		return;
	TNodeArr[*index] = root;
	(*index)++;
	preorder(root->left, TNodeArr, index);
	preorder(root->right, TNodeArr, index);
}

//inorder traversal: left -> root -> right
void inorder(TNode* root, TNode** TNodeArr, int* index)
{
	if (root == NULL)
		return;
	inorder(root->left, TNodeArr, index);
	TNodeArr[*index] = root;
	(*index)++;
	inorder(root->right, TNodeArr, index);
}

//postorder traversal: left -> right -> root
void postorder(TNode* root, TNode** TNodeArr, int* index)
{
	if (root == NULL)
		return;
	postorder(root->left, TNodeArr, index);
	postorder(root->right, TNodeArr, index);
	TNodeArr[*index] = root;
	(*index)++;
}

void swap(int* a, int* b)
{
	int temp = *a;
	*a = *b;
	*b = temp;
}

TNode* random_insert(TNode* root, int arr[], int size)
{
	//Fisher-Yates shuffle algorithm
	for (int i = size - 1; i >= 0; i--) {
		int pos = rand() % (i + 1);
		swap(&arr[i], &arr[pos]);
	}
	for (int i = 0; i < size; i++) {
		root = insert(root, arr[i]);
	}
	return root;
}

void print_tree(TNode** TNodeArr, int size)
{
	int i = 0;
	for (int i = 0; i < size; i++) {
		printf("%d ", TNodeArr[i]->data);
		if (TNodeArr[i]->count > 1)
			printf("\b(duplicates: %d) ", TNodeArr[i]->count);
	}
	printf("\n");
}