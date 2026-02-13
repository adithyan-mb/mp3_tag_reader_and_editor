
#include<stdlib.h>
#include<stdio.h>
#include "common.h"
#include <string.h>

int check_Id3(mp3 *file)
{
     // check audio file extension 
    int extn_pos=0;
    int size=strlen(file->file_name);
    for(int i=0;i<size;i++)
    {
         if(file->file_name[i]=='.')                 
            {
               extn_pos=i;
               break;
            }   
    }

    if(extn_pos==0 || strcmp(file->file_name+extn_pos,".mp3")!=0)
     {
            printf("\n INAVLID AUDIO FILE \n");
            return 0;
     }


     //open the audio file 
     file->fptr=fopen(file->file_name,"r");
     if(file->fptr==NULL)
     {
       printf("\n FILE COULD NOT BE OPENED  \n");
       return 0;
     }
    
     // checking for ID3 tag
    char id_buffer[3];
    fread(id_buffer,3,1,file->fptr);
    if(strcmp(id_buffer,"ID3")!=0)
     {
            printf("\n NOT a mp3 file \n");
            return 0;
       }  

     
    return 1;


}

int read_metadata(mp3 *file)
{ 
   //decalare needed variables and buffer
     char tag[5]={0};
     unsigned char tag_size[4];
     int size;
     int tag_count=0;

      printf("\n==========================================================\n");
      printf("                    MP3 Metadata Viewer     ");
      printf("\n==========================================================\n");
      printf("File Name   : %s\n",file->file_name);
      printf("ID3 Version : v2.3.0");
      printf("\n----------------------------------------------------------\n\n");
     while(tag_count<6)
     {       
             //read tag_name
             fread(tag,4,1,file->fptr);
             
              //read size of tag_data
              fread(tag_size,4,1,file->fptr);
                 //your konw that the binary is in big endian system, so you take the values from char array accordingly and reconsturct a normal binary value
                 // and assigend to variable size
               size= ((tag_size[0] & 0x7F) << 21) | ((tag_size[1] & 0x7F) << 14) |  ((tag_size[2] & 0x7F) << 7)  |   (tag_size[3] & 0x7F); //converting hex to decimal
               
               //skip 2 bytes of flag
               fseek(file->fptr,2,SEEK_CUR);
 
               //Dynamically allocate the tag_data buffer because you dont know how big the data will be .
                char * tag_data=calloc(1,size);
                //read tag_data
                fread(tag_data,size,1,file->fptr);

   // check if the read tag is one among the tags that we need
     if(strcmp(tag,"TPE1")==0 || strcmp(tag,"TIT2")==0 || strcmp(tag,"TALB")==0 || strcmp(tag,"TYER")==0 || strcmp(tag,"TCON")==0 || strcmp(tag,"COMM")==0 )
      {
              tag_count++;
                  
               if (strcmp(tag,"TPE1")==0 )
                printf("%-9s: ","ARTIST");
               else if( strcmp(tag,"TIT2")==0 )
                printf("%-9s: ","TITLE"); 
                 else if( strcmp(tag,"TALB")==0 )
                  printf("%-9s: ","ALBUM"); 
                   else if( strcmp(tag,"TYER")==0 )
                  printf("%-9s: ","YEAR"); 
                   else if( strcmp(tag,"TCON")==0 )
                  printf("%-9s: ","CONTENT"); 
                   else if( strcmp(tag,"COMM")==0 )
                  printf("%-9s: ","COMPOSER"); 
                  

             
              //   printf("Tag-size : %d\n",size);
               
      
                     for(int i=0;i<size;i++)
                     printf("%c",tag_data[i]);
       
                  printf("\n");
            
          
     }
     
      
     }
      printf("\n----------------------------------------------------------\n\n");
}

int view_tag( mp3 *file)
{
    
     //check file validity
     if(check_Id3(file))     
     //skip 10 byte of header
       fseek(file->fptr,10,SEEK_SET);

       else
            {
                   printf("\n EXITED \n");
                   return 0;
            }
     
       //print the tags
       read_metadata(file);


       return 1;


    
   



}