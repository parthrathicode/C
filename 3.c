
#include <stdio.h>
#include <string.h>
#define SIZE 5
struct queue {
    int front, rear;
    char data[SIZE][20];
};
typedef struct queue QUEUE;

void send(QUEUE *q, char msg[]) {
    if ((q->rear + 1) % SIZE == q->front) {
        printf("Queue Full\n");
        return;
    }
    if (q->front == -1)
        q->front = 0;
    q->rear = (q->rear + 1) % SIZE;
    strcpy(q->data[q->rear], msg);
}

void receive(QUEUE *q) {
    if (q->front == -1) {
        printf("Queue Empty\n");
        return;
    }
    printf("Received: %s\n", q->data[q->front]);
    if (q->front == q->rear)
        q->front = q->rear = -1;
    else
        q->front = (q->front + 1) % SIZE;
}

void display(QUEUE q) {
    int i;
    if (q.front == -1) {
        printf("Queue Empty\n");
        return;
    }
    for (i = q.front; i != q.rear; i = (i + 1) % SIZE)
        printf("%s\n", q.data[i]);
    printf("%s\n", q.data[i]);
}

int main() {
    QUEUE q = {-1, -1};
    int ch;
    char msg[20];

    while (1) {
        printf("\n1.Send 2.Receive 3.Display 4.Exit\n");
        scanf("%d", &ch);
        getchar();

        switch (ch) {
        case 1:
            printf("Enter message: ");
            fgets(msg, 20, stdin);
            msg[strcspn(msg, "\n")] = '\0';
            send(&q, msg);
            break;
        case 2:
            receive(&q);
            break;
        case 3:
            display(q);
            break;
        case 4:
            return 0;
        } 
    } 
}
