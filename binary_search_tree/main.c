#include "BSTree.h"

int main()
{
	srand(time(0));

	//Test 0
	printf("Test 0: Creating Tree\n");
	int arr[11] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 10 };
	TNode* root = NULL;
	root = random_insert(root, arr, 11);
	int index = 0;
	TNode* TNodeArr[MAX];
	printf("-------------------------\n");

	//Test 1
	printf("Test 1: Tree Traversal\n");
	printf("Preorder traversal:\n");
	preorder(root, TNodeArr, &index);
	print_tree(TNodeArr, index);
	index = 0;

	printf("Inorder traversal:\n");
	inorder(root, TNodeArr, &index);
	print_tree(TNodeArr, index);
	index = 0;

	printf("Postorder traversal:\n");
	postorder(root, TNodeArr, &index);
	print_tree(TNodeArr, index);
	index = 0;
	printf("-------------------------\n");

	//Test 2
	printf("Test 2: Searching Algorithms\n");
	printf("Recursive search:\n");
	TNode* target1 = NULL;
	printf("Searching for element 8...(should be inside)\n");
	target1 = recursive_search(root, 8);
	if (target1 != NULL)
		printf("Element %d(should be 8) is inside the tree\n", target1->data);
	else
		printf("Element 8 is not inside the tree\n");

	printf("Iterative search:\n");
	TNode* target2 = NULL;
	printf("Searching for element 16...(should not be inside)\n");
	target2 = iterative_search(root, 16);
	if (target2 != NULL)
		printf("Element %d(should be 16) is inside the tree\n", target2->data);
	else
		printf("Element 16 is not inside the tree\n");
	printf("-------------------------\n");

	//Test 3
	printf("Test 3: Node Deletion\n");
	printf("Recursive Delete:\nDeleting element 8...\n");
	root = recursive_delete(root, 8);
	assert(root != NULL);
	TNode* target3 = NULL;
	printf("Searching for 8...(should not be inside)\n");
	target3 = iterative_search(root, 8);
	if (target3 != NULL)
		printf("Element %d(should be 8) is inside the tree\n", target3->data);
	else
		printf("Element 8 is not inside the tree\n");

	printf("Iterative Delete:\nDeleting element 4...\n");
	root = iterative_delete(root, 4);
	assert(root != NULL);
	TNode* target4 = NULL;
	printf("Searching for 4...(should not be inside)\n");
	target4 = recursive_search(root, 4);
	if (target4 != NULL)
		printf("Element %d(should be 4) is inside the tree\n", target4->data);
	else
		printf("Element 4 is not inside the tree\n");

	printf("Inorder traversal after deletion:\n");
	inorder(root, TNodeArr, &index);
	print_tree(TNodeArr, index);
	index = 0;

	printf("Deleting non-existing elements\nDeleting element 16...\n");
	TNode* temp = iterative_delete(root, 16);
	assert(temp == root);
	printf("Element is not inside current tree\n");

	printf("Deleting duplicates:\n");
	root = recursive_delete(root, 10);
	printf("Searching for 10...(should be inside)\n");
	TNode* target5 = recursive_search(root, 10);
	if (target5 != NULL)
		printf("Element %d(should be 10) is inside the tree\n", target5->data);
	else
		printf("Element 10 is not inside the tree\n");
	printf("-------------------------\n");

	printf("All tests complete\n");
}