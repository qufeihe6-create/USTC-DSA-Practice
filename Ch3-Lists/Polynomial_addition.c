#include<stdio.h>
#include<stdlib.h>

struct Node {
    int coefficient;
    int exponent;
    struct Node *next;
};
typedef struct Node* PtrToNode;
typedef PtrToNode Polynomial;
typedef PtrToNode Position;

Position AttachNode(int c,int e,Position Rear) {
    Position temp = (Position) malloc(sizeof(struct Node));
    if(temp==NULL) {printf("分配内存不成功！\n");exit(1);}
    temp -> coefficient=c;
    temp -> exponent=e;
    temp ->next = NULL;
    Rear ->next = temp;
    return temp;
}
Polynomial AddPolynomial(Polynomial Poly1 , Polynomial Poly2) {
    Polynomial PolySum = (PtrToNode)malloc(sizeof(struct Node));
    Position P1 = Poly1 -> next;
    Position P2 = Poly2 -> next;
    Position Rear = PolySum;
    while (P1 != NULL && P2 != NULL) {
        if (P1 -> exponent > P2 -> exponent) {
            Rear = AttachNode(P1 -> coefficient , P1 -> exponent , Rear);
            P1 = P1 -> next;
        }
        else if (P1 -> exponent < P2 -> exponent) {
            Rear = AttachNode(P2 -> coefficient , P2 -> exponent , Rear);
            P2 = P2 -> next;
        }
        else {
            int sum = P1 -> coefficient + P2 -> coefficient;
            if (sum !=0) {
                Rear = AttachNode(sum , P1->exponent , Rear);
                P1 = P1->next;
                P2 = P2->next;
            }
        }
    }
    while (P1 != NULL) {
        Rear = AttachNode(P1->coefficient , P1->exponent , Rear);
        P1 = P1 -> next;
    }
    while (P2 != NULL) {
        Rear = AttachNode(P2->coefficient , P2->exponent , Rear);
        P2 = P2 -> next;
    }
    return PolySum;
}
void PrintPolynomial(Polynomial Poly) {
    Position current = Poly -> next;
    if (current == NULL) {
        printf("0\n");
    }
    while (current != NULL) {
        printf("%dx^%d",current ->coefficient , current -> exponent);
        if (current -> next != NULL) {
            printf(" + ");
        }
        current = current -> next;
    }
    printf("\n");
}
int main(void){
    Polynomial P1 = (Polynomial) malloc(sizeof(struct Node));
    Polynomial P2 = (Polynomial) malloc(sizeof(struct Node));
    P1 -> next =NULL; P2 -> next = NULL;
    Position Rear1 = P1; Position Rear2 = P2;
    Rear1 = AttachNode(5, 3, Rear1); // 挂上 5x^3
    Rear1 = AttachNode(2, 2, Rear1); // 挂上 2x^2
    Rear1 = AttachNode(1, 0, Rear1); // 挂上 1x^0 (也就是常数 1)
    Rear2 = AttachNode(10, 4, Rear2); // 挂上 10x^4
    Rear2 = AttachNode(3, 2, Rear2);  // 挂上 3x^2
    Rear2 = AttachNode(2, 0, Rear2);  // 挂上 2x^0
    Polynomial PSum = AddPolynomial(P1 , P2);
    printf("Polynomial Addition \n");
    PrintPolynomial(PSum);
    return 0;
}
// Created by Felix on 2026/3/18.
//
