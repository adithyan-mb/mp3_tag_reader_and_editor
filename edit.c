
#include "common.h"
#include<stdlib.h>
#include<string.h>

char tag[5]={0};
unsigned char tag_size[4];
char tag_flag[2];
int size;
int tag_found=0;

int edit_tag( mp3 *file)
{
      
      if(check_Id3(file))
          fseek(file->fptr,0,SEEK_SET);
          else
            {
                   printf("\n EXITED \n");
                   return 0;
            }
      
       
        char *temp="output.mp3";
        FILE *newfileptr=fopen(temp,"wb");

     
        if(newfileptr==NULL)
        {
          printf(" temp file not created ");
        }
        

     // copied 10 bytes of header as it is 
     char *header=(char*)malloc(10);
     fread(header,10,1,file->fptr);
     fwrite(header,10,1,newfileptr);
     free(header);

    
        while(tag_found==0)
        {
             //read tag name
             fread(tag,4,1,file->fptr);
             //read tag_data size
              fread(tag_size,4,1,file->fptr);
               size= ((tag_size[0] & 0x7F) << 21) | ((tag_size[1] & 0x7F) << 14) |  ((tag_size[2] & 0x7F) << 7)  |   (tag_size[3] & 0x7F);
               //read tag_flags
               fread(tag_flag,2,1,file->fptr);
               //allocate dynamic memory for data 
                 char * tag_data=malloc(size);
                //read tag_data
                fread(tag_data,size,1,file->fptr);
               
               if(!strcmp(tag,file->tag))
               {    
                    tag_found=1;
                    int new_stringlength=strlen(file->new_text);

                    //copy tag to temp
                    fwrite(tag,4,1,newfileptr);

                  //   // convert size into big endian  and copy to temp
                   unsigned char new_size[4];
                      int s = new_stringlength;
                      new_size[0] = (s >> 21) & 0x7F;
                      new_size[1] = (s >> 14) & 0x7F;
                      new_size[2] = (s >> 7)  & 0x7F;
                      new_size[3] = s & 0x7F;

                      fwrite(new_size,4,1,newfileptr);


                    //copy flags  to temp
                      fwrite(tag_flag,2,1,newfileptr);

                      //write new text to temp
                    fwrite(file->new_text,new_stringlength,1,newfileptr);
                
                     
                   break;

                 }
                 //if the tag is not the one the user wants to edit, just copied it as it is 
              else
              {
                 fwrite(tag,4,1,newfileptr);
                  fwrite(tag_size,4,1,newfileptr);
                   fwrite(tag_flag,2,1,newfileptr);
                    fwrite(tag_data,size,1,newfileptr);



              }
               //release the dynamically allocated memory
              free(tag_data);
        }
           
        //copying all the remaining data
        char * buffer=calloc(1,3000);
          while(fread(buffer,3000,1,file->fptr)>0)
          {
                
               
                fwrite(buffer,3000,1,newfileptr);
                

          }
         //release the dynamically allocated memory
       free(buffer);
      
       fclose(newfileptr);
       fclose(file->fptr);
 //delete replace source with new file 
        remove(file->file_name);
        rename(temp,file->file_name);

  return 1;

}