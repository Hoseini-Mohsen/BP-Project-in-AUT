#pragma once
#define MAX_LEN 50

typedef struct{
    int id;
    char username[MAX_LEN];
    char password[MAX_LEN];
    char email[MAX_LEN];
} User;