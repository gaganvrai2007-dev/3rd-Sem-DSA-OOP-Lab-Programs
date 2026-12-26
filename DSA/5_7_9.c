#include <stdio.h>
#include <stdlib.h>
struct node{
    int data;
    struct node*nlink,*plink;
};

struct list{
    int count;
    struct node*head;
};

void initialiselist(struct list *l){
    l->count =0;
    l->head = (struct node*)malloc(sizeof(struct node));
    if( l->head==NULL){
        printf("head allocation failed\n");
        return ;
    }
    l->head->nlink=NULL;
}

struct node * createnode(int val){
    struct node*new = (struct node*)malloc(sizeof(struct node));
    if(new==NULL){
        printf("Memory allocation failed\n");
        return 0;
    }
    new->data = val;
    new->nlink =NULL;
    new->plink =NULL;
    return new;
}

void display(struct list*l){
    struct node*current = l->head->nlink;
   for(int i =0;i<l->count;i++){
        printf("%d<->",current->data);
        current = current->nlink;
    }
    printf("back to first\n");
}

void deletebykey(struct list *l,int val){
    struct node*curent = l->head->nlink;
    int pos=-1;
    for(int i =1;i<=l->count;i++){
        if(curent->data ==val){
            pos = i;
        }
        curent = curent->nlink;
    }
    
    if(pos ==-1){
        printf("key not found Deletion np \n");
        return;
    }
    struct node *current = l->head->nlink;
    struct node *temp = NULL;
    if (pos<1 || pos>l->count){
        printf("Invalid Pos deletion np");
        return;
    }
    if(pos==1){
        l->head->nlink= current->nlink;
        free(current);
        l->count--;
        return;
    }
    if(pos == l->count){
        for(int i =1; i< l->count;i++){
        current= current->nlink;
        }
        current->nlink->plink= current->plink;
        current->plink->nlink= current->nlink;
        l->count--;
        free(current); 
        return;
        
    }
    for(int i =1; i< pos;i++){
        current= current->nlink;
    }
    current->plink->nlink= current->nlink;
    current->nlink->plink= current->plink;
    l->count--;
    printf("Deleted element : %d", current->data);
    printf("\n");
    free(current);    
    
    
}

int searchkey(struct list *l, int val){
    struct node*current = l->head->nlink;
    for(int i=1;i<=l->count;i++){
        if(current->data ==val){
            return i;
        }
        current = current->nlink;
    }
    return -1;
}

void deletebypos(struct list*l, int pos){
    struct node *current = l->head->nlink;
    struct node *temp = NULL;
    if (pos<1 || pos>l->count){
        printf("Invalid Pos deletion np");
        return;
    }
    if(pos==1){
        l->head->nlink= current->nlink;
        free(current);
        l->count--;
        return;
    }
    if(pos == l->count){
        for(int i =1; i< l->count;i++){
        current= current->nlink;
        }
        current->nlink->plink= current->plink;
        current->plink->nlink= current->nlink;
        free(current); 
        l->count--;
        return;
        
    }
    for(int i =1; i< pos;i++){
        current= current->nlink;
    }
    current->plink->nlink= current->nlink;
    current->nlink->plink= current->plink;
    l->count--;
    printf("Deleted element : %d", current->data);
    printf("\n");
    free(current);
  
}

void insertorder(struct list*l,int val){
    struct node *new = createnode(val);
    if(l->count == 0){
        l->head->nlink =new;
        new->nlink = new;
        new->plink = new;
        l->count++;
        return;
    }
    struct node *current = l->head->nlink;
    int i=0;
    while(i<l->count &&current->data <= val){
        current= current->nlink;
        i++;
    }
    new->nlink = current;
    new->plink=current->plink;
    current->plink->nlink =new;
    current->plink = new;

    if(i ==0){
        l->head->nlink = new;
    }
    l->count ++;
}

void insertfront(struct list*l, int val){
    struct node*current = createnode(val);
    current->nlink = l->head->nlink;
    l->head->nlink = current;
    l->count++;
}

