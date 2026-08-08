#include "db.h"
#include "main.h"
#include <stdbool.h>
#include <string.h>
#include <user.h>

#define MAX_USER 50

static User users[MAX_USER];

//تابع برای بررسی تکراری نبودن نام کاربری
bool DB_Check_Username(const char *username){
  for (int i = 0; i < count_of_user; i++) {
    if (strcmp(users[i].username, username) == 0) {
      return true; // نام  کاربری از قبل وجود دارد
    }
  }

  return false; // نام کاربری وجود ندارد
}
// تابع برای بررسی تکراری نبودن ایمیل
bool DB_Check_Email(const char *email){
  for (int i = 0; i < count_of_user; i++) {
    if (strcmp(users[i].email, email) == 0) {
      return true; // ایمیل از قبل وجود دارد
    }
  }

  return false; // ایمیل از قبل وحود ندارد
}

// یک متغیر برای شمارش تعداد کاربران و تولید ID یکتا
int count_of_user = 0;
bool DB_User_Create(FIOBJ username, FIOBJ password, FIOBJ email, User *new_user) {
  // خروج در صورت پر شدن ظرفیت آرایه
  if (count_of_user >= MAX_USER)
    return false;

  // کپی کردن مقادیر در استراکت کاربران
  strncpy(new_user -> username, fiobj_obj2cstr(username).data, MAX_LEN - 1);
  new_user -> username[MAX_LEN - 1] = '\0';
  strncpy(new_user -> password, fiobj_obj2cstr(password).data, MAX_LEN - 1);
  new_user -> password[MAX_LEN - 1] = '\0';
  strncpy(new_user -> email, fiobj_obj2cstr(email).data, MAX_LEN - 1);
  new_user -> email[MAX_LEN - 1] = '\0';
  
  // خروج در صورت تکراری بودن نام کاربری یا ایمیل
  if(DB_Check_Username(new_user->username) ||
    DB_Check_Email(new_user->email))
      return false;
  
  // تعیین یک id متمایز برای کاربر
  new_user -> id = ++id_count;

  count_of_user++;
  // ذخیره کاربر جدید در آرایه کاربران
  users[count_of_user - 1] = *new_user;
  return true;
}

void DB_User_ReadAll(int i, char user_json[], size_t max_len){
  snprintf(user_json, max_len,
  "{\"id\": %d, \"username\": \"%s\", \"email\": \"%s\"}",
  users[i].id, users[i].username, users[i].email);
}

bool DB_User_ReadById(int id, User *user) {
  for (int i = 0; i < count_of_user; i++) {
    if (users[i].id == id) {
      memcpy(user, users + i, sizeof(User));
      return true;
    }
  }

  return false;
}

bool DB_User_Update(char* username, char* password, char* email){
  for(int i = 0; i < count_of_user; i++){
    if(strcmp(users[i].username, username) == 0){ // پیدا شدن نام کاربری
      if(strcmp(users[i].password, password) == 0){ // بررسی صحیح وارد شدن رمز عبور
        if(strcmp(users[i].email, email) != 0){ // بررسی متفاوت بودن ایمیل وارد شده
          strncpy(users[i].email, email, MAX_LEN - 1);
          users[i].email[MAX_LEN - 1] = '\0';

          return true;
        }
        return false;;
      }
      return false;
    }
  }
  return false;
}

bool DB_User_Delete(char username[]){
  for(int index = 0; index < count_of_user; index++){
    if(strcmp(users[index].username, username) == 0){
      // کاربران بعد از کاربر حذف شده یک خانه به عقب می آیند
      for(;index < count_of_user - 1; index++){
        users[index] = users[index + 1];
      }

      count_of_user--;
      return true;
    }
  }

  return false;
}

bool DB_User_Login(char username[], char password[]){
  // بررسی صحت اطلاعات وارد شده
  for(int i = 0; i < count_of_user; i++){
    if((strcmp(users[i].username, username) == 0) &&
      (strcmp(users[i].password, password) == 0)){
        return true;
      }
  }

  return false;
}