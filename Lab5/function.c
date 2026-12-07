#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "function.h"

#define LINE_SIZE 200

static Cat *create_cat(int id, const char *name, int age, const char *breed)
{
    Cat *cat = malloc(sizeof(Cat));
    if (cat == NULL) {
        return NULL;
    }
    cat->id = id;
    snprintf(cat->name, NAME_SIZE, "%s", name);
    cat->age = age;
    snprintf(cat->breed, BREED_SIZE, "%s", breed);
    cat->next = NULL;
    return cat;
}

static void append_cat(CatList *list, Cat *cat)
{
    if (list->first == NULL) {
        list->first = cat;
    } else {
        list->last->next = cat;
    }
    list->last = cat;
    list->count++;
}

void list_init(CatList *list)
{
    list->first = NULL;
    list->last = NULL;
    list->count = 0;
    list->next_id = 1;
}

void list_free(CatList *list)
{
    Cat *current = list->first;
    while (current != NULL) {
        Cat *next = current->next;
        free(current);
        current = next;
    }
    list_init(list);
}

int add_cat(CatList *list, const char *name, int age, const char *breed)
{
    Cat *cat = create_cat(list->next_id, name, age, breed);
    if (cat == NULL) {
        return 0;
    }
    append_cat(list, cat);
    list->next_id++;
    return 1;
}

Cat *find_cat(const CatList *list, int id)
{
    Cat *current = list->first;
    while (current != NULL) {
        if (current->id == id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

int delete_cat(CatList *list, int id)
{
    Cat *prev = NULL;
    Cat *current = list->first;

    while (current != NULL && current->id != id) {
        prev = current;
        current = current->next;
    }
    if (current == NULL) {
        return 0;
    }

    if (prev == NULL) {
        list->first = current->next;
    } else {
        prev->next = current->next;
    }
    if (current == list->last) {
        list->last = prev;
    }
    free(current);
    list->count--;
    return 1;
}

void edit_cat(Cat *cat, const char *name, int age, const char *breed)
{
    snprintf(cat->name, NAME_SIZE, "%s", name);
    cat->age = age;
    snprintf(cat->breed, BREED_SIZE, "%s", breed);
}

void print_cat(const Cat *cat)
{
    printf("ID: %d | Name: %s | Age: %d | Breed: %s\n",
           cat->id, cat->name, cat->age, cat->breed);
}

void print_cats(const CatList *list)
{
    if (list->count == 0) {
        printf("The list is empty.\n");
        return;
    }
    for (const Cat *current = list->first; current != NULL; current = current->next) {
        print_cat(current);
    }
    printf("Total: %d\n", list->count);
}

int search_by_name(const CatList *list, const char *part)
{
    int found = 0;
    for (const Cat *current = list->first; current != NULL; current = current->next) {
        if (strstr(current->name, part) != NULL) {
            print_cat(current);
            found++;
        }
    }
    return found;
}

int search_by_breed(const CatList *list, const char *part)
{
    int found = 0;
    for (const Cat *current = list->first; current != NULL; current = current->next) {
        if (strstr(current->breed, part) != NULL) {
            print_cat(current);
            found++;
        }
    }
    return found;
}

int search_by_age(const CatList *list, int age)
{
    int found = 0;
    for (const Cat *current = list->first; current != NULL; current = current->next) {
        if (current->age == age) {
            print_cat(current);
            found++;
        }
    }
    return found;
}

int load_from_file(CatList *list, const char *filename)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return -1;
    }

    list_free(list);

    char line[LINE_SIZE];
    int line_number = 0;
    int loaded = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        line_number++;
        if (line[0] == '\n' || line[0] == '\r') {
            continue;
        }

        int id;
        int age;
        char name[NAME_SIZE];
        char breed[BREED_SIZE];

        /* 49 = NAME_SIZE - 1 and BREED_SIZE - 1 */
        int fields = sscanf(line, "%d|%49[^|]|%d|%49[^\r\n]", &id, name, &age, breed);
        if (fields != 4 || id <= 0 || age < 0 || age > MAX_AGE) {
            printf("Line %d skipped: wrong format.\n", line_number);
            continue;
        }
        if (find_cat(list, id) != NULL) {
            printf("Line %d skipped: ID %d is already used.\n", line_number, id);
            continue;
        }

        Cat *cat = create_cat(id, name, age, breed);
        if (cat == NULL) {
            fclose(file);
            list_free(list);
            return -1;
        }
        append_cat(list, cat);
        if (id >= list->next_id) {
            list->next_id = id + 1;
        }
        loaded++;
    }

    fclose(file);
    return loaded;
}

int save_to_file(const CatList *list, const char *filename)
{
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        return 0;
    }
    for (const Cat *current = list->first; current != NULL; current = current->next) {
        fprintf(file, "%d|%s|%d|%s\n", current->id, current->name, current->age, current->breed);
    }
    fclose(file);
    return 1;
}

static int read_line(char *buffer, int size)
{
    if (fgets(buffer, size, stdin) == NULL) {
        return 0;
    }
    size_t length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    } else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
    return 1;
}

static int is_number_string(const char *str)
{
    size_t length = strlen(str);
    if (length == 0 || length > 9) {
        return 0;
    }
    for (size_t i = 0; i < length; i++) {
        if (!isdigit((unsigned char)str[i])) {
            return 0;
        }
    }
    return 1;
}

int read_int(const char *prompt, int min, int max, int *value)
{
    char line[LINE_SIZE];

    while (1) {
        printf("%s", prompt);
        if (!read_line(line, sizeof(line))) {
            return 0;
        }
        if (is_number_string(line)) {
            int number = atoi(line);
            if (number >= min && number <= max) {
                *value = number;
                return 1;
            }
        }
        printf("Enter a whole number from %d to %d.\n", min, max);
    }
}

int read_text(const char *prompt, char *buffer, int size)
{
    while (1) {
        printf("%s", prompt);
        if (!read_line(buffer, size)) {
            return 0;
        }
        if (buffer[0] == '\0') {
            printf("The field cannot be empty.\n");
        } else if (strchr(buffer, '|') != NULL) {
            printf("The symbol '|' is not allowed.\n");
        } else {
            return 1;
        }
    }
}
