#pragma once
#include "../main.h"
#include "user.h"
#include "stdbool.h"
#include "fiobj.h"
#include <stdio.h>

// اعلام حضور متغیرها برای سایر فایل‌ها
extern int count_of_user;
static int id_count= 0;

bool DB_Check_Username(const char *username);
bool DB_Check_Email(const char *email);

bool DB_User_Create(FIOBJ username, FIOBJ password, FIOBJ email, User *new_user);
void DB_User_ReadAll(int i, char user_json[], size_t max_len);
bool DB_User_ReadById(int id, User *user);
bool DB_User_Update(char* username, char* password, char* email);
bool DB_User_Delete(char username[]);
bool DB_User_Login(char username[], char password[]);