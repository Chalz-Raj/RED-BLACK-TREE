/*******************************************************************************************************************************************************************
*Title			: Find Minimum
*Description		: This function finds the minimum data from the given Red Black tree.
*Prototype		: int find_minimum(tree_t **root, data_t *min);
*Input Parameters	: root – Pointer to the root node of the Red Black tree.
			: min – Minimum data present in the tree is collected via this pointer.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "rbt.h"

void find_minimum(tree_t **root, data_t *min)
{
	/* Definition goes here */
	if(*root == NULL)
	{
		return;
	}
	tree_t *temp = *root;
	while(temp->left!= NULL)
	{
		temp = temp->left;
	}
	*min = temp->data;
}
