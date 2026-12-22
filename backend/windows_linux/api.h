#ifndef API_H
#define API_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum HTTPMethod {
  GET,
  POST,
  PUT,
  PATCH,
  DELETE,
  OPTIONS,
  INVALID
} HTTPMethod;

typedef struct binding {
  char *route;
  char *(*func)(char *);
  HTTPMethod method;
} binding;

typedef struct bindings {
  binding *all_bindings;
  int num_bindings;
} bindings;

void init_server();
void start_server(int port);
void bind_request(HTTPMethod, char *request, char *(*func)(char *));

int decode_method(char *method_str);
char *decode_url(char *url);
char *get_query_param(const char *buffer, const char *key);

#ifdef __cplusplus
}
#endif

#endif