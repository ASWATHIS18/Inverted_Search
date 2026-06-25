#include "inverted_index.h"
int file_validation_n_file_list(file_node_t **f_head,char *argv[]){
    int i=1,empty;
    while(argv[i]!=NULL){
        empty=isFileempty(argv[i]);
        
        if(empty==FILE_NOT_PRESENT){
            printf("File %s is not available\n",argv[i]);
            printf("Hence we are not adding %s into the file linked list\n",argv[i]);
            i++;
            continue;
        }
        else if(empty==FAILURE){
            printf("The %s file is not .txt\n",argv[i]);
            printf("Hence we are not adding %s into the file linked list\n",argv[i]);
            i++;
            continue;
        }
        else if(empty==FILE_EMPTY){
            //print error
            printf("The file %s is empty\n",argv[i]);
            printf("Hence we are not adding %s into the file linked list\n",argv[i]);
            i++;
            continue;
        }
        else{
           int ret_val=create_list_of_files(f_head,argv[i]);
           if(ret_val==SUCCESS){
            //printf("Successfully inserted the file %s into the file linked list\n",argv[i]);

           }
           else if(ret_val== REPETITION){
            printf("File %s is repeated ,hence we are not adding the file into the file linked list\n",argv[i]);
           }
           else{
            printf("The %s is not added to the list\n",argv[i]);
            
           }
           i++;
        }


    }
    return SUCCESS;

}

int isFileempty(char *filename){
    //1.check the f1.txt is .txt file or not
    char *ext=strstr(filename,".txt");
    if(ext!=NULL){
        FILE *fptr=fopen(filename,"r");
        if(fptr==NULL){
            return FILE_NOT_PRESENT;
        }
        //validate if contents is there not 
        fseek(fptr,0,SEEK_END);
        if(ftell(fptr)==0){
            return FILE_EMPTY;
        }
        fclose(fptr);
       
    }
    else{
        return FAILURE;
    }
    return SUCCESS;
}
int check_duplicate(file_node_t **f_head,char *new_filename){
    if(*f_head==NULL){
        return SUCCESS;
    }
    else{
        file_node_t *temp=*f_head;
        while(temp!=NULL){
            if(strcmp(temp->filename,new_filename)==0){
                return REPETITION;

            }
            temp=temp->link;
        }
        return SUCCESS;
    }

}
//insert at last
int create_list_of_files(file_node_t **f_head,char *new_filename){
    //write the logic
    //if duplicate then print repeated
    //return FAILURE
    //return SUCCESS
    //for repeat retrun REPETATION
    //check for duplicates;
    int duplicate=check_duplicate(f_head,new_filename);
    if(duplicate==REPETITION){
        return REPETITION;
    }
    //1.create node
    file_node_t *new=malloc(sizeof(file_node_t));
    //validation
    if(new==NULL){
        return FAILURE;
    }
    //update
    strcpy(new->filename,new_filename);
    new->link=NULL;
    //if list is empty
    if(*f_head==NULL){
        *f_head=new;
        return SUCCESS;
    }
    file_node_t *temp=*f_head;
    while(temp->link!=NULL){
        temp=temp->link;
    }
    temp->link=new;
    
    return SUCCESS;
    
}