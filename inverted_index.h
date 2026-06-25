#ifndef INVERTED_INDEX_H
#define INVERTED_INDEX_H
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define FAILURE -1
#define SUCCESS 0
#define FILE_NOT_PRESENT 1
#define FILE_EMPTY 2
#define REPETITION 3
#define LIST_EMPTY 4

typedef struct node{
    char filename[25];
    struct node *link;

}file_node_t;
typedef struct node1{
    char word[25];
    int file_count;
    struct node2* sub_link;
    struct node1 *main_link;
}main_node;
typedef struct node2{
    int word_count;
    char file_name[25];
    struct node2 *link;
}sub_node;
typedef struct hash{
    int index;
    struct node1 *link;//beacuse we are storing main node address in hash table
}hash_t;

int file_validation_n_file_list(file_node_t **f_head,char *argv[]);
int isFileempty(char *filename);
int create_list_of_files(file_node_t **f_head,char *new_filename);
int check_duplicate(file_node_t **f_head,char *new_filename);
void display_list(file_node_t *f_head);
int create_database(file_node_t *f_head,hash_t *arr);
int read_datafile(char *filename,hash_t *arr);
void create_HT(hash_t *arr,int size);
main_node *create_main_node(char *word,char *filename);
sub_node *create_sub_node(char *filename);
int display_database(hash_t *arr);
int search_database(hash_t *arr,char *search_word);
int update_database(hash_t *arr, file_node_t **f_head);
int save_database(hash_t *arr);

#endif