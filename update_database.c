#include "inverted_index.h"
#include <stdio.h>
#include <string.h>

int update_database(hash_t *arr, file_node_t **f_head)
{
    char filename[25];
    printf("Enter the new file name:\n");
    scanf("%s", filename);

    // Validate file 
    int new_file = isFileempty(filename);
    if (new_file == FILE_NOT_PRESENT)
    {
        printf("File %s is not present.\n", filename);
        return FILE_NOT_PRESENT;
    }
    else if (new_file == FILE_EMPTY)
    {
        printf("File %s is empty.\n", filename);
        return FILE_EMPTY;
    }
    else if (new_file == FAILURE)
    {
        printf("File %s is not a .txt file.\n", filename);
        return FAILURE;
    }

   // Add file to linked list 
    new_file = create_list_of_files(f_head, filename);
    if (new_file== REPETITION)
    {
        printf("File %s already exists in the list.\n", filename);
        return REPETITION;
    }
    else if (new_file == FAILURE)
    {
        printf("Failed to add file %s to the list.\n", filename);
        return FAILURE;
    }
   
    // Create database for the new file 
    file_node_t *temp = *f_head;
    while (temp != NULL)
    {
        if (strcmp(temp->filename, filename) == 0)
        {
            create_database(temp, arr);
            printf("Database updated successfully with %s!\n", filename);
            break;
        }
        temp = temp->link;
    }

    return SUCCESS;
}
