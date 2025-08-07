/*******************************************************************************************************************************************************************
*Title			: Insertion
*Description		: This function performs inserting the new data into the given Red Black tree.
*Prototype		: int insert(tree_t **root, data_t item);
*Input Parameters	: root – Pointer to the root node of the Red Black tree.
			: item – New data to be inserted into the Red Black tree.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "rbt.h"

int insert(tree_t **root, data_t item)
{

	tree_t *new_node = malloc(sizeof(tree_t));
	if(new_node == NULL)
	{
		printf("New_Node memeoruy not allocated\n");
		return FAILURE;
	}

	new_node->data = item;
	new_node->color = RED;
	new_node->left = NULL;
	new_node->right = NULL;
	new_node->parent = NULL;

	if(*root == NULL)
	{
		new_node->color = BLACK;
		*root = new_node;
		return SUCCESS;
	}
	tree_t *temp = *root;
	tree_t *parent = NULL;

	while(temp!=NULL)
	{
		parent = temp;
		if(item < temp->data)
		{
			temp = temp->left;
		}
		else if(item > temp->data)
		{
			temp = temp->right;
		}
		else
		{
			free(new_node);
			return SUCCESS;
		}
	}
	new_node->parent = parent;
	if(item < parent->data)
	{
		parent->left = new_node;
	}
	else
	{
		parent->right = new_node;
	}
	checking(root,new_node);
	return SUCCESS;

}

void checking(tree_t **root,tree_t*new)
{

	while(new != *root && new->parent->color == RED) //CONDITION?
	{
		tree_t *parent = new->parent;
		tree_t *grandfather = parent->parent;
		if(parent == grandfather->right)
		{
			tree_t *aunty = grandfather->left;
			if(aunty != NULL && aunty->color == RED)
			{
				parent->color = BLACK;
				aunty->color = BLACK;
				grandfather->color = RED;
				new = grandfather;
			}
			else
			{
				if(new == parent->left)
				{
					rotate_right(root,parent); // here the child became parent and parent became child
					parent = parent->parent; // so update the pointers, parent is now child
					grandfather = parent->parent;// grandparent pointer is now child's parent

				}
				parent->color = BLACK;
				grandfather->color = RED;
				rotate_left(root,grandfather);

			}

		}
		else
		{
			tree_t *aunty = grandfather->right;
			if(aunty != NULL && aunty->color == RED)
			{
				parent->color = BLACK;
				aunty->color = BLACK;
				grandfather->color = RED;
				new = grandfather;
			}
			else
			{
				if(new == parent->right)
				{
					rotate_left(root,parent); // here the child became parent and parent became child
					parent = parent->parent; // so update the pointers, parent is now child
					grandfather = parent->parent;// grandparent pointer is now child's parent

				}
				parent->color = BLACK;
				grandfather->color = RED;
				rotate_right(root,grandfather);
			}
			
		}
	} 
	(*root)->color = BLACK;
}
void rotate_right(tree_t **root,tree_t *parent)
{
	// tree_t * grandfather = parent->parent;
	tree_t* child = parent->left;
	parent->left = child->right;
	if(child->right != NULL)
	{
		child->right->parent = parent;
	}
	child->parent = parent->parent;
	if(parent->parent == NULL)
	{
		*root = child;
	}
	else if(parent == parent->parent->right)
	{
		parent->parent->right = child;
	}
	else
	{
		parent->parent->left = child;
	}
	child->right = parent;
	parent->parent = child; 
}
void rotate_left(tree_t **root,tree_t *grandfather)
{
	tree_t *parent = grandfather->right;
	grandfather->right = parent->left;
	if(parent->left != NULL)
	{
		parent->left->parent = grandfather;
	}
	parent->parent = grandfather->parent;
	if(grandfather->parent == NULL)
	{
		*root = parent;
	}
	else if(grandfather == grandfather->parent->left)
	{
		grandfather->parent->left = parent;
	}
	else
	{
		grandfather->parent->right = parent;
	}
	parent->left = grandfather;
	grandfather->parent=parent;
}

void print_tree(tree_t *root)
{
	if(root == NULL)
	return;

	printf("[%d]->(%s)\n",root->data, root->color==BLACK?"BLACK":"RED");

	print_tree(root->left);
	print_tree(root->right);
}
