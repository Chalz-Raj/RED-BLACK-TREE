/***************************************************************************************************************************************************************
*Title		: This the header file for the Red Black Tree
****************************************************************************************************************************************************************/
#ifndef RBT_H
#define RBT_H
#define SUCCESS 0
#define FAILURE -1

#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>

typedef enum
{
	RED,
	BLACK
}color_t;


typedef int data_t;

typedef struct node
{
	struct node *left;
	data_t data;
	struct node *right;
	struct node *parent;
	color_t color;
}tree_t;

int insert(tree_t **root, data_t item);
void print_tree(tree_t *root);
void rotate_left(tree_t **root,tree_t *grandfather);
void rotate_right(tree_t **root,tree_t *parent);
void checking(tree_t **root,tree_t*new);
void find_minimum(tree_t **root, data_t *min);
void find_maximum(tree_t **root, data_t *max);
/* keep all the prototypes of the functions here */

#endif
