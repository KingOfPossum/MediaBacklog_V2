#ifndef API_H
#define API_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum HTTPMethod {
  HTTP_GET,
  HTTP_POST,
  HTTP_PUT,
  HTTP_PATCH,
  HTTP_DELETE,
  HTTP_OPTIONS,
  HTTP_INVALID
} HTTPMethod;

typedef enum HTTPResponseCode {
  OK = 200,
  BAD_REQUEST = 400,
  NOT_FOUND = 404,
  SERVER_ERROR = 500
} HTTPResponseCode;

typedef struct BindingResponse {
  HTTPResponseCode response_code;
  char *response;
} BindingResponse;

typedef struct binding {
  char *route;
  BindingResponse *(*func)(char *);
  HTTPMethod method;
} binding;

typedef struct bindings {
  binding *all_bindings;
  int num_bindings;
} bindings;

void init_server();
void start_server(int port);
void bind_request(HTTPMethod, char *request, BindingResponse *(*func)(char *));

char *get_response_reason(HTTPResponseCode code);
int decode_method(char *method_str);
char *decode_url(char *url);
char *get_query_param(const char *buffer, const char *key);

void free_binding_response(BindingResponse *response);

#ifdef __cplusplus
}
#endif

#endif