void insertrear(struct list *l, int val){
    struct node*new = createnode(val);
    if(l->head->nlink==NULL){
        l->head->nlink= new;
        new->nlink=new;
        l->count++;
        return;
    }
    struct node*current = l->head->nlink;
    while(current->nlink != l->head->nlink){
        current = current->nlink;
    }
    current->nlink = new;
    new->nlink = l->head->nlink;
    l->count++;
}

void searchbypos(struct list *l,int pos){
    if (pos<1 || pos>l->count){
        printf("Invalid Pos  np\n");
        return;
    }
    struct node *current = l->head->nlink;
    for(int i =1;i<pos;i++){
        current = current->nlink;
    }
    printf("Key element at the gievn pos is %d\n",current->data);
}
/*
void insertpos(struct list *l, int pos,int val){
    if (pos<1|| pos>l->count+1){
        printf("Invalid Pos  np\n");
        return;
    }
    struct node*new = createnode(val);
    if(pos == 1){
        new->link=l->head;
        l->head= new;
        l->count++;
        return;
    }
    struct node *current = l->head;
      for(int i =1;i<pos-1;i++){
        current = current->link;
    }
    new->link = current->link;
    current->link = new;
    l->count++;
}
*/
void deleterear(struct list *l){
    struct node *temp = NULL,*current = l->head;
   for(int i=1;i<=l->count;i++){
        current = current->nlink;
    }
    current->nlink->plink= current->plink;
    current->plink->nlink= current->nlink;
    free(current); 
    l->count--;
    return;
}

void deletefront(struct list*l){
    struct node *current = l->head->nlink;
    current->nlink->plink= current->plink;
    current->plink->nlink= current->nlink;
    l->head->nlink = current->nlink ;
    printf("Deleted element : %d\n", current->data);
    free(current);
    l->count --;
}

int main(){
    struct list l;
    int ch,val,pos;
    initialiselist(&l);
    printf("\n1.inserby order2.delete by pos3.search by key 4.delete by key5.insert front 6. insert rear7.search by pos 8.insert at pos9. delete front 10 delete rear11.exit\n");
    do{
        printf("Enter your choice: ");
        scanf("%d",&ch);
        switch(ch){
             case 1: 
                    printf("Enter val: ");
                    scanf("%d",&val);
                    insertorder(&l,val);
                    display(&l);
                    break;
                   
            case 2:
                    printf("Enter pos: ");
                    scanf("%d",&pos);
                    deletebypos(&l, pos);
                    display(&l);
                    break;
                        
            case 3:
                    printf("Enter val: ");
                    scanf("%d",&val);
                    pos = searchkey(&l,val);
                    if(pos ==-1){
                        printf("key not found\n");
                        break;
                    }
                    printf("key found at %d position\n ",pos);
                    break;
                 
            case 4:
                    printf("Enter val: ");
                    scanf("%d",&val);
                    deletebykey(&l,val);
                    display(&l);
                    break;
            case 5:
                    printf("Enter val: ");
                    scanf("%d",&val);
                    insertfront(&l,val);
                    display(&l);
                    break;
            case 6:
                    printf("Enter val: ");
                    scanf("%d",&val);
                    insertrear(&l,val);
                    display(&l);
                    break;
             case 7:
                    printf("Enter pos: ");
                    scanf("%d",&pos);
                    searchbypos(&l,pos);
                    break;
                    /*
            case 8:
                    printf("Enter pos: ");
                    scanf("%d",&pos);
                    printf("Enter val: ");
                    scanf("%d",&val);
                    insertpos(&l, pos,val);
                    display(&l);
                    break;
                    */
            case 9:
                    deleterear(&l);
                    display(&l);
                    break;
            case 10:
                    deletefront(&l);
                    display(&l);
                    break;
            case 11:
                    printf("exiting the program\n");
                    break;
            default: printf("Invalid choice\n");
                    break;
        }
    }while(ch !=11);
    
    return 0;
}