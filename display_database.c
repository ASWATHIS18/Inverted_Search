#include "inverted_index.h"
#include <stdio.h>

int display_database(hash_t *arr)
{
    printf("\n%-6s %-15s %-10s %-15s %-10s\n", "Index", "Word", "FileCount", "FileName", "WordCount");//allignement
    printf("---------------------------------------------------------------\n");

    for (int i = 0; i < 27; i++)
    {
        if (arr[i].link != NULL)
        {
            main_node *temp = arr[i].link;
            while (temp)
            {
                int first = 1; // to print index & word only once

                sub_node *temp_sub = temp->sub_link;
                while (temp_sub != NULL)
                {
                    if (first)
                    {
                        // print main node details first time
                        printf("%-6d %-15s %-10d %-15s %-10d\n",
                               i, temp->word, temp->file_count,
                               temp_sub->file_name, temp_sub->word_count);
                        first = 0;
                    }
                    else
                    {
                        // print only file details on new lines
                        printf("%-6s %-15s %-10s %-15s %-10d\n",
                               "", "", "", temp_sub->file_name, temp_sub->word_count);
                    }

                    temp_sub = temp_sub->link;
                }

                temp = temp->main_link;
            }
        }
    }

    return SUCCESS;
}
