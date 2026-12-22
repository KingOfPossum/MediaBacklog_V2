#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "api.h"
#include "server.h"
#include "igdb_wrapper.h"
#include "databaseManager.h"

static void bind_requests();

void server() {
  bind_requests();
  
  #if defined(ESP32) || defined(ESP_PLATFORM)
    start_server(80);
  #else
    start_server(1234);
  #endif
}

static void bind_requests() {
  bind_request(GET, "/getGame", get_game_func);
  bind_request(GET, "/getLibrary", get_library_func);
  bind_request(GET, "/clearDatabase", clear_database_func);
  bind_request(GET, "/IGDBGame", get_igdb_game_func);

  bind_request(POST, "/newGame", get_new_game_func);
  bind_request(POST, "/removeGame", remove_game_func);
  bind_request(POST, "/updateGame", update_game_func);
  bind_request(POST, "/review", update_review_func);
}

BindingResponse *get_new_game_func(char *json) {
  printf("-----------Adding new Game--------\n");
  
  char game_name[128];
  char platform[128];
  char status[128];
  int rating;
  char date[128];

  sscanf(json,"{\"game\":\"%[^\"]\",\"platform\":\"%[^\"]\",\"status\":\"%[^\"]\",\"rating\":%d,\"date\":\"%[^\"]\"}",game_name,platform,status,&rating,date);
  
  printf("Searching for game: %s (%s) (Added on %s)...\n",game_name,platform,date);
  
  IGDBEntry new_game = getGame(game_name,platform);
 
  APILibraryGameEntry library_game = add_game_to_library(game_name, platform, status, rating, date, new_game);
  print_APILibraryGameEntry(library_game);  
  
  char *returned_json = APILibraryGameEntry_to_json(library_game);
  
  free_entry(&new_game);
  free_APILibraryGameEntry(&library_game);

  printf("----------------------------------\n\n");
  
  BindingResponse *response = malloc(sizeof(BindingResponse));
  if (response != NULL) {
    response->response_code = OK;
    response->response_reason = get_response_reason(response->response_code);
    response->response = returned_json;
  }

  return response;
}
  
BindingResponse *remove_game_func(char *json) {
  printf("--------Removing Game-------------\n");

  int library_id;

  sscanf(json, "{\"library_id\":%d}", &library_id);

  printf("Removing Game (ID:%d) ...\n", library_id);

  remove_game_from_library(library_id);

  printf("----------------------------------\n\n");

  BindingResponse *response = malloc(sizeof(BindingResponse));
  if (response != NULL) {
    response->response_code = OK;
    response->response_reason = get_response_reason(response->response_code);
    response->response = NULL;
  }

  return response;  
}

BindingResponse *update_game_func(char *json) {
  printf("----------Update Game-------------\n");

  int library_id;
  char status[128];
  int rating;

  sscanf(json, "{\"id\":%d,\"status\":\"%[^\"]\",\"rating\":%d}", &library_id, status, &rating);

  printf("Updating Game (ID:%d, status: %s, rating:%d) ...\n", library_id, status, rating);

  update_library_entry(library_id, status, rating);

  printf("----------------------------------\n\n");

  BindingResponse *response = malloc(sizeof(BindingResponse));
  if (response != NULL) {
    response->response_code = OK;
    response->response_reason = get_response_reason(response->response_code);
    response->response = NULL;
  }

  return response; 
}

BindingResponse *update_review_func(char *json) {
  BindingResponse *response = malloc(sizeof(BindingResponse));
  if (response != NULL) {
    response->response_code = OK;
    response->response_reason = get_response_reason(response->response_code);
    response->response = NULL;
  }
  
  printf("----------Update Review-----------\n");

  int library_id;
  char review[400];

  int matched = sscanf(json, "{\"id\":%d,\"review\":\"%399[^\"]\"}", &library_id, review);

  if (matched < 2) {
    /* Prüfen, ob es schlicht ein leeres Review ("review":"") war */
    char *pos = strstr(json, "\"review\":\"\"");
    if (matched >= 1 && pos != NULL) {
      printf("Review empty\n");
      review[0] = '\0';
    } else {
      printf("Failed to parse review JSON: %s\n", json ? json : "(null)");

      response->response_code = BAD_REQUEST;
      response->response_reason = get_response_reason(response->response_code);
      response->response = strdup("{\"error\":\"Invalid JSON\"}");
      
      return response;
    }
  }

  printf("Updating Review of Game (ID:%d, review: |%s|) ...\n", library_id, review);

  update_library_review(library_id, review);

  printf("----------------------------------\n\n");

  return response; 
}

BindingResponse *get_game_func(char *request) {
  char *game_name = get_query_param(request, "name");
  char *game_platform = get_query_param(request, "platform");
  printf("Lookup for game %s (%s) in database...\n",game_name, game_platform);
  
  APILibraryGameEntry game = get_game_from_library_by_name(game_name);
  
  char *json = APILibraryGameEntry_to_json(game);
  
  free_APILibraryGameEntry(&game);
  
  printf("%s\n",json);
  
  BindingResponse *response = malloc(sizeof(BindingResponse));
  if (response != NULL) {
    response->response_code = OK;
    response->response_reason = get_response_reason(response->response_code);
    response->response = json;
  }

  return response; 
}
  
BindingResponse *get_library_func(char *request) {
  APILibrary library = get_library();
  
  char *json = APILibrary_to_json(library);
  
  free_APILibrary(&library);
  
  BindingResponse *response = malloc(sizeof(BindingResponse));
  if (response != NULL) {
    response->response_code = OK;
    response->response_reason = get_response_reason(response->response_code);
    response->response = json;
  }

  return response;  
}

BindingResponse *clear_database_func(char *request) {
  clear_database();

  BindingResponse *response = malloc(sizeof(BindingResponse));
  if (response != NULL) {
    response->response_code = OK;
    response->response_reason = get_response_reason(response->response_code);
    response->response = NULL;
  }

  return response; 
}

BindingResponse *get_igdb_game_func(char *request) {
  char *game_name = get_query_param(request, "name");
  char *platform = get_query_param(request,"platform");

  IGDBEntry igdb_game = getGame(game_name, platform);
  
  char *json = IGDBEntry_to_json(igdb_game);

  free_entry(&igdb_game);

  BindingResponse *response = malloc(sizeof(BindingResponse));
  if (response != NULL) {
    response->response_code = OK;
    response->response_reason = get_response_reason(response->response_code);
    response->response = json;
  }

  return response; 
}