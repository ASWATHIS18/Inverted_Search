#include "inverted_index.h"
#include<ctype.h>
int save_database(hash_t *arr){
    //check the filename is .txt or not
    //if .txt file then save
    //else return failure
    //imagine databse filename =save.txt
    //open a file in write mode
   char filename[25];
    printf("Enter the filename to save:\n");
    scanf("%s", filename);

    // Check if it's a .txt file
    char *ext = strstr(filename, ".txt");
    if (ext == NULL)
    {
        printf("Please provide a valid .txt filename!\n");
        return FAILURE;
    }
    //open file
    FILE *fptr = fopen(filename, "w");
    //validation
    if (fptr == NULL)
    {
        printf("Error opening %s for writing.\n", filename);
        return FAILURE;
    }
    //write
    for (int i = 0; i < 27; i++)
    {
        if (arr[i].link != NULL)
        {
            main_node *temp = arr[i].link;
            while (temp != NULL)
            {
                fprintf(fptr, "index[%d];%d;%s;", i, temp->file_count, temp->word);
                sub_node *temp_sub = temp->sub_link;
                while (temp_sub)
                {
                    fprintf(fptr, "%s;%d;", temp_sub->file_name, temp_sub->word_count);
                    temp_sub = temp_sub->link;
                }
                fprintf(fptr, "\n");
                temp = temp->main_link;
            }
        }
    }

    fclose(fptr);
}