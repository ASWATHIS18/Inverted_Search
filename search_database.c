#include "inverted_index.h"
#include<ctype.h>
int search_database(hash_t *arr,char *search_word){
    //find the index
    int index=tolower(search_word[0])%97;
    if(index>25){
        index=26;
    }
    if(arr[index].link==NULL){
        return FAILURE;
    }
    else{
        main_node *temp=arr[index].link;
        while(temp!=NULL){
            if(!strcmp(temp->word,search_word)){
                //print the values
                printf("Word %s is present in %d files\n",temp->word,temp->file_count);
                //traverse for subnode
                sub_node *temp_sub=temp->sub_link;
                while(temp_sub!=NULL){
                    printf("In file %s %d times\n",temp_sub->file_name,temp_sub->word_count);
                    temp_sub=temp_sub->link;
                }
                return SUCCESS;
            }
            temp=temp->main_link;
        }
    }
    return FAILURE;

}