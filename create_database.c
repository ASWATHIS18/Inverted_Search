//create database for each file
/*1.open a file in r
  2.for each word create a database
     ->create one main node and one sub node
        main node-4 parts word,filecount,subnode link,main node link
        sub node-3 parts word count,filename,subnode link
  3. main node link is mapped in hash table
     index-initialize upto 0-26 cause alpahetical order
     link-NULL;
     //find the index 0-25 ato z or A to Z
     'h'%97 or 'h'-'a'
     104%97=7   104-97=7
4.if the word is already present 
check the file names both are equal are not
if equal->increment the word count
both are different ->create subnode 

*/
#include "inverted_index.h"
#include<ctype.h>
int create_database(file_node_t *f_head,hash_t *arr){
    while(f_head){
        read_datafile(f_head->filename,arr);
        f_head=f_head->link;
    }
    return SUCCESS;

}
int read_datafile(char *filename,hash_t *arr){
    //open the file in read mode
    FILE *fptr=fopen(filename,"r");
    //do validation
    if (fptr == NULL)
    {
        printf("Error: Cannot open file %s\n", filename);
        return FAILURE;
    }
    //read word by word
    char word[25];
    while(fscanf(fptr,"%s",word)!=EOF){
        //i)find the index;
        int index=tolower(word[0])%97;
        if(arr[index].link==NULL){
           main_node *main=create_main_node(word,filename);//collect address of main node
           sub_node *sub=create_sub_node(filename);
          
            //update the sub node address to main node sub link part
            main->sub_link=sub;
            //update the main node link in hash table
            arr[index].link=main;

        }
        else{
            main_node *m_temp=arr[index].link;
            main_node *prev=NULL;
            int word_found=0;
            
            while(m_temp!=NULL){
                
                //words are repeated
                if(strcmp(m_temp->word,word)==0){
                    //check the file names
                    word_found=1;
                    sub_node *s_temp=m_temp->sub_link;
                    sub_node *s_prev=NULL;
                    int file_found=0;
                    while(s_temp!=NULL){
                        if(strcmp(s_temp->file_name,filename)==0){
                            s_temp->word_count++;
                            file_found=1;
                            break;
                        }
                        s_prev=s_temp;
                        s_temp=s_temp->link;
                    }
                    if(file_found==0){
                        sub_node* sub=create_sub_node(filename);
                        if(s_prev!=NULL){
                            s_prev->link=sub;
                        }
                        else{
                            m_temp->sub_link=sub;
                        }
                        m_temp->file_count++;
                           
                    }
                    break;
                }
                
                prev=m_temp;
                m_temp=m_temp->main_link;

            }
            if(word_found==0){
                main_node *main = create_main_node(word, filename);
                sub_node *sub = create_sub_node(filename);
                main->sub_link = sub;
                if (prev != NULL)
                    prev->main_link = main;
                else
                    arr[index].link = main;

            }
            
            }

           
        }
        fclose(fptr);
        return SUCCESS;
    }
main_node *create_main_node(char *word,char *filename){
        main_node *new=malloc(sizeof(main_node));
        //validate
        if(new==NULL){
            return NULL;
        }
        //update the contents of main node
        new->file_count=1;
        strcpy(new->word,word);
        new->sub_link=NULL;
        new->main_link=NULL;
        return new;
}
 sub_node *create_sub_node(char *filename){
      //create a sub node
      sub_node *sub=malloc(sizeof(sub_node));
      if(sub==NULL){
        return NULL;
            }
       //update the contents of sub node
        sub->word_count=1;
        strcpy(sub->file_name,filename);
        sub->link=NULL;
        return sub;


 }
 