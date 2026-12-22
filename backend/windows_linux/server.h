#ifndef SERVER_H
#define SERVER_H

#ifdef __cplusplus
extern "C" {
#endif

BindingResponse *get_new_game_func(char *json);
BindingResponse *remove_game_func(char *json);
BindingResponse *update_game_func(char *json);
BindingResponse *update_review_func(char *json);

BindingResponse *get_game_func(char *request);
BindingResponse *get_library_func(char *request);
BindingResponse *clear_database_func(char *request);
BindingResponse *get_igdb_game_func(char *request);

void server();

#ifdef __cplusplus
}
#endif

#endif