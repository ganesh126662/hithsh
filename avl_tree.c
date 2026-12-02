#include<stdio.h>
#include<stdlib.h>
struct Node {
  int key;
  struct Node*left;
  struct  Node*right;
  int height;
};
int getheight (struct Node*n){
    if (n==NULL){
     return 0;}
    return n->height;

}
int max(int a,int b)
{
   return (a>b)?a:b;
}
struct Node *createnode(int key)
{
    struct Node*node=(struct Node*)malloc(sizeof(struct Node));
     node->key=key;
     node->left=NULL;
      node->right=NULL;
      node->height=1;
      return node;  
}

int getbalancefactor(struct Node*n)
{
     if(n==NULL){
        return 0;
     }
     return getheight(n->left)-getheight(n->right);
}
struct Node * rightrotate(struct Node* y){

    struct Node* x=y->left;
    struct Node* t2=x->right;

    x->right=y;
    y->left=t2;

   y->height=1 + max(getheight(y->right),getheight(y->left));
   x->height=1 + max(getheight(x->right),getheight(x->left));
   return x;
}
struct Node * leftrotate(struct Node*x){

    struct Node*y=x->right;
    struct Node* t2=y->left;
    y->left=x;
    x->right= t2;
    
 x->height=1 + max(getheight(x->right),getheight(x->left));
   y->height=1 + max(getheight(y->right),getheight(y->left));
  
   return y;
}
struct Node* insert(struct Node*node,int key)
{
    if(node==NULL)
        return (createnode(key));
    
    if (key<node->key)
        node->left=insert(node->left,key);
    
    else if (key>node->key)
        node->right=insert(node->right,key);
    else
      return node;
    node->height=1 + max(getheight(node->right),getheight(node->left));
       
      int bf=getbalancefactor(node);

      //left left
      if(bf>1 && key < node->left->key)
        return rightrotate(node);
      //right right
      if(bf<-1 && key > node->right->key)
        return  leftrotate(node);
      //left right
      if(bf>1 && key > node->left->key){
          node->left=leftrotate(node->left);
           return  rightrotate(node);}
      //right left
      if(bf<-1 && key < node->right->key){
          node->right=rightrotate(node->right);
           return leftrotate(node);}
     return node;
}
void preorder(struct Node*root){
    if(root!=NULL)
    {
        printf("%d ",root->key);
        preorder(root->left);
        preorder(root->right);
        

    }
}
int main(){
    struct Node*root=NULL;
    root=insert(root,1);
    root=insert(root,2);
    root=insert(root,4);
    root=insert(root,5);
    root=insert(root,6);
    root=insert(root,3);
    printf("preorder");
     preorder(root);
     return 0;
}