#include <stdio.h>

int main() {
    int choice, catch;
    char err[10];
    printf("\n\n");
    printf("==================== Ung dung dat ve may bay =============\n");
    printf("Sign up or sign in to use application");
    printf("1. Sign up\n");
    printf("2. Sign in\n");
    printf("==========================================================\n");
    printf("=> Enter your choice: ");
    catch = scanf("%d",&choice);

    printf("\n\n");

    if (catch > 0) {
        printf("1");
    }
    else {
        printf("0");
    }
}