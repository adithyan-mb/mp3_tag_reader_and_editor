/* 
name:Adithyan mb
date:06/09/25
title: MP3 tag reader and editor

*/

 #include "common.h"
 #include <ctype.h>
#include<stdio.h>
#include<string.h>
int main(int argc, char *argv[])
{
       mp3 file;
 

       //check if user is asking for help
        if (argc==2 && !strcmp(argv[1],"--help"))
        {

            printf("\n================================================================\n");
                printf("                          Help menu  ");
                printf("\n================================================================\n");

                printf("---------- Tag ----------\n");
                printf("-t  <to modify TITLE>\n");
                printf("-A  <to modify ALBUM>\n");
                printf("-a  <to modify ARTIST>\n");
                printf("-y  <to modify YEAR>\n");
                printf("-c  <to modify COMPOSER>\n");
                printf("-m  <to modify COMMENT>\n");

                printf("--------------------------\n");

                printf("\nPLEASE CHOOSE ANY OF ONE : \n");
                printf("For view : ./a.out -v <source_file.mp3> \n");
                printf("For Editing : ./a.out -e <-TAG> <new_name> <source_file.mp3> \n");

                printf("\n================================================================\n");
                
        }

        //if you wants to view the tags
       else if( argc==3 && strcmp(argv[1],"-v")==0)     //check if operation is view  
          {
                  printf("\n VIEW MODE  \n");

                strcpy(file.file_name,argv[2]);       //coping file name to structure
               if( view_tag(&file) )                 // call view fucntion
                 {
                      return 1;
                 }

          }
        
          //if the user wants to edit the tags
         else if(argc==5 && strcmp(argv[1],"-e")==0)                   //check if operation is edit         
                  {
                  
                       
                        strcpy(file.file_name,argv[4]);        //coping file name to structure
                            if(!strcmp(argv[2],"-t")|| !strcmp(argv[2],"-a") || !strcmp(argv[2],"-A") || !strcmp(argv[2],"-m") || !strcmp(argv[2],"-y") || !strcmp(argv[2],"-c" ) || !strcmp(argv[2],"-g"))
                            {
                               if(!strcmp(argv[2],"-t"))
                                 strcpy( file.tag,"TIT2");

                                 else if(!strcmp(argv[2],"-A"))                // asssign value to file.tag based on the abbrevation provided through CLA
                                  strcpy( file.tag,"TALB");

                                  else if(!strcmp(argv[2],"-a"))
                                  strcpy( file.tag,"TPE1");

                                  else if(!strcmp(argv[2],"-y"))
                                  {
                                     int year_size=strlen(argv[3]);                                  

                                        if(year_size!=4)
                                         {
                                          printf("\n invalid year\n ");
                                          return 0;
                                        }


                                    for(int i=0;i<year_size;i++)
                                    {
                                        
                                        if(!isdigit(argv[3][i]))                       //checking if the given year  is a digit
                                        {
                                          printf("\n invalid year\n ");
                                          return 0;
                                        }

                                    }
                                      strcpy( file.tag,"TYER");
                                    
                                  } 
                                  
                                  else if(!strcmp(argv[2],"-m"))
                                  strcpy( file.tag,"COMM");

                                  else  if(!strcmp(argv[2],"-g"))
                                  strcpy( file.tag,"TCON");


                                 
                                  //The NEW TEXT TO ADD
                                  strcpy(file.new_text,argv[3]);

                                 //call edit function
                                  printf("\n EDIT MODE \n");
                                 
                                        
                                 if( edit_tag(&file) )
                                 {
                                     printf("\n------ Edit  Successfull ------\n");
                                 }



                               
                            }
                            else
                             printf("\n INVALID TAG TO EDIT\n");
                  }


                  else
                  
      // check for invalid CLA arguments 
     
        {
         printf("\n \nERROR: invalid arguments\n");
         printf("USAGE:\n To view please pass like: ./a.out -v mp3_file_name \n To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3_file_name \n To get help pass like: ./a.out --help \n \n");
          return 0;
        }
          
    
}