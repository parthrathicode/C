#include <stdio.h>
#include <stdlib.h>

struct node{
int data;
struct node* left;
struct node* right;
};
typedef struct node *node;

node createNode(int item){
node temp=(node)malloc(sizeof(struct node));
temp->data=item;
temp->left=NULL;
temp->right=NULL;
return temp;
}

node insertNode(){
    int item;
    char choice;

    printf("Enter the value of the node (or -1 for NULL): ");
    scanf("%d", &item);

    if(item == -1)
        return NULL;

    node newNode = createNode(item);

    printf("Do you want to add a left child to %d (y/n): ", item);
    scanf(" %c", &choice);
    if(choice == 'y' || choice == 'Y'){
        newNode->left = insertNode();
    }

    printf("Do you want to add a right child to %d (y/n): ", item);
    scanf(" %c", &choice);
    if(choice == 'y' || choice == 'Y'){
        newNode->right = insertNode();
    }

    return newNode;
}

void display_inorder(node root){
if(root!=NULL){
display_inorder(root->left);
printf("%d\t",root->data);
display_inorder(root->right);
}
}

int count_node(node root){
if(root==NULL){
return 0;
}
return count_node(root->left) + count_node(root->right)+1;
}
 
int height(node root){
int leftht,rightht;
if(root==NULL){
return -1;
}
else{
leftht=height(root->left);
rightht=height(root->right);
}
if(leftht>rightht){
return leftht+1;
}
else{
return rightht+1;
}
}

int leaf_node(node root){
if(root==NULL){
return 0;
}
if(root->left==NULL && root->right==NULL){
return 1;
}
return leaf_node(root->left)+leaf_node(root->right);
}

int non_leaf(node root){
if(root==NULL || (root->left==NULL && root->right==NULL))
return 0;
return non_leaf(root->left)+non_leaf(root->right)+1;
}

int main(){
node root=NULL;
printf("Build your binary tree dynamically: \n");
root=insertNode();
printf("\nInorder traversal of the tree:\n");
display_inorder(root);

printf("\n\nTotal number of nodes: %d", count_node(root));
printf("\nHeight of the tree: %d", height(root));
printf("\nTotal number of leaf nodes: %d", leaf_node(root));
printf("\nTotal number of non-leaf nodes: %d\n",
non_leaf(root));
return 0;
}



