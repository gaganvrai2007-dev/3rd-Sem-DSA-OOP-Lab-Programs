#include <stdio.h>
#include <stdlib.h>
#define MAX 5

void display(int *arr,int *n){
    printf("ARRAY: ");
    for(int i=0;i<*n;i++){
        printf("%d ",*(arr+i));
    }
    printf("\n");
}

void insertatpos(int *arr,int pos,int *n,int val){
    for(int i=*n;i>=pos;i--){
        *(arr+i)=*(arr+i-1);
    }
    *(arr+pos-1)=val;
    (*n)++;
}

void deletebypos(int *arr,int *n,int pos){
    printf("Deleted element is %d\n",*(arr+pos-1));

    for(int i=pos-1;i<*n-1;i++){
        *(arr+i)=*(arr+i+1);
    }
    (*n)--;
}

void reverse(int *arr,int *n){
    for(int i=0;i<*n/2;i++){
        int temp=*(arr+i);
        *(arr+i)=*(arr+*n-i-1);
        *(arr+*n-i-1)=temp;
    }
}

void searchbypos(int *arr,int *n,int pos){
    if(pos<=0 || pos>*n){
        printf("Invalid position\n");
        return;
    }
    printf("Element is %d\n",*(arr+pos-1));
}

void insertbyorder(int *arr,int *n,int val){
    for(int i=0;i<*n;i++){
        for(int j=0;j<*n-1-i;j++){
            if(*(arr+j)>*(arr+j+1)){
                int temp=*(arr+j);
                *(arr+j)=*(arr+j+1);
                *(arr+j+1)=temp;
            }
        }
    }
    int pos=*n;
    for(int i=0;i<*n;i++){
        if(val<*(arr+i)){
            pos=i;
            break;
        }
    }
    for(int i=*n;i>pos;i--){
        *(arr+i)=*(arr+i-1);
    }
    *(arr+pos)=val;
    (*n)++;
}
void deletebykey(int *arr,int*n,int val){
    int pos =-1;
    for(int i=0;i<*n;i++){
        if(*(arr+i)==val){
            pos= i+1;
        }
    }
    if(pos ==-1){
        printf("key not found\n");
        return;
    }
    printf("Deleted element is %d\n",*(arr+pos-1));

    for(int i=pos-1;i<*n-1;i++){
        *(arr+i)=*(arr+i+1);
    }
    (*n)--;
}
int searchbykey(int*arr,int *n,int val){
    for(int i=0;i<*n;i++){
        if(*(arr+i)==val){
            return i;
        }
    }return -1;
}

int main(){
    int *arr,n,pos,val,ch;
    arr=(int*)malloc(MAX*sizeof(int));
    if(arr==NULL){
        printf("Memory Allocation failed!");
        return 0;
    }
    printf("Enter the value of n: ");
    scanf("%d",&n);
    if(n<0){
        printf("Invalid size");
        free(arr);
        return 0;
    }
    if(n>MAX){
        printf("Size is more so reallocating\n");
        int *temp=realloc(arr,n*sizeof(int));
        if(temp==NULL){
            printf("Reallocation failed!");
            free(arr);
            return 0;
        }
        arr=temp;
    }
    printf("Enter array elements: ");
    for(int i=0;i<n;i++){
        scanf("%d",arr+i);
    }
    printf("\n---MENU---\n");
    printf("1.Insert by pos\n");
    printf("2.Delete by pos\n");
    printf("3.Reverse the content\n");
    printf("4.Search by pos\n");
    printf("5.Insert by order\n");
    printf("6.Exit\n");
    do{
        printf("\nEnter your choice: ");
        scanf("%d",&ch);
        switch(ch){
            case 1:
                printf("\nInsert by position\n");
                if(n==MAX){
                    int *temp=realloc(arr,(n+1)*sizeof(int));
                    if(temp==NULL){
                        printf("Reallocation failed!");
                        break;
                    }
                    arr=temp;
                }
                printf("Enter pos: ");
                scanf("%d",&pos);
                if(pos<=0 || pos>n+1){
                    printf("Invalid position\n");
                    break;
                }
                printf("Enter val: ");
                scanf("%d",&val);
                insertatpos(arr,pos,&n,val);
                display(arr,&n);
                break;
            case 2:
                printf("\nDelete by position\n");
                printf("Enter pos: ");
                scanf("%d",&pos);
                if(pos<=0 || pos>n){
                    printf("Invalid position\n");
                    break;
                }
                deletebypos(arr,&n,pos);
                display(arr,&n);
                break;
            case 3:
                printf("\nReverse\n");
                reverse(arr,&n);
                display(arr,&n);
                break;
            case 4:
                printf("\nSearch by position\n");
                printf("Enter pos: ");
                scanf("%d",&pos);
                searchbypos(arr,&n,pos);
                break;
            case 5:
                printf("\nInsert by order\n");
                if(n==MAX){
                    int *temp=realloc(arr,(n+1)*sizeof(int));
                    if(temp==NULL){
                        printf("Reallocation failed!");
                        break;
                    }
                    arr=temp;
                }
                printf("Enter val: ");
                scanf("%d",&val);
                insertbyorder(arr,&n,val);
                display(arr,&n);
                break;
            case 6:
                printf("\nsearch by key\n");
                printf("Enter val: ");
                scanf("%d",&val);
                pos = searchbykey(arr,&n,val);
                if(pos ==-1){
                    printf("key not found");
                    break;
                }
                printf("key %d is found at%d pos",val,pos+1);
                break;
            case 7:
                printf("\nDelete by key\n");
                printf("Enter val: ");
                scanf("%d",&val);
                deletebykey(arr,&n,val);
                 if(pos ==-1){
                    printf("key not found");
                    break;
                }
                display(arr,&n);
                break;
            case 8:
                printf("Exiting...");
                break;
            default:
                printf("Invalid choice\n");
                break;
        }
    }while(ch!=8);
    free(arr);
    return 0;
}