#include <stdio.h> 
#include <sys/socket.h> 
#include <arpa/inet.h> 
#include <unistd.h> 
#include <string.h>
#include <stdlib.h> 
#include <pthread.h>
#include "./communication_code.h"

#define BUFFER_SIZE 1024

void navigation(int sock);
int menu1();
void signUp(int sock);
int signIn(int sock);
void clearBuffer();
void sendWithCheck(int sock, char buff[BUFFER_SIZE], int length, int option);
ssize_t readWithCheck(int sock, char buff[BUFFER_SIZE], int length);




//=============== MAIN ==================
int main(int argc, char *argv[]) {
    pthread_t thread;//luong thuc thi

    if (argc != 3) {
        printf("Please input IP address and port number\n");
        return 0;
    }

    // IP_address of server
    // Port_number
    char *ip_address = argv[1];
    char *port_number = argv[2];
    int port = atoi(port_number);//chuyen chuoi sang so nguyen
    int sock = 0;
    struct sockaddr_in serv_addr; //luu thong tin dia chi server

    // Connecting
    // socket : ham tao socket; AF_INET : IPV4; SOCK_STREAM : TCP
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\n Socket creation error \n");
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);

    // Convert IPv4 and IPv6 address from text to binary form
    // luu sin_addr duoi dang nhi phan
    if (inet_pton(AF_INET, ip_address, &serv_addr.sin_addr) <= 0) {
        printf("\nInvalid address/ Address not supported \n");
        return -1;
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("\n Connection failed \n");
        return -1;
    }

    do {
        navigation(sock);
    } while(1);

    // Close
    close(sock);

    return 0;
}

void navigation(int sock) {
    int z2, z3;
    char buffer[100], code[10], username[50], password[50], pathtoDownLoad[100];
    char send[BUFFER_SIZE];
    char* response_code;
	char* data;
    int RESPONSE;

    int z1 = menu1();//z1:lua chon sign in hay sign up
    switch(z1) {
        case 1:
            signUp(sock);
            break;
        case 2:
            if (signIn(sock) == 1) {

            }
            break;
        default:
            break;
    }
}

int menu1() {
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
        return choice;
    }
    fgets(err, 10, stdin);
    err[strlen(err)-1] = '\0';
    printf("\"%s\" is not allowed!\n",err);
    return -1;
}


// SIGN UP CLIENT
void signUp(int sock) {
    char username[50], password[50], buff[BUFFER_SIZE], email[50], phone[50];
    printf("========================= SIGNUP ========================\n");
    //xoa phan nhap thua trong buffer
    clearBuffer();

    // Nhập username
    while (1) {
        printf("Enter username: ");
        fgets(username, 50, stdin);
        //ham strcspn tim vi tri dau tien cua 1 trong nhung ky tu o charset(tham so thu 2)
        username[strcspn(username, "\n")] = '\0'; // Loại bỏ ký tự '\n'
        if (strlen(username) == 0) {
            printf("Username is empty! Try again.\n");
        } else {
            break;
        }
    }
    //xoa phan nhap thua trong buffer
    clearBuffer();

    // Nhập password
    while (1) {
        printf("Enter password: ");
        fgets(password, 50, stdin);
        password[strcspn(password, "\n")] = '\0'; // Loại bỏ ký tự '\n'
        if (strlen(password) == 0) {
            printf("Password is empty! Try again.\n");
        } else {
            break;
        }
    }
    //xoa phan nhap thua trong buffer
    clearBuffer();

    // Nhập email
    while (1) {
        printf("Enter email: ");
        fgets(email, 50, stdin);
        email[strcspn(email, "\n")] = '\0';
        if (strlen(email) == 0) {
            printf("Email is empty! Try again.\n");
        } else {
            break;
        }
    }
    clearBuffer();

    // Nhập phone
    while (1) {
        printf("Enter phone: ");
        fgets(phone, 50, stdin);
        phone[strcspn(phone, "\n")] = '\0';
        if (strlen(phone) == 0) {
            printf("Phone is empty! Try again.\n");
        } else {
            break;
        }
    }
    clearBuffer();

    // Gửi mã yêu cầu RESISTER_REQUEST <space> <username>|<password>|<email>|<phone>
    snprintf(buff, BUFFER_SIZE, "%d %s|%s|%s|%s", REGISTER_REQUEST, username, password, email, phone);
    printf("Sending message: %s\n", buff);
    sendWithCheck(sock, buff, strlen(buff), 0);

    // Nhận phản hồi từ server
    readWithCheck(sock, buff, BUFFER_SIZE);
    if (atoi(buff) == EXISTENCE_USERNAME) {
        printf("Username already exists! Try another one.\n");
    }
    else if (atoi(buff) == EXISTENCE_EMAIL) {
        printf("Email already exists! Try another one.\n");
    }
    else if (atoi(buff) == REGISTER_SUCCESS) {
        printf("Register account successfully!\n");
    } else {
        printf("System is under maintenance!\n");
    }
}

// SIGN IN CLIENT
int signIn(int sock) {
    char username[50], password[50], buff[BUFFER_SIZE];
    printf("========================= SIGNIN ========================\n");

    clearBuffer();

    // Nhập username
    while (1) {
        printf("Enter username: ");
        fgets(username, 50, stdin);
        username[strcspn(username, "\n")] = '\0'; // Loại bỏ ký tự '\n'
        if (strlen(username) == 0) {
            printf("Username is empty! Try again.\n");
        } else {
            break;
        }
    }
    clearBuffer();

    // Nhập password
    while (1) {
        printf("Enter password: ");
        fgets(password, 50, stdin);
        password[strcspn(password, "\n")] = '\0';
        if (strlen(password) == 0) {
            printf("Password is empty! Try again.\n");
        } else {
            break;
        }
    }

    snprintf(buff, BUFFER_SIZE, "%d %s|%s", LOGIN_REQUEST, username, password);
    sendWithCheck(sock, buff, strlen(buff), 0);

    readWithCheck(sock, buff, BUFFER_SIZE);
    int responseCode = atoi(buff);
    if (responseCode == LOGIN_SUCCESS) {
        printf("Login successful!\n");
        return 1;
    }
    if (responseCode == NON_EXISTENCE_USERNAME) {
        printf("Username does not exist!\n");
    } else if (responseCode == INCORRECT_PASSWORD) {
        printf("Incorrect password!\n");
    } else {
        printf("Login failed! Unknown error.\n");
    }
    return 0;
}

void clearBuffer() {
    char c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

// Function check send and receive data
void sendWithCheck(int sock, char buff[BUFFER_SIZE], int length, int option) {
    printf("send");
    ssize_t sendByte = 0;
    sendByte = send(sock, buff, length, option);
    if (sendByte > 0) {

    }
    else {
        close(sock);
        printf("Connection is interrupted.\n");
        exit(0);
    }
}

ssize_t readWithCheck(int sock, char buff[BUFFER_SIZE], int length) {
    ssize_t recvByte = 0;
    recvByte = recv(sock, buff, length, 0);
    if (recvByte > 0) {
        return recvByte;
    }
    printf("Client recv error\n");
    close(sock);
    exit(0);
}

