#include "stdbool.h"
#include "../Struct/user.h"
#include <stdio.h>
#include <string.h>
#include "user_controller.h"
#include "db.h"


static FIOBJ get_param_str(http_s *h, const char *key) {
  if (!h->params || !FIOBJ_TYPE_IS(h->params, FIOBJ_T_HASH))
    return FIOBJ_INVALID;
  FIOBJ k = fiobj_str_new(key, strlen(key));
  FIOBJ v = fiobj_hash_get(h->params, k);
  fiobj_free(k);
  return v;
}

// founction for convert string to integer
static bool str_to_int(const char *s, int *out) {
  if (!s || !*s || !out)
    return false;

  char *end;
  errno = 0;

  long val = strtol(s, &end, 10);

  // No digits found
  if (end == s)
    return false;

  // Extra junk after number
  if (*end != '\0')
    return false;

  // Overflow / underflow
  if ((errno == ERANGE) || val < INT_MIN || val > INT_MAX)
    return false;

  *out = (int)val;
  return true;
}

// تابع بررسی اندازه پارامتر وارد شده از طریق بدنه
bool Check_Len(FIOBJ param){

  if(fiobj_obj2cstr(param).len < 50)
    return true;
  else
    return false;
}

// function for Create users
void User_Create(http_s *h){
  // استخراج فیلد ها از body
  FIOBJ u_obj = get_param_str(h, "username");
  FIOBJ p_obj = get_param_str(h, "password");
  FIOBJ e_obj = get_param_str(h, "email");
  
  // بررسی اینکه هر سه فیلد وجود داشته باشند
  if(!u_obj || !p_obj || !e_obj){
    char msg[] = "{\"status\": false, \"msg\": \"User Create Failed\"}";
    http_send_body(h, msg, strlen(msg));

    // خالی کردن حافظه برای جلوگیری از سر ریز شدن
    fiobj_free(u_obj);
    fiobj_free(p_obj);
    fiobj_free(e_obj);
    return;
  }

  if(!Check_Len(u_obj) ||
        !Check_Len(p_obj) ||
          !Check_Len(e_obj)){
            char msg[] = "{\"status\": false, \"msg\": \"Invalid lenth of inputs\"}";
            http_send_body(h, msg, strlen(msg));

            // خالی کردن حافظه برای جلوگیری از سر ریز شدن
            fiobj_free(u_obj);
            fiobj_free(p_obj);
            fiobj_free(e_obj);
            return;
          }
    
  User new_user;
  // اختصاص دادن یک id متمایز به کاربر
  if(DB_User_Create(u_obj, p_obj, e_obj, &new_user)){
    char msg[] = "{\"status\": true, \"body\": {\"msg\": \"OK\"}}";
    http_send_body(h, msg, strlen(msg));
  }
  else{
    char msg[] = "{\"status\": false, \"msg\": \"User Create Failed\"}";
    http_send_body(h, msg, strlen(msg));
  }

  // خالی کردن حافظه برای جلوگیری از سر ریز شدن
  fiobj_free(u_obj);
  fiobj_free(p_obj);
  fiobj_free(e_obj);

  return;
}

// function for Read All users
void User_ReadAll(http_s *h){
  char buffer[8192] = "{\"status\": true, \"body\": [";
  int flag = 1;
  
  for(int i = 0; i < count_of_user; i++){
    if (flag == 0)
      strcat(buffer, ",");

    char user_json[256];
    DB_User_ReadAll(i, user_json, sizeof(user_json));
    // چسباند متن هر کاربر به انتهای بافر
    strcat(buffer, user_json);

    flag = 0;
  }
  
  // بستن JSON و ارسال
  strcat(buffer, "]}");
  http_send_body(h, buffer, strlen(buffer));
}

// founction for Read By Id
void User_ReadById(http_s *h){
  // استخراج آیدی از بدنه درخواست
  FIOBJ i_obj = get_param_str(h, "id");
  fio_str_info_s id = fiobj_obj2cstr(i_obj);

  int user_id;
  // اعتبار سنجی ورود آیدی
  if(!i_obj || !str_to_int(id.data, &user_id)){
    char msg[] = "{\"status\": false, \"msg\": \"Incorrect body\"}";
    http_send_body(h, msg, strlen(msg));

    // خالی کردن حافظه برای جلوگیری از سر ریز شدن
    fiobj_free(i_obj);
    return;
  }

  User user;
  // وجود کاربر و خروجی موفقیت آمیز
  if(DB_User_ReadById(user_id, &user)){
    char msg[250];
    snprintf(msg, 250,
             "{\"status\" : true, \"body\" : {\"username\" : \"%s\", \"email\" : \"%s\"} }",
             user.username, user.email);
    http_send_body(h, msg, strlen(msg));
  }
  // عدم وجود کاربر و خروجی ناموفق
  else{
    char msg[] = "{\"status\" : false, \"msg\" : \"user not found\"}";
    http_send_body(h, msg, strlen(msg));
  }

  // خالی کردن حافظه برای جلوگیری از سر ریز شدن
  fiobj_free(i_obj);
  return;
}

