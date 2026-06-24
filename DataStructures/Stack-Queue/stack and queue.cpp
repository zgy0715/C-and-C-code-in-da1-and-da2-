#include<stdio.h>
#define max 100
typedef struct {
    char data[max];
    int top;
}stack;

typedef struct {
    char data[max];
    int head;
    int tail;
}queue;

void createstack(stack* s) {
    s->top = -1;
}
void createqueue(queue* q) {
    q->head = 0;
    q->tail = 0;
}
void push(stack* s, char c) {
    if (s->top < max - 1) {
        s->data[++s->top] = c;
    }
}
char pop(stack* s) {
    return s->data[s->top--];
}
void inqueue(queue* q, char c) {
    if (q->tail < max - 1) {
        q->data[q->tail++] = c;
    }
}
char outqueue(queue* q) {
    return q->data[q->head++];
}
int IS(char* str) {
    stack s;
    queue q;
    createstack(&s);
    createqueue(&q);
    int i = 0;
    while (str[i] != '\0') {
        push(&s, str[i]);
        inqueue(&q, str[i]);
        i++;
    }
    for (int j = 0; j < i; j++) {
        if (pop(&s) != outqueue(&q)) {
            return 0;
        }
    }
    return 1;
}

int main() {
    char str[max];
    scanf_s("%s", str, max);
    if (IS(str)) {
        printf("%s 是回文\n", str);
    }
    else {
        printf("%s 不是回文\n", str);
    }
    return 0;
}