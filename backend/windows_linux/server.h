#ifndef SERVER_H
#define SERVER_H

#include "api.h"

#ifdef __cplusplus
extern "C" {
#endif

BindingResponse *add_game_func(char *json);

BindingResponse *delete_game_func(char *json);

BindingResponse *update_game_func(char *json);
BindingResponse *update_review_func(char *json);

BindingResponse *get_game_func(char *request);
BindingResponse *get_library_func(char *request);
BindingResponse *get_igdb_game_func(char *request);

BindingResponse *clear_database_func(char *request);

void server();

int validate_status(char *status);
int validate_platform(char *platform);
int validate_rating(int rating);
int validate_date(char *date);
int validate_library_id(int library_id);

#ifdef __cplusplus
}
#endif

#endif