#include "room.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Room* create_room(int id, int height, int width) {
    Room *room = (Room*)malloc(sizeof(Room));
    if (!room) return NULL;

    room->id = id;
    room->height = height;
    room->width = width;

    room->grid = (char**)malloc(height * sizeof(char*));
    for (int i = 0; i < height; i++) {
        room->grid[i] = (char*)malloc(width * sizeof(char));
    }

    return room;
}

void free_room(Room *room) {
    if (room) {
        for (int i = 0; i < room->height; i++) {
            free(room->grid[i]);
        }
        free(room->grid);
        free(room);
    }
}

void init_room_with_doors(Room *room) {
    for (int i = 0; i < room->height; i++) {
        for (int j = 0; j < room->width; j++) {
            room->grid[i][j] = ' ';
        }
    }

    // Murs sur les bords
    for (int j = 0; j < room->width; j++) {
        room->grid[0][j] = 'W';
        room->grid[room->height-1][j] = 'W';
    }
    for (int i = 0; i < room->height; i++) {
        room->grid[i][0] = 'W';
        room->grid[i][room->width-1] = 'W';
    }

    // Portes au milieu
    room->grid[0][room->width/2] = 'D';
    room->grid[room->height-1][room->width/2] = 'D';
    room->grid[room->height/2][0] = 'D';
    room->grid[room->height/2][room->width-1] = 'D';
}

void display_room(const Room *room) {
    printf("\n=== SALLE ID: %d (%dx%d) ===\n", room->id, room->height, room->width);

    // Afficher les indices des colonnes
    printf("   ");
    for (int j = 0; j < room->width; j++) {
        printf("%2d ", j);
    }
    printf("\n");

    // Afficher la grille
    for (int i = 0; i < room->height; i++) {
        printf("%2d ", i);
        for (int j = 0; j < room->width; j++) {
            printf(" %c ", room->grid[i][j]);
        }
        printf("\n");
    }
    printf("========================\n");
}

int is_within_bounds(const Room *room, int x, int y) {
    return (x >= 0 && x < room->height && y >= 0 && y < room->width);
}

int is_valid_char(char c) {
    return (c == ' ' || c == 'R' || c == 'G' || c == 'S' || c == 'H');
}

int is_door_or_wall(char c) {
    return (c == 'W' || c == 'D');
}

int modify_cell(Room *room, int x, int y, char c) {
    if (!is_within_bounds(room, x, y)) {
        printf("ERREUR: Coordonnees hors limites!\n");
        return 0;
    }

    if (is_door_or_wall(room->grid[x][y])) {
        printf("ERREUR: Impossible de modifier un mur (W) ou une porte (D)!\n");
        return 0;
    }

    if (!is_valid_char(c)) {
        printf("ERREUR: Caractere '%c' non valide!\n", c);
        return 0;
    }

    room->grid[x][y] = c;
    printf("Cellule (%d,%d) modifiee en '%c'\n", x, y, c);
    return 1;
}

int delete_room(Room **rooms, int *nb_rooms, int id) {
    int index = -1;

    for (int i = 0; i < *nb_rooms; i++) {
        if (rooms[i]->id == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("ERREUR: Aucune salle avec l'ID %d\n", id);
        return 0;
    }

    free_room(rooms[index]);

    for (int i = index; i < *nb_rooms - 1; i++) {
        rooms[i] = rooms[i + 1];
    }

    (*nb_rooms)--;
    printf("Salle ID %d supprimee\n", id);
    return 1;
}

int save_rooms(Room **rooms, int nb_rooms, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("ERREUR: Impossible de creer %s\n", filename);
        return 0;
    }

    fprintf(file, "{%d}\n", nb_rooms);

    for (int r = 0; r < nb_rooms; r++) {
        Room *room = rooms[r];
        fprintf(file, "[%d | %d] %d\n", room->height, room->width, room->id);

        for (int i = 0; i < room->height; i++) {
            for (int j = 0; j < room->width; j++) {
                fputc(room->grid[i][j], file);
            }
            fputc('\n', file);
        }
        fputc('\n', file);
    }

    fclose(file);
    printf("Sauvegarde dans %s\n", filename);
    return 1;
}

int load_rooms(Room **rooms, int *nb_rooms, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("ERREUR: Impossible d'ouvrir %s\n", filename);
        return 0;
    }

    char line[256];

    if (!fgets(line, sizeof(line), file)) {
        fclose(file);
        return 0;
    }

    int expected;
    if (sscanf(line, "{%d}", &expected) != 1) {
        printf("ERREUR: Format de fichier invalide\n");
        fclose(file);
        return 0;
    }

    *nb_rooms = 0;

    for (int r = 0; r < expected; r++) {
        if (!fgets(line, sizeof(line), file)) break;

        int height, width, id;
        if (sscanf(line, "[%d | %d] %d", &height, &width, &id) != 3) {
            printf("ERREUR: Format d'en-tete invalide\n");
            break;
        }

        Room *room = create_room(id, height, width);
        if (!room) break;

        for (int i = 0; i < height; i++) {
            if (!fgets(line, sizeof(line), file)) break;

            for (int j = 0; j < width && j < (int)strlen(line); j++) {
                room->grid[i][j] = line[j];
            }
        }

        rooms[(*nb_rooms)++] = room;
        fgets(line, sizeof(line), file);
    }

    fclose(file);
    printf("Charge %d salles depuis %s\n", *nb_rooms, filename);
    return 1;
}