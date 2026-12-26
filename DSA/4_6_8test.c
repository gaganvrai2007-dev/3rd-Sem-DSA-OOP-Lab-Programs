#include <stdio.h>
#include <stdlib.h>
struct node{
    int data;
    struct node*link;
};

struct list{
    int count;
    struct node*head;
};

void initialiselist(struct list *l){
    l->count =0;
    l->head = NULL;
}

struct node * createnode(int val){
    struct node*new = (struct node*)malloc(sizeof(struct node));
    new->data = val;
    new->link =NULL;
    return new;
}

void display(struct list*l){
    struct node*current = l->head;
    while(current!=NULL){
        printf("%d->",current->data);
        current = current->link;
    }
    printf("NULL\n");
}

void deletebykey(struct list *l,int val){
    struct node*curent = l->head;
    int pos=-1,i =0;
    while(curent!=NULL){
        if(curent->data ==val){
            pos = i;
        }
        curent = curent->link;
        i++;
    }
    if(pos ==-1){
        printf("key not found Deletion np \n");
        return;
    }
    struct node *current = l->head;
    struct node *temp = NULL;
    if (pos<0 || pos>=l->count){
        printf("Invalid Pos deletion np");
        return;
    }
    if(pos==0){
        struct node*m= l->head;
        l->head=m->link;
        free(m);
        l->count--;
        return;
    }
    for(int i =0; i< pos;i++){
        temp = current;
        current= current->link;
    }
    printf("Deleted element : %d", current->data);
    printf("\n");
    temp->link =current->link;
    free(current);
    l->count--;    
    
    
}

int searchkey(struct list *l, int val){
    struct node*current = l->head;
    int i =0;
    while(current!=NULL){
        if(current->data ==val){
            return i;
        }
        current = current->link;
        i++;
    }
    return -1;
}

void deletebypos(struct list*l, int pos){
    struct node *current = l->head;
    struct node *temp = NULL;
    if (pos<0 || pos>=l->count){
        printf("Invalid Pos deletion np");
        return;
    }
    if(pos==0){
        struct node*m= l->head;
        l->head=m->link;
        free(m);
        l->count--;
        return;
    }
    for(int i =0; i< pos;i++){
        temp = current;
        current= current->link;
    }
    printf("Deleted element : %d", current->data);
    printf("\n");
    temp->link =current->link;
    free(current);
    l->count--;
}

void insertorder(struct list*l,int val){
    struct node *new = createnode(val);
    if(l->head==NULL || l->head->data>=val){
        new->link=l->head;
        l->head= new;
        l->count++;
        return;
    }
    struct node *current = l->head;
    while(current->link !=NULL&&current->link->data < val){
        current= current->link;
    }
    new->link=current->link;
    current->link =new;
    l->count ++;
}

void insertfront(struct list*l, int val){
    struct node*current = createnode(val);
    current->link = l->head;
    l->head = current;
    l->count++;
}

void insertrear(struct list *l, int val){
    struct node*new = createnode(val);
    if(l->head==NULL){
        new->link=l->head;
        l->head= new;
        l->count++;
        return;
    }
    struct node*current = l->head;
    while(current->link != NULL){
        current = current->link;
    }
    current->link = new;
    new->link = NULL;
    l->count++;
}

void searchbypos(struct list *l,int pos){
    if (pos<0 || pos>=l->count){
        printf("Invalid Pos  np\n");
        return;
    }
    struct node *current = l->head;
    for(int i =0;i<pos-1;i++){
        current = current->link;
    }
    printf("Key element at the gievn pos is %d\n",current->data);
}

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
void deleterear(struct list *l){
    struct node *temp = NULL,*current = l->head;
    while(current ->link !=NULL){
        temp = current;
        current = current->link;
    }
    temp->link = NULL;
    printf("Deleted element : %d\n", current->data);
    free(current);
    l->count--;
}

void deletefront(struct list*l){
    struct node *current = l->head;
    l->head = current->link;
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
                    printf("key found at %d position\n ",pos+1);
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
            case 8:
                    printf("Enter pos: ");
                    scanf("%d",&pos);
                    printf("Enter val: ");
                    scanf("%d",&val);
                    insertpos(&l, pos,val);
                    display(&l);
                    break;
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