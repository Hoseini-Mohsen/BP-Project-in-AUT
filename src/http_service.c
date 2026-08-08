#include "../lib/facil/fiobj/fiobj_str.h"
#include "fiobject.h"
#include "main.h"
#include "user_controller.h"

/* TODO: edit this function to handle HTTP data and answer Websocket requests.*/
static void on_http_request(http_s *h) {
  /* set a response and send it (finnish vs. destroy). */
  // roting

  fio_str_info_s method = fiobj_obj2cstr(h -> method);
  fio_str_info_s path = fiobj_obj2cstr(h -> path);
  
  FIO_LOG_INFO("method: %s", method.data);
  FIO_LOG_INFO("path: %s", path.data);
  
  if(strcmp(method.data, "POST") == 0) {
    // method is POST
    
    http_parse_body(h);

    // ثبت کردن اشیا
    FIOBJ key = fiobj_str_new("content-type", 12);
    FIOBJ val = fiobj_str_new("application/json; charset=utf-8", 25);

    // استفاده کردن اشیا در هدر
    http_set_header(h, key, val);

    // آزاد سازی حافظه
    fiobj_free(key);
    fiobj_free(val);

    // بررسی روت وارد شده
    if (strcmp(path.data, "/user/create") == 0){
        // path is /user/create
        User_Create(h);
        return;
    }

    else if(strcmp(path.data, "/user/read-all") == 0){
      // path is /user/read-all
      User_ReadAll(h);
      return;
    }

    else if(strcmp(path.data, "/user/read-by-id") == 0){
      // path is /user/read-by-id
      User_ReadById(h);
      return;
    }

    else if(strcmp(path.data, "/user/update") == 0){
      // path is /user/update
      User_Update(h);
      return;
    }

    else if(strcmp(path.data, "/user/delete") == 0){
      // path is /user/delete
      User_Delete(h);
      return;
    }

    else if(strcmp(path.data, "/user/login") == 0){
      // path is /user/login
      User_Login(h);
      return;
    }

    else {
      // path is not desirable
      h->status = 404;
      http_send_body(h, "Not Found", 9);
      return;
    }

  }

  else if(strcmp(method.data, "GET") == 0){
    //method is GET

    http_parse_body(h);

    // ثبت کردن اشیا
    FIOBJ key = fiobj_str_new("content-type", 12);
    FIOBJ val = fiobj_str_new("application/json; charset=utf-8", 25);

    // استفاده کردن اشیا در هدر
    http_set_header(h, key, val);

    // آزاد سازی حافظه
    fiobj_free(key);
    fiobj_free(val);

    if(strcmp(path.data, "/login") == 0){
      // path is /login
      http_sendfile2(h, "./public/", 9, "index.html", 10);
      return;
    }
    else {
      // path is not desirable
      const char msg[] = "Route not found";
      http_send_body(h, (void *)msg, strlen(msg));
      return;
    }
  } 
  
  else {
    // method is not POST or GET
    const char msg[] = "{\"msg\" : \"Use only POST and GET method\"}";
    http_send_body(h, (void *)msg, strlen(msg));
  }
}

/* starts a listeninng socket for HTTP connections. */
void initialize_http_service(void) {
  /* listen for inncoming connections */
  if (http_listen(fio_cli_get("-p"), fio_cli_get("-b"),
                  .on_request = on_http_request,
                  .max_body_size = fio_cli_get_i("-maxbd") * 1024 * 1024,
                  .ws_max_msg_size = fio_cli_get_i("-max-msg") * 1024,
                  .public_folder = fio_cli_get("-public"),
                  .log = fio_cli_get_bool("-log"),
                  .timeout = fio_cli_get_i("-keep-alive"),
                  .ws_timeout = fio_cli_get_i("-ping")) == -1) {
    /* listen failed ?*/
    perror("ERROR: facil couldn't initialize HTTP service (already running?)");
    exit(1);
  }
}