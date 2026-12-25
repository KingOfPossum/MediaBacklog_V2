#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "api.h"

#ifdef _WIN32
  #include <winsock2.h>

  #define socketType SOCKET
  #define close_socket closesocket
#elif defined (__linux__)
  #include <sys/socket.h>
  #include <netinet/in.h>
  #include <arpa/inet.h>
  #include <unistd.h>

  #define socketType int
  #define close_socket close
#elif defined (ESP_PLATFORM) || defined(ESP32)
  #include <lwip/sockets.h>
  #include <lwip/netdb.h>

  #define socketType int
  #define close_socket lwip_close
#endif

#define BUFFER_SIZE 2048

bindings api_bindings;

static void handle_request_binding(char *body, char *full_route, socketType client_socket, binding route_binding);
static void handle_cors_preflight(socketType client_socket);

void init_server() {
  memset(&api_bindings,0,sizeof(bindings));
}

void start_server(int port) {
  struct sockaddr_in service;
  char *buffer = calloc(BUFFER_SIZE, sizeof(char));

  socketType server_socket, client_socket;
  
  #ifdef _WIN32
  int addrlen = sizeof(service);
  
  WSADATA wsadata;
  int wsaerr;
  
  WORD wVersionRequested = MAKEWORD(2,2);
  
  wsaerr = WSAStartup(wVersionRequested,&wsadata);
  if(wsaerr != 0) {
    printf("Winsock dll not found!\n");
  }
  else {
    printf("Winsock dll found!\n");
    printf("Status: %s\n",wsadata.szSystemStatus);
  }
  
  server_socket = INVALID_SOCKET;
  #elif defined(__linux__) || defined(ESP_PLATFORM) || defined(ESP32)
  socklen_t addrlen = sizeof(service);
  #endif  

  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  
  #ifdef _WIN32
    if(server_socket == INVALID_SOCKET) {
      printf("Socket failed with error: %d\n",WSAGetLastError());
      WSACleanup();
      return;
    }
    else{
      printf("Socket is OK\n");
    }
  #elif defined(__linux__) || defined(ESP_PLATFORM) || defined(ESP32)
    if(server_socket < 0) {
      printf("Socket failed with error");
      return;
    }
    else {
      printf("Socket is OK\n");
    }

    int opt = 1;
    if(setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
      printf("Error: setsockopt\n");
      close_socket(server_socket);
      return;
    }
  #endif

  service.sin_family = AF_INET;
  service.sin_addr.s_addr = INADDR_ANY;
  service.sin_port = htons(port);

  #ifdef _WIN32
    if(bind(server_socket, (struct sockaddr *)&service, sizeof(service)) == SOCKET_ERROR) {
      printf("Binding failed with error: %d\n",WSAGetLastError());
      close_socket(server_socket);
      WSACleanup();
      return;
    }

    if(listen(server_socket, 3) == SOCKET_ERROR) {
    printf("Listening failed with error: %d\n",WSAGetLastError());
    close_socket(server_socket);
    WSACleanup();
    return;
    }

    printf("Windows-Server running on http://localhost:%d\n",port);
  #elif defined(__linux__) || defined(ESP_PLATFORM) || defined(ESP32) 
    if(bind(server_socket, (struct sockaddr *)&service, sizeof(service)) < 0) {
      printf("Binding failed with error\n");
      close_socket(server_socket);
      return;
    }

    if(listen(server_socket, 3) < 0){
      printf("Listening failed with error");
      close_socket(server_socket);
      return;
    }

    printf("Linux-Server running on http://localhost:%d\n",port);
  #endif

  printf("Waiting for connections ...\n\n");

  while(1) {
    client_socket = accept(server_socket, (struct sockaddr*)&service,&addrlen);
    
    #ifdef _WIN32
      if(client_socket == INVALID_SOCKET) {
        printf("Accept failed!\n");
        continue;
      }
      
      int bytes_read = recv(client_socket, buffer, BUFFER_SIZE - 1,0);
    #elif defined(__linux__) || defined(ESP_PLATFORM) || defined(ESP32)
      if(client_socket < 0) {
        printf("Accept failed!\n");
        continue;
      }

      ssize_t bytes_read = recv(client_socket, buffer, BUFFER_SIZE - 1,0);
    #endif

    if(bytes_read <= 0) {
      close_socket(client_socket);
      continue;
    }

    // Filter favicon requests to make output cleaner
    if(strncmp(buffer, "GET /favicon.ico", 16) == 0) {
      char *response = "HTTP/1.1 404 Not Found\r\nConnection: close\r\n\r\n";
      send(client_socket, response, strlen(response), 0);
      close_socket(client_socket);
      continue;
    }

    printf("Request received:\n\n%s\n\n",buffer);

    // Extract HTTP Method, Route and Body
    char *cpy = strdup(buffer);
    char *method_str = strtok(cpy, " ");

    int method = method_str ? decode_method(method_str) : HTTP_INVALID;
    char *full_route = strtok(NULL, " ");
    
    char *route_cpy = strdup(full_route);
    char *simple_route = strtok(route_cpy, "?");

    char *body_start = strstr(buffer,"\r\n\r\n");
    char *body = body_start ? body_start + 4 : NULL;

    printf("METHOD: %d ROUTE: %s FULL ROUTE: %s\nBODY: %s\n\n", method, simple_route, full_route, body ? body : "NONE");

    // CORS Preflight header
    if(method == HTTP_OPTIONS) {
      handle_cors_preflight(client_socket);
      
      close_socket(client_socket);

      memset(buffer,0,BUFFER_SIZE);
      continue;
    }

    // Handle bindings
    for(int i = 0;i < api_bindings.num_bindings;i++) {
      if(api_bindings.all_bindings[i].method == method && strcmp(api_bindings.all_bindings[i].route, simple_route) == 0) {
        handle_request_binding(body, full_route, client_socket, api_bindings.all_bindings[i]);

        break;
      }
    }

    close_socket(client_socket);
    
    memset(buffer,0,BUFFER_SIZE);
    free(route_cpy);
    free(cpy);

    #if defined(ESP_PLATFORM) || defined(ESP_32)
      delay(1);
    #endif
  }

  close_socket(server_socket);

  free(api_bindings.all_bindings);
  free(buffer);

  #ifdef _WIN32
    WSACleanup();
  #endif
}

