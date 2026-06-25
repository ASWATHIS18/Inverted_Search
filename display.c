//to display the linked list to check
#include "inverted_index.h"
void display_list(file_node_t *f_head)
{
	if (f_head == NULL)
	{
		printf("INFO : List is empty\n");
	}
    else
    {
	    while (f_head)		
	    {
		    printf("%s -> ", f_head -> filename);
		    f_head = f_head -> link;
	    }

	    printf("NULL\n");
    }
}
