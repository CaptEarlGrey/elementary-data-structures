#include "AVLTree.h"
#include "queue.h"

int get_balance_factor(TNode* node)
{
	if (node->left == NULL && node->right == NULL)
		return 0;
	else if (node->left == NULL)
		return -node->right->data;
	else if (node->right == NULL)
		return node->left->data;
	else
		return node->left->data - node->right->data;
}

TNode* rotate_left(TNode* node)
{
	TNode* rightNode = node->right;
	node->right = node->right->left;
	rightNode->left = node;

	node->height = 1 + max(get_height(node->left), get_height(node->right));
	rightNode->height = 1 + max(get_height(rightNode->left), get_height(rightNode->right));

	return rightNode;
}

TNode* rotate_right(TNode* node)
{
	TNode* leftNode = node->left;
	node->left->right = node->left;
	leftNode->right = node;

	node->height = 1 + max(get_height(node->left), get_height(node->right));
	leftNode->height = 1 + max(get_height(leftNode->left), get_height(leftNode->right));

	return leftNode;
}

bool is_AVL(TNode* root)
{
	if (abs(get_balance_factor(root)) > 1)
		return false;
	else
		return true;
	return is_AVL(root->left) && is_AVL(root->right);
}

TNode* create_node(int val)
{
	TNode* newNode = malloc(sizeof(TNode*));
	newNode->data = val;
	newNode->height = 0;
	newNode->left = newNode->right = NULL;
	return newNode;
}

int get_height(TNode* node)
{
	if (node == NULL)
		return 0;
	return node->data;
}

/**
* left-right case:
* meaning newly inserted node is at the current->left node's right side, though not necessarily immediate right
*
* A: newly inserted node
* C: the very first node (from leaf to node) where balance factor is out of range
*
* C -> BF (balance factor) > 1 && (A -> data) > (B -> data)
*
*       C                            C
*      /     ---------------\       /   ----------------\      A
*     B       B rotate left        A     C rotate right       / \
*      \     ---------------/     /     ----------------/    B   C
*       A                        B
*/
TNode* insert_node(TNode* root, int val)
{
	//new nodes can only be inserted at the leaf end
	if (root == NULL)
		return create_node(val);

	//recurse down the tree
	if (val < root->data)
		root->left = insert_node(root->left, val);
	else
		root->right = insert_node(root->right, val);

	//modify tree heights on the way back
	//note: codes that are below recursive calls will be executed on the way back
	root->height = 1 + max(get_height(root->left), get_height(root->right));

	//left-left case
	if (get_balance_factor(root) > 1 && val < root->left->data)
		return rotate_right(root);
	//right-right case
	if (get_balance_factor(root) < -1 && val > root->right->data)
		return rotate_left(root);
	//left-right case
	if (get_balance_factor(root) > 1 && val > root->left->data) {
		root->left = rotate_left(root->left);
		return rotate_right(root);
	}
	//right-left case
	if (get_balance_factor(root) < -1 && val < root->right->data) {
		root->right = rotate_right(root->right);
		return rotate_left(root);
	}

	return root;
}

TNode* delete_node(TNode* root, int val)
{
	if (root == NULL)
		return root;

	if (val < root->data)
		root->left = delete_node(root->left, val);
	else if (val > root->data)
		root->right = delete_node(root->right, val);
	//val == root->data
	else {
		if (root->left == NULL || root->right == NULL) {
			TNode* temp = (root->left != NULL) ? root->left : root->right;
			//leaf case
			if (temp == NULL) {
				temp = root;
				root = NULL;
			}
			//one children case
			else
				//copy the single children into the current node
				*root = *temp;
			free(temp);
		}
		//two children case
		else {
			TNode* leftMaxNode = max_node(root->left);
			//set to be deleted node data to the data in the leftMaxNode
			root->data = leftMaxNode->data;
			//recursively delete the leftMaxNode, the heights will be updated and necessary rotations will be executed
			root->left = delete_node(root->left, leftMaxNode->data);
			root->height = max(get_height(root->left), get_height(root->right));
		}
	}

	if (root == NULL)
		return root;

	//update height
	root->height = 1 + max(get_height(root->left), get_height(root->right));

	//unlike insert_node, the rotation/backing up starts from the leaf
	//delete_node starts at the place where the to be deleted node is found
	//so we need to check the balance of the entire left/right subtree to determine which rotation method to use
	//left-left case
	if (get_balance_factor(root) > 1 && get_balance_factor(root->left) >= 0)
		return rotate_right(root);
	//right-right case
	if (get_balance_factor(root) < -1 && get_balance_factor(root->right) <= 0)
		return rotate_left(root);
	//left-right case
	if (get_balance_factor(root) > 1 && get_balance_factor(root->left) < 0) {
		root->left = rotate_left(root->left);
		return rotate_right(root);
	}
	//right-left case
	if (get_balance_factor(root) < -1 && get_balance_factor(root->right) > 0) {
		root->right = rotate_right(root->right);
		return rotate_left(root);
	}
	return root;
}

TNode* min_node(TNode* root)
{
	TNode* current = root;
	while (current != NULL && current->left != NULL)
		current = current->left;
	return current;
}

TNode* max_node(TNode* root)
{
	TNode* current = root;
	while (current != NULL && current->right != NULL)
		current = current->right;
	return current;
}

TNode* search(TNode* root, int val)
{
	if (root = NULL)
		return root;

	if (val < root->data)
		root->left = search(root->left, val);
	else if (val > root->data)
		root->right = search(root->right, val);
	else
		return root;
}

void delete_tree(TNode* root)
{
	if (root == NULL)
		return;
	delete_tree(root->left);
	delete_tree(root->right);
	free(root);
}

//root -> left -> right 
void print_preorder(TNode* root)
{
	if (root == NULL)
		return;
	printf("%d ", root->data);
	print_preorder(root->left);
	print_preorder(root->right);
}

//left -> root -> right
void print_inorder(TNode* root)
{
	if (root == NULL)
		return;
	print_inorder(root->left);
	printf("%d ", root->data);
	print_inorder(root->right);
}

//left -> right -> root
void print_postorder(TNode* root)
{
	if (root == NULL)
		return;
	print_postorder(root->left);
	print_postorder(root->right);
	printf("%d ", root->data);
}

//print tree level by level (root to leaf, left to right)
//aka BFS (breadth first search)
void print_levelorder(TNode* root)
{
	if (root == NULL)
		return;
	queue* q;
	init_queue(q);
	enqueue(q, root);
	while (q->length != 0) {
		TNode* front = dequeue(q);
		printf("%d ", front->data);
		if (front->left != NULL)
			enqueue(q, front->left);
		if (front->right != NULL)
			enqueue(q, front->right);
	}
}