void bind_request(HTTPMethod method, char *route, BindingResponse *(*func)(char *)) {
  api_bindings.num_bindings++;
  api_bindings.all_bindings = realloc(api_bindings.all_bindings,api_bindings.num_bindings * sizeof(binding));
 
  api_bindings.all_bindings[api_bindings.num_bindings-1].route = route;
  api_bindings.all_bindings[api_bindings.num_bindings-1].func = func;
  api_bindings.all_bindings[api_bindings.num_bindings-1].method = method;
}

static void handle_request_binding(char *body, char *full_route, socketType client_socket, binding route_binding) {  
  BindingResponse *response = NULL;
  
  if (route_binding.method == HTTP_GET) {
    response = route_binding.func(full_route);
  }
  else {
    response = route_binding.func(body);
  }

  char *response_reason = get_response_reason(response ? response->response_code : SERVER_ERROR);
  int content_length = response ? (response->response ? strlen(response->response) : 0) : 0;

  char header[200];
  snprintf(header, sizeof(header),
    "HTTP/1.1 %d %s\r\n"
    "Access-Control-Allow-Origin: *\r\n"
    "Content-Type: application/json\r\n"
    "Connection: close\r\n"
    "Content-Length: %d\r\n"
    "\r\n",
    response ? response->response_code : SERVER_ERROR,
    response_reason,
    content_length
  );

  printf("\nHEADER: %s\n\n", header);
  
  send(client_socket, header, strlen(header), 0);

  if(response && response->response && content_length > 0) { 
    send(client_socket,response->response,strlen(response->response),0);
  }
  
  if (response) {
    free_binding_response(response);
  }

  free(response_reason);
}

static void handle_cors_preflight(socketType client_socket) {
  char *cors_response = 
        "HTTP/1.1 204 No Content\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Access-Control-Allow-Methods: POST, GET, PUT, PATCH, DELETE, OPTIONS\r\n"
        "Access-Control-Allow-Headers: Content-Type\r\n"
        "Connection: close\r\n"
        "\r\n";

  send(client_socket,cors_response, strlen(cors_response),0);
  printf("Responded to CORS Preflight!\n\n");
}

