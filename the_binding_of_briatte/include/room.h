#ifndef ROOM_H
#define ROOM_H

#include <stdio.h>
#include <stdlib.h>

#define DEFAULT_HEIGHT 9
#define DEFAULT_WIDTH 15
#define MAX_ROOMS 50

typedef struct {
    int id;
    int height;
    int width;
    char **grid;
} Room;

// Fonctions principales
Room* create_room(int id, int height, int width);
void free_room(Room *room);
void init_room_with_doors(Room *room);
void display_room(const Room *room);

// Opérations CRUD
int modify_cell(Room *room, int x, int y, char c);
int delete_room(Room **rooms, int *nb_rooms, int id);

// Sauvegarde/Chargement
int save_rooms(Room **rooms, int nb_rooms, const char *filename);
int load_rooms(Room **rooms, int *nb_rooms, const char *filename);

// Utilitaires
int is_valid_char(char c);
int is_door_or_wall(char c);
int is_within_bounds(const Room *room, int x, int y);

#endif