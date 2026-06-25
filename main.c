#include<stdio.h>
#include "inverted_index.h"
int main(int argc,char *argv[])
{
    hash_t arr[27];//initialize hash table
    create_HT(arr,27);
    char search_word[25];
    //validation
    //1.check the CLA is passed or not
    if(argc<2){
        printf("Enter the valid number of arguments\n");
        printf("./a.out file1.txt file2.txt\n");
        return 0;
    }
    file_node_t *f_head=NULL;
    file_validation_n_file_list(&f_head,argv);
    //2.validate the files
    if(f_head==NULL){
        //print the error message
        printf("Try again.\n");
    }
    int option;
     while (1)
    { 
        printf("--------INVERTED SEARCH MENU--------");
        printf("\n1. Create database\n");
        printf("2. Display database\n");
        printf("3. Search a word\n");
        printf("4. Update database\n");
        printf("5. Save database to file\n");
        printf("6. Exit\n");
        printf("Enter option: ");
        scanf("%d", &option);

        switch (option)
        {
            case 1:
                int create = create_database(f_head, arr);
                if (create == FAILURE)
                    printf("Error creating database.\n");
                else
                    printf("Database created successfully!\n");
                break;

            case 2:
                int disp = display_database(arr);
                if (disp == FAILURE)
                    printf("Error displaying database.\n");
                break;

            case 3:
                printf("Enter the word to search: ");
                scanf("%s", search_word);
                int search = search_database(arr, search_word);
                if (search == FAILURE)
                    printf("Word not found in the database!!!!\n");
                break;

            case 4:
                int update = update_database(arr, &f_head);
                
                if (update == FAILURE)
                    printf("Failed to update the database.\n");
                break;

            case 5:
                save_database(arr);
                printf("Database saved successfully!\n");
                break;

            case 6:
                printf("Exiting...\n");
                return 0;

            default:
                printf("Invalid option! Try again.\n");
        }
    }

    return 0;
}