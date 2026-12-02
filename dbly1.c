#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int data;
    struct node *prev;
    struct node *next;
} node;

node *newNode(int value){
    node *n = (node*)malloc(sizeof(node));
    n->data = value;
    n->prev = NULL;
    n->next = NULL;
    return n;
}

node *insertHead(node *head, int value){
    node *n = newNode(value);
    n->next = head;
    if(head != NULL){
        head->prev = n;
    }
    return n;
}

void insertAfter(node *head, int key, int newvalue){
    node *temp = head;
    while(temp != NULL && temp->data != key){
        temp = temp->next;
    }
    if(temp == NULL){
        printf("%d bulunamadi\n", key);
        return;
    }
    node *n = newNode(newvalue);
    n->next = temp->next;
    n->prev = temp;
    if(temp->next != NULL){
        temp->next->prev = n;
    }
    temp->next = n;
}

node *deleven(node *head){
    node *temp = head;
    while(temp != NULL){
        node *next = temp->next;
        if(temp->data % 2 == 0){
            if(temp->prev != NULL)
                temp->prev->next = temp->next;
            else{
                head = temp->next;
            }
            if(temp->next != NULL)
                temp->next->prev = temp->prev;

            free(temp);
        }
        temp = next;
    }
    return head;
}

int main() {

    node *head = newNode(12);
    node *n2 = newNode(25);
    node *n3 = newNode(18);
    node *n4 = newNode(40);

    head->next = n2;  n2->prev = head;
    n2->next = n3;    n3->prev = n2;
    n3->next = n4;    n4->prev = n3;
    int choice;
    printf("bir islem seciniz:\n1. insertHead\n2. insertAfter\n3. deleven\n");
    scanf("%d", &choice);
    switch(choice){
        case 1:
            head = insertHead(head, 7);
            break;
        case 2:
            insertAfter(head, 25, 32);
            break;
        case 3:
            head = deleven(head);
            break;
        default:
            printf("gecersiz secim\n");
    }
    printf("Liste: NULL <-> ");
    for (node *c = head; c != NULL; c = c->next)
        printf("%d <-> ", c->data);
    printf("NULL\n");

    return 0;
}