// founction for Update
void User_Update(http_s *h) {
  // استخراج اطلاعات کاربر
  FIOBJ u_obj = get_param_str(h, "username");
  FIOBJ p_obj = get_param_str(h, "password");
  FIOBJ e_obj = get_param_str(h, "email");

  // اعتبار سنجی وجود پارامترها
  if(!u_obj || !p_obj || !e_obj){
    char msg[] = "{\"status\": false, \"msg\": \"Update Failed: Incorrect body\"}";
    http_send_body(h, msg, strlen(msg));

    // خالی کردن حافظه برای جلوگیری از سر ریز شدن
    fiobj_free(u_obj);
    fiobj_free(p_obj);
    fiobj_free(e_obj);
    return;
  }

  if(!Check_Len(u_obj) ||
        !Check_Len(p_obj) ||
          !Check_Len(e_obj)){
            char msg[] = "{\"status\": false, \"msg\": \"Invalid lenth of inputs\"}";
            http_send_body(h, msg, strlen(msg));

            // خالی کردن حافظه برای جلوگیری از سر ریز شدن
            fiobj_free(u_obj);
            fiobj_free(p_obj);
            fiobj_free(e_obj);

            return;
          }

  fio_str_info_s username = fiobj_obj2cstr(u_obj);
  fio_str_info_s password = fiobj_obj2cstr(p_obj);
  fio_str_info_s email = fiobj_obj2cstr(e_obj);

  // بررسی آپدیت
  if (DB_User_Update(username.data, password.data, email.data)) {
    // اتمام موفقیت آمیز عملیات و خروج
    char msg[] = "{\"status\": true, \"body\": {\"msg\": \"User Updated\"}}";
    http_send_body(h, msg, strlen(msg));
  }
  else{
    // اتمام ناموفق عملیات
    char msg[] = "{\"status\": false, \"msg\": \"User didn't updated\"}";
    http_send_body(h, msg, strlen(msg));
  }

  // خالی کردن حافظه برای جلوگیری از سر ریز شدن
  fiobj_free(u_obj);
  fiobj_free(p_obj);
  fiobj_free(e_obj);

  return;
}

// founction for Delete
void User_Delete(http_s *h){
  // استخراج نام کاربری کاربر
  FIOBJ u_obj = get_param_str(h, "username");
  // اعتبار سنجی نام کاربری وارد شده
  if(!u_obj || !fiobj_obj2cstr(u_obj).data){
    char msg[] = "{\"status\": false, \"msg\": \"Incorrect body\"}";
    http_send_body(h, msg, strlen(msg));

    // خالی کردن حافظه برای جلوگیری از سر ریز شدن
    fiobj_free(u_obj);
    return;
  }

  if(!Check_Len(u_obj)){
    char msg[] = "{\"status\": false, \"msg\": \"Invalid lenth of inputs\"}";
    http_send_body(h, msg, strlen(msg));

    // خالی کردن حافظه برای جلوگیری از سر ریز شدن
    fiobj_free(u_obj);

    return;
  }

  fio_str_info_s username = fiobj_obj2cstr(u_obj);

  // اعلام عدم موفقیت در صورت وجود نداشتن آیدی
  if(!DB_User_Delete(username.data)){
    char msg[] = "{\"status\": false, \"msg\": \"User Not Found\"}";
    http_send_body(h, msg, strlen(msg));
  }
  else{
    // خروجی موفقیت آمیز
    char msg[] = "{\"status\": true, \"body\": {\"msg\": \"User Deleted\"}}";
        http_send_body(h, msg, strlen(msg));
  }

  // خالی کردن حافظه برای جلوگیری از سر ریز شدن
  fiobj_free(u_obj);

  return;
}

// founction for Login
void User_Login(http_s *h){
  // استخراج نام کاربری و رمز عبور کاربر
  FIOBJ u_obj = get_param_str(h, "username");
  FIOBJ p_obj = get_param_str(h, "password");
  // اعتبار سنجی نام کاربری و رمز وارد شده
  if(!u_obj || !p_obj){
    char msg[] = "{\"status\": false, \"msg\": \"Incorrect body\"}";
    http_send_body(h, msg, strlen(msg));

    // خالی کردن حافظه برای جلوگیری از سر ریز شدن
    fiobj_free(u_obj);
    fiobj_free(p_obj);
    return;
  }

  if(!Check_Len(u_obj) ||
      !Check_Len(p_obj)){
        char msg[] = "{\"status\": false, \"msg\": \"Invalid lenth of inputs\"}";
        http_send_body(h, msg, strlen(msg));

        // خالی کردن حافظه برای جلوگیری از سر ریز شدن
        fiobj_free(u_obj);
        fiobj_free(p_obj);

        return;
      }

  // ذخیره در متغیر های جدید
  char password[MAX_LEN] = {0}, username[MAX_LEN] = {0};
  strncpy(username, fiobj_obj2cstr(u_obj).data, MAX_LEN - 1);
  username[MAX_LEN - 1] = '\0';
  strncpy(password, fiobj_obj2cstr(p_obj).data, MAX_LEN - 1);
  password[MAX_LEN - 1] = '\0';

  if(DB_User_Login(username, password)){ // وجود داشتن کاربر با مشخصات صحیح در بین کاربران
    char msg[] = "{\"status\": true, \"msg\": \"User Logged in\"}";
    http_send_body(h, msg, strlen(msg));
  }
  else{ // عدم وجود کاربر با مشخصات صحیح در بین کاربران
    char msg[] = "{\"status\": false, \"msg\": \"User not found\"}";
    http_send_body(h, msg, strlen(msg));
  }

  // خالی کردن حافظه برای جلوگیری از سر ریز شدن
  fiobj_free(u_obj);
  fiobj_free(p_obj);

  return;
}