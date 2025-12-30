#include <stdio.h>
#include <stdlib.h>

#define SIZE 5
int count = 0;

struct node {
    int data;
    struct node *next;
};
typedef struct node* NODE;

NODE insertEnd(NODE last, int item) {
    NODE temp;
    if (count >= SIZE) {
        printf("Queue Full\n");
        return last;
    }

    temp = (NODE)malloc(sizeof(struct node));
    temp->data = item;

    if (last == NULL) {
        temp->next = temp;
        last = temp;
    } else {
        temp->next = last->next;
        last->next = temp;
        last = temp;
    }
    count++;
    return last;
}

NODE deleteBegin(NODE last) {
    NODE temp;
    if (last == NULL) {
        printf("Queue Empty\n");
        return NULL;
    }

    temp = last->next;
    printf("Deleted element: %d\n", temp->data);

    if (temp == last) {
        free(last);
        last = NULL;
    } else {
        last->next = temp->next;
        free(temp);
    }
    count--;
    return last;
}

void display(NODE last) {
    NODE temp;
    if (last == NULL) {
        printf("Queue Empty\n");
        return;
    }

    temp = last->next;
    do {
        printf("%d ", temp->data);
        temp = temp->next;
    } while (temp != last->next);
    printf("\n");
}

int main() {
    NODE last = NULL;
    int ch, item;

    while (1) {
        printf("\n1.Insert 2.Delete 3.Display 4.Exit\n");
        scanf("%d", &ch);

        switch (ch) {
        case 1:
            printf("Enter element: ");
            scanf("%d", &item);
            last = insertEnd(last, item);
            break;
        case 2:
            last = deleteBegin(last);
            break;
        case 3:
            display(last);
            break;
        case 4:
            exit(0);
        }
    }
}


