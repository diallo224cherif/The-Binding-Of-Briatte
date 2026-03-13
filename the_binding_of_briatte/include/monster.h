#ifndef MONSTER_H
#define MONSTER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MONSTERS 50
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    float hpMax;      // Points de vie
    int shoot;        // 1 = tire, 0 = court vers joueur
    int ss;           // Tir spectral (1 = traverse rochers)
    int flight;       // Vol (1 = ignore obstacles)
} Monster;

// CRUD Operations
Monster* create_monster(const char *name);
void set_monster_stat(Monster *monster, const char *stat, const char *value);
void display_monster(const Monster *monster);
void display_all_monsters(Monster **monsters, int nb_monsters);
int delete_monster(Monster **monsters, int *nb_monsters, const char *name);
int modify_monster(Monster *monster);

// Sauvegarde/Chargement
int save_monsters_to_file(Monster **monsters, int nb_monsters, const char *filename);
int load_monsters_from_file(Monster **monsters, int *nb_monsters, const char *filename);

// Utilitaires
void parse_monster_line(Monster *monster, const char *line);
void free_monster(Monster *monster);

#endif