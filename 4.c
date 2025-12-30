#include <stdio.h>
#include <stdlib.h>

struct node {
    int co, po;
    struct node *next;
};
typedef struct node *NODE;

NODE insertend(NODE start, int co, int po)
{
    NODE temp = (NODE)malloc(sizeof(struct node));
    NODE cur;

    temp->co = co;
    temp->po = po;
    temp->next = NULL;

    if (start == NULL)
        return temp;

    cur = start;
    while (cur->next != NULL)
        cur = cur->next;

    cur->next = temp;
    return start;
}

NODE addterm(NODE res, int co, int po)
{
    NODE cur = res;

    while (cur != NULL) {
        if (cur->po == po) {
            cur->co += co;
            return res;
        }
        cur = cur->next;
    }
    return insertend(res, co, po);
}

NODE multiply(NODE p1, NODE p2)
{
    NODE r = NULL;
    NODE c1, c2;

    for (c1 = p1; c1 != NULL; c1 = c1->next)
        for (c2 = p2; c2 != NULL; c2 = c2->next)
            r = addterm(r, c1->co * c2->co, c1->po + c2->po);

    return r;
}

void display(NODE start)
{
    NODE cur = start;
    if (cur == NULL) {
        printf("Polynomial Empty\n");
        return;
    }

    while (cur->next != NULL) {
        printf("%dx^%d + ", cur->co, cur->po);
        cur = cur->next;
    }
    printf("%dx^%d\n", cur->co, cur->po);
}

int main()
{
    NODE p1 = NULL, p2 = NULL, p3;
    int n, m, i, co, po;

    printf("Enter no of terms of first polynomial: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("Enter co and po: ");
        scanf("%d%d", &co, &po);
        p1 = insertend(p1, co, po);
    }
    printf("First polynomial:\n");
    display(p1);

    printf("Enter no of terms of second polynomial: ");
    scanf("%d", &m);
    for (i = 0; i < m; i++) {
        printf("Enter co and po: ");
        scanf("%d%d", &co, &po);
        p2 = insertend(p2, co, po);
    }
    printf("Second polynomial:\n");
    display(p2);

    p3 = multiply(p1, p2);
    printf("Resultant polynomial:\n");
    display(p3);

    return 0;
}
