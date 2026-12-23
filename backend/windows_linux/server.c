#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "api.h"
#include "server.h"
#include "igdb_wrapper.h"
#include "databaseManager.h"

static void bind_requests();

char valid_status_values[4][10] = {"Not Played", "Started", "Completed", "Aborted"};
int num_status_values = 4;

char valid_platforms[24][20] = {"PC", "PS1", "PS2", "PS3", "PS4", "PS5", "PSP", "PSVita", "NES", "SNES", "N64", "GameCube", "Wii", "WiiU", "Switch", "Switch 2", "GameBoy", "GameBoy Advance", "DS", "3DS", "XBOX", "XBOX 360", "XBOX One", "XBOX Series X"};
int num_valid_platforms = 24;

void server() {
  bind_requests();
  
  #if defined(ESP32) || defined(ESP_PLATFORM)
    start_server(80);
  #else
    start_server(1234);
  #endif
}

static void bind_requests() {
  // Get infos for a specific game
  bind_request(HTTP_GET, "/games", get_game_func);

  // Get all games from library
  bind_request(HTTP_GET, "/library/games", get_library_func);
  // Add new game to library
  bind_request(HTTP_POST, "/library/games", add_game_func);
  // Delete game from library
  bind_request(HTTP_DELETE, "/library/games", delete_game_func);
  // Update game from library
  bind_request(HTTP_PATCH, "/library/games", update_game_func);
  // Update review for a game from the library
  bind_request(HTTP_PATCH, "/library/games/reviews", update_review_func);

  // Get igdb infos of a game
  bind_request(HTTP_GET, "/igdb", get_igdb_game_func);

  // Clear the whole database (ONLY FOR DEVELOPMENT)
  bind_request(HTTP_DELETE, "/database", clear_database_func);
}

BindingResponse *add_game_func(char *json) {
  BindingResponse *response = malloc(sizeof(BindingResponse));
  if (response != NULL) {
    response->response_code = OK;
  }
  else {
    return NULL;
  }

  printf("-----------Adding new Game--------\n");
  
  char game_name[128];
  char platform[128];
  char status[128];
  int rating;
  char date[128];

  int matched = sscanf(json,"{\"game\":\"%127[^\"]\",\"platform\":\"%127[^\"]\",\"status\":\"%127[^\"]\",\"rating\":%d,\"date\":\"%127[^\"]\"}",game_name,platform,status,&rating,date);
  
  if (matched != 5) {
    response->response_code = BAD_REQUEST;
    response->response = strdup("{\"error\": \"Bad Request\", \"message\": \"Body has incorrect format\"}");
    return response;
  } else if (!validate_platform(platform)) {
    response->response_code = BAD_REQUEST;
    response->response = strdup("{\"error\": \"Bad Request\", \"message\": \"Given platform is not a valid platform\"}");
    return response;
  } else if (!validate_status(status)) {
    response->response_code = BAD_REQUEST;
    response->response = strdup("{\"error\": \"Bad Request\", \"message\": \"Given status is not a valid status\"}");
    return response;
  } else if (!validate_rating(rating)) {
    response->response_code = BAD_REQUEST;
    response->response = strdup("{\"error\": \"Bad Request\", \"message\": \"Given rating is invalid. Must Either be -1 (No rating) or between 0 and 25\"}");
    return response;
  } else if (!validate_date(date)) {
    response->response_code = BAD_REQUEST;
    response->response = strdup("{\"error\": \"Bad Request\", \"message\": \"Given date has incorrect format. Must be YYYY-MM-DD\"}");
    return response;
  }

  printf("Searching for game: %s (%s) (Added on %s)...\n",game_name,platform,date);
  
  IGDBEntry new_game = getGame(game_name,platform);
 
  APILibraryGameEntry library_game = add_game_to_library(game_name, platform, status, rating, date, new_game);
  print_APILibraryGameEntry(library_game);  
  
  response->response = APILibraryGameEntry_to_json(library_game);
  
  free_entry(&new_game);
  free_APILibraryGameEntry(&library_game);

  printf("----------------------------------\n\n");

  return response;
}
  
BindingResponse *delete_game_func(char *json) {
  printf("--------Removing Game-------------\n");

  int library_id;

  sscanf(json, "{\"library_id\":%d}", &library_id);

  printf("Removing Game (ID:%d) ...\n", library_id);

  remove_game_from_library(library_id);

  printf("----------------------------------\n\n");

  BindingResponse *response = malloc(sizeof(BindingResponse));
  if (response != NULL) {
    response->response_code = OK;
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
    response->response = NULL;
  }

  return response; 
}

BindingResponse *update_review_func(char *json) {
  BindingResponse *response = malloc(sizeof(BindingResponse));
  if (response != NULL) {
    response->response_code = OK;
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
    response->response = json;
  }

  return response;  
}

BindingResponse *clear_database_func(char *request) {
  clear_database();

  BindingResponse *response = malloc(sizeof(BindingResponse));
  if (response != NULL) {
    response->response_code = OK;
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
    response->response = json;
  }

  return response; 
}

int validate_status(char *status) {
  for (int i = 0;i < num_status_values; i++) {
    if(strcmp(status, valid_status_values[i]) == 0) {
      return 1;
    }
  }

  return 0;
}

int validate_platform(char *platform) {
  for (int i = 0; i < num_valid_platforms; i++) {
    if(strcmp(platform, valid_platforms[i]) == 0) {
      return 1;
    }
  }

  return 0;
}

int validate_rating(int rating) {
  if (rating < -1 || rating > 25) {
    return 0;
  }
  
  return 1;
}

int validate_date(char *date) {
  int y, m, d;
  return sscanf(date, "%4d-%2d-%2d",&y,&m,&d) == 3 && strlen(date) == 10;
}