char *get_response_reason(HTTPResponseCode code) {
  switch (code) {
    case OK:
      return strdup("OK");
    case BAD_REQUEST:
      return strdup("BAD REQUEST");
    case NOT_FOUND:
      return strdup("NOT FOUND");
    case SERVER_ERROR:
      return strdup("SERVER ERROR");
  }

  return strdup("");
}

int decode_method(char *method_str) {
  if (strcmp(method_str, "GET") == 0) {
    return HTTP_GET;
  }
  else if (strcmp(method_str, "POST") == 0) {
    return HTTP_POST;
  }
  else if (strcmp(method_str, "PUT") == 0) {
    return HTTP_PUT;
  }
  else if (strcmp(method_str, "PATCH") == 0) {
    return HTTP_PATCH;
  }
  else if (strcmp(method_str, "DELETE") == 0) {
    return HTTP_DELETE;
  }
  else if (strcmp(method_str, "OPTIONS") == 0) {
    return HTTP_OPTIONS;
  }

  return HTTP_INVALID;
}

char *decode_url(char *url) {
  int len = strlen(url);
  int j = 0;

  char *decoded_url = calloc(len * 2 + 1, sizeof(char));

  for(int i = 0; i < len;i++){
    if(url[i] == '+'){
      decoded_url[j++] = ' ';
    }
    else if(i < len - 2 && url[i] == '%' && url[i+1] == '3' && url[i+2] == 'A') {
      decoded_url[j++] = ':';
      i += 2;
    }
    else if(i < len - 2 && url[i] == '%' && url[i+1] == '2' && url[i+2] == '8') {
      decoded_url[j++] = '(';
      i += 2;
    }
    else if(i < len - 2 && url[i] == '%' && url[i+1] == '2' && url[i+2] == '9') {
      decoded_url[j++] = ')';
      i += 2;
    }
    else if(i < len - 2 && url[i] == '%' && url[i+1] == '2' && url[i+2] == '1') {
      decoded_url[j++] = '!';
      i += 2;
    }
    else if(i < len - 2 && url[i] == '%' && url[i+1] == '2' && url[i+2] == '7') {
      decoded_url[j++] = '\'';
      i += 2;
    }
    else if(i < len - 2 && url[i] == '%' && url[i+1] == '2' && url[i+2] == '2') {
      decoded_url[j++] = '\"';
      i += 2;
    }
    else if(i < len - 2 && url[i] == '%' && url[i+1] == '2' && url[i+2] == '6') {
      decoded_url[j++] = '&';
      i += 2;
    }
    else if(i < len - 2 && url[i] == '%' && url[i+1] == '2' && url[i+2] == 'B') {
      decoded_url[j++] = '+';
      i += 2;
    }
    else if(i < len - 2 && url[i] == '%' && url[i+1] == '2' && url[i+2] == 'D') {
      decoded_url[j++] = '-';
      i += 2;
    }
    else if(i < len - 2 && url[i] == '%' && url[i+1] == '3' && url[i+2] == 'F') {
      decoded_url[j++] = '?';
      i += 2;
    }
    else if(i < len - 2 && url[i] == '%' && url[i+1] == '2' && url[i+2] == '5') {
      decoded_url[j++] = '%';
      i += 2;
    }
    else {
      decoded_url[j++] = url[i];
    }
  }

  return decoded_url;
}

char *get_query_param(const char *buffer, const char *key) {
  const char *query_start = strchr(buffer, '?');
  if (!query_start) {
    return NULL;
  }

  char search_key[128];
  snprintf(search_key, sizeof(search_key), "%s=", key);

  const char *key_pos = strstr(query_start, search_key);
  if(!key_pos) {
    return NULL;
  }

  const char *val_start = key_pos + strlen(search_key);
  const char *val_end = val_start;

  while(*val_end != '&' && *val_end != ' ' && *val_end != '\0'){
    val_end++;
  }

  size_t val_len = val_end - val_start;
  char *result = calloc(val_len + 1, sizeof(char));
  strncpy(result, val_start, val_len);
  result[val_len] = '\0';

  char *decoded_param = decode_url(result);
  free(result);

  printf("%s\n", decoded_param);

  return decoded_param;
}

void free_binding_response(BindingResponse *response) {
  free(response->response);
  free(response);
}