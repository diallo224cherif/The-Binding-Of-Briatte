#ifndef ITEM_H
#define ITEM_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    float hpMax;      // Vie maximale
    int shield;       // Bouclier (1 bouclier = 1 coup)
    float dmg;        // Dégâts
    int ps;           // Tir perçant (0=false, 1=true)
    int ss;           // Tir spectral (0=false, 1=true)
    int flight;       // Vol (0=false, 1=true)
} Item;

// CRUD Operations
Item* create_item(const char *name);
void set_item_stat(Item *item, const char *stat, const char *value);
void display_item(const Item *item);
void display_all_items(Item **items, int nb_items);
int delete_item(Item **items, int *nb_items, const char *name);
int modify_item(Item *item);

// Sauvegarde/Chargement
int save_items_to_file(Item **items, int nb_items, const char *filename);
int load_items_from_file(Item **items, int *nb_items, const char *filename);

// Utilitaires
void parse_item_line(Item *item, const char *line);
void free_item(Item *item);

#endif