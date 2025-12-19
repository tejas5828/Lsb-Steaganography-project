#include<stdio.h>
#include "decode.h"
#include "types.h"
#include <string.h>
#include "common.h"

//open stego image
//skip bmp header
//decode magic string size
//decode magic string
//validate magic string
//decode extension size
//decode extension
//decode secret file size
//decode secret data
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    char *ext;

    ext = strstr(argv[2], ".bmp");
    if(ext != NULL)
    {
        decInfo->src_image_fname = argv[2];
    }
    else
    {
        printf("ERROR : In read and validate of arguments '.bmp'\n");
        return e_failure;
    }
    if (argv[3] != NULL)
    {
        //return _failure; 
        strcpy(decInfo->dest_file_fname,argv[3]);
    }
    else
    {
        strcpy(decInfo->dest_file_fname ,"decoted");
    }
    return e_success;
    
}

Status decode_magic_string_size(DecodeInfo *decInfo)
{
    char buff[32];
    fread(buff,1,32,decInfo->fptr_src_image);
    decInfo->magic_size = decode_size_from_lsb(buff);
   
    printf("Magic string size decode successfully %d\n",decInfo->magic_size);
    return e_success;

}
Status skip_bmp_header(FILE *fptr)
{

    fseek(fptr, 54,SEEK_SET);
    printf("54 bytes skips successfuly\n");
    return e_success;
}
Status decode_magic_string(DecodeInfo *decInfo)
{
   char magic_buff_final[32];
   char magic_stringg[decInfo->magic_size + 1];
   char input_magic_buff[20];

   printf("Enter magic string : ");
   scanf("%[^\n]",input_magic_buff);

   //int size=strlen(magic_buff_final);
   //char decoded;
   for (int i = 0; i < decInfo->magic_size; i++)
   {
      fread(magic_buff_final,1,8,decInfo->fptr_src_image);
      magic_stringg[i] = decode_byte_from_lsb(magic_buff_final);
      magic_stringg[decInfo->magic_size] = '\0'; 
   }
   

   if(strcmp(magic_stringg, input_magic_buff) !=0)
   {
    printf("ERRRO: In Magic string not matched\n");
    return e_failure;
   }
   else{
    printf("Magic string matched %s\n",magic_stringg);

   }
   return e_success;
}
 
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char buff_temp[32];
    fread(buff_temp, 1,32, decInfo->fptr_src_image);
    decInfo->size_dest_file_extn = decode_size_from_lsb(buff_temp);
    if(decInfo->size_dest_file_extn == 0)
    {
        printf("ERROR: decode secret file extn size\n");
        return e_failure;
    }
    printf("decode_secret_file_extn_size successful\n");
    return e_success;
}
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    if(decInfo->size_dest_file_extn <= 0)
    {
        printf("ERROR: In decode secret file extn\n");
        return e_failure;
    }

    char temp_buff[8];
    char extn_file[decInfo->size_dest_file_extn + 1];


    for(int i = 0; i < decInfo->size_dest_file_extn; i++)
    {
        fread(temp_buff,1,8,decInfo->fptr_src_image);
        extn_file[i] = decode_byte_from_lsb(temp_buff);
    }
    extn_file[decInfo->size_dest_file_extn] = '\0';

    printf("Decoded extension = %s\n", extn_file);
    printf("First char ASCII = %d\n", extn_file[0]);


    for(int i = 0; i < decInfo->size_dest_file_extn; i++)
    {
        printf("extn_file[%d] = %c (%d)\n",i, extn_file[i], extn_file[i]);
    }

    
    strcat(decInfo->dest_file_fname,extn_file);
    decInfo->fptr_dest_file = fopen(decInfo->dest_file_fname, "w");
    if(decInfo->fptr_dest_file == NULL)
    {
        printf("ERROR: In dest file is empty\n");
        return e_failure;
    }

    printf("Decoded file created : %s\n",decInfo->dest_file_fname);
    
    return e_success;

}
Status decode_secret_file_size(int* file_size, DecodeInfo *decInfo)
{
    char buff[32];
    fread(buff, 1, 32,decInfo->fptr_src_image);

    //call function decode_size_from_lsb size,buff
    *file_size = decode_size_from_lsb(buff);

    if(*file_size <= 0)
    {
        printf("ERROR : In decode secret file size\n");
        return e_failure;
    }
    
    return e_success;

}
Status decode_secret_file_data(int file_size,DecodeInfo *decInfo)
{
    char buff[8];  
    char data;  
    for(int i = 0 ; i < file_size;i++)
    {
        fread(buff,1 ,8,decInfo->fptr_src_image);
        data = decode_byte_from_lsb(buff);
        fputc(data,decInfo->fptr_dest_file);
    }
    //call function decode_size_from_lsb 
    return e_success;

}
char decode_byte_from_lsb(char *imageBuffer)
{
    char ch = 0;

    for (int i = 0; i < 8; i++)
    {
        ch = ch << 1;
        ch |= (imageBuffer[i] & 1);
    }
    return ch;

}
int decode_size_from_lsb(char *imageBuffer)
{
    int size = 0;

    for(int i = 0; i < 32; i++)
    {
        size = size << 1;
        size = size | (imageBuffer[i] & 1);
    }
    
    return size;

}
Status do_decoding(DecodeInfo *decInfo)
{
    decInfo->fptr_src_image =fopen(decInfo->src_image_fname,"r");
    if(decInfo->fptr_src_image == NULL)
    {
        printf("ERROR: In opening file / source file  is empty\n");
        return e_failure;
    }

    if(skip_bmp_header(decInfo->fptr_src_image) == e_failure)
    {
        printf("ERROR: In skip bmp header\n");
        return e_failure;
    }

    if(decode_magic_string_size(decInfo) == e_failure)
    {
        printf("ERROR: In decode magic string size\n");
        return e_failure;
    }
    if(decode_magic_string(decInfo) == e_failure)
    {
        printf("ERROR: In decode magic strig\n");
        return e_failure;
    }
    
    if(decode_secret_file_extn_size(decInfo) == e_failure)
    {
        printf("ERROR: In decode secret file extn size\n");
        return e_failure;
    }
    if(decode_secret_file_extn(decInfo) == e_failure)
    {
        printf("ERROR: In decode secret file extn\n");
        return e_failure;
    }
    
    int file_size;
    if(decode_secret_file_size(&file_size,decInfo) == e_failure)
    {
        printf("ERROR: in decode secret file size\n");
        return e_failure;
    }

    if(decode_secret_file_data(file_size,decInfo) == e_failure)
    {
        printf("ERROR: in decode secret file data\n");
        return e_failure;
    }

    fclose(decInfo->fptr_dest_file);
    fclose(decInfo->fptr_src_image);

    printf("Decoding completed Successfully\n");

    return e_success;
    
}