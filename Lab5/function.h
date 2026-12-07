#ifndef FUNCTION_H
#define FUNCTION_H
#define NAME_SIZE 50
#define BREED_SIZE 50
#define MAX_AGE 30
#define MAX_ID 999999999

typedef struct Cat {
    int id;
    char name[NAME_SIZE];
    int age;
    char breed[BREED_SIZE];
    struct Cat *next;
} Cat;

typedef struct {
    Cat *first;
    Cat *last;
    int count;
    int next_id;
} CatList;

void list_init(CatList *list);
void list_free(CatList *list);

int add_cat(CatList *list, const char *name, int age, const char *breed);
int delete_cat(CatList *list, int id);
Cat *find_cat(const CatList *list, int id);
void edit_cat(Cat *cat, const char *name, int age, const char *breed);

void print_cat(const Cat *cat);
void print_cats(const CatList *list);

int search_by_name(const CatList *list, const char *part);
int search_by_breed(const CatList *list, const char *part);
int search_by_age(const CatList *list, int age);

int load_from_file(CatList *list, const char *filename);
int save_to_file(const CatList *list, const char *filename);

int read_int(const char *prompt, int min, int max, int *value);
int read_text(const char *prompt, char *buffer, int size);

#endif
