
#include<stdio.h>

typedef struct mp3
{
    FILE *fptr; 
    char file_name[30]; 
    char tag[10];
    char new_text[30];
    
  

} mp3;

int view_tag( mp3 *file);
int check_Id3(mp3 *file);
int edit_tag( mp3 *file);
int check_Id3( struct mp3 *file);
int read_metadata(struct mp3 *file);
int view_tag();

typedef enum  
{
     t_failure,
     t_success

}status;