#include <stdio.h>
#include "encode.h"
#include "types.h"
#include<string.h>
#include "common.h"
/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

uint get_file_size(FILE *fptr)
{
    

    // Find the size of secret file data
    fseek(fptr,0,SEEK_END); //fseek(fptr, 0, SEEK_END)
    uint size = ftell(fptr);
    rewind(fptr);
    return size;

    
    // Find the size of secret file data
    
    //return ftell(fptr)
}

/*
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */

Status read_and_validate_encode_args(int argc,char *argv[], EncodeInfo *encInfo)
{
    char *ext;
    
    ext = strstr(argv[2], ".bmp");
    if(ext != NULL)
    {
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        printf("ERROR: argv[2] .bmp file file is empty\n");
        return e_failure;
    }
    ext = strstr(argv[3], ".");
    if (ext != NULL)
    {

        encInfo->secret_fname = argv[3];
        strcpy(encInfo->extn_secret_file ,ext);
    }
    else{
        printf("ERROR: argv[3] .txt file is empty\n");
        return e_failure;
    }

    if (argc == 5)
    {
        ext = strstr(argv[4], ".bmp");
        if(ext != NULL)
        {
            encInfo->stego_image_fname = argv[4];
        }
        else{
            printf("ERROR: argv[4] .bmp file is  empty\n");
            return e_failure;
        }
    }
    else{
        encInfo->stego_image_fname = "stego.bmp";
    }
    return e_success;

}

Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

        return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

        return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

        return e_failure;
    }

    // No failure return e_success
    return e_success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    //image_capicity = get_image_size_for bmp
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
    
    
    int extn_size = strlen(encInfo->extn_secret_file);

    int res = (4*8 + (strlen(MAGIC_STRING)*8) + 4*8 + (strlen(encInfo->extn_secret_file) * 8) + 4*8 + (encInfo->size_secret_file) * 8);
    if( encInfo->image_capacity  > res)
    {
       return e_success;
    }
    else
    {
        printf("ERROR: In check capacity\n");
        return e_failure;
    }
    
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char buff[54];
    fseek(fptr_src_image, 0,SEEK_SET);
    
    if((fread(buff, 1, 54, fptr_src_image)) != 54)
    {
        printf("ERROR: In reading bmp header operation\n");
        return e_failure;
    }
    if((fwrite(buff, 1, 54, fptr_dest_image)) != 54)
    {
        printf("ERROR: In writing bmp header operation\n");
        return e_failure;
    }
    return e_success;
    //declare a buff of 54 byte
    // use fseek(src_file, , SEEK_SET) getting 18th offset as width
    //read 54 byte from src_file
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    char buff[8];
    int len = strlen(magic_string);
    for(int i = 0; i < len; i++)
    {
        fread(buff, 1, 8,encInfo->fptr_src_image);
        encode_byte_to_lsb(magic_string[i],buff);
        fwrite(buff, 1 , 8, encInfo->fptr_stego_image);
    }
    return e_success;
    
    
}
Status encode_magic_string_size(int size, EncodeInfo *encInfo)
{
    char buff[32];
    if (fread(buff, 1, 32, encInfo->fptr_src_image) != 32)
    {
        printf("ERROR: In reading magic string size\n");
        return e_failure;
    }
    encode_size_to_lsb(size,buff);
    if(fwrite(buff, 1, 32, encInfo->fptr_stego_image) != 32)
    {
        printf("ERROR: In writing magic string size\n");
        return e_failure;
    }
    return e_success;
}
Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    char buff[32];
    if((fread(buff, 1,32, encInfo->fptr_src_image)) != 32)
    {
        printf("ERROR: In reading secret file extn size\n");
        return e_failure;
    }
    encode_size_to_lsb(size,buff);

    if((fwrite(buff, 1,32, encInfo->fptr_stego_image)) != 32)
    {
        printf("ERROR: In writing secret file extn size\n");
        return e_failure;
    }
    return e_success;   
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    char buff[8];
    int size = strlen(file_extn);
    for(int i = 0; i < size; i++)
    {
        fread(buff, 1 , 8, encInfo->fptr_src_image);
        encode_byte_to_lsb(file_extn[i],buff);
        fwrite(buff, 1,8, encInfo->fptr_stego_image);
    } 
    return e_success;
    
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char buff[32];
    if ((fread(buff, 1 , 32, encInfo->fptr_src_image)) != 32)
    {
        printf("ERROR: In reading secret file size\n");
        return e_failure;
    }
    encode_size_to_lsb(file_size, buff);
    if ((fwrite(buff, 1, 32, encInfo->fptr_stego_image)) != 32)
    {
        printf("ERROR: In writing secret file size\n");
        return e_failure;
    }
    return e_success;

}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char buff[8];
    int ch;

    for(int i = 0; i < encInfo->size_secret_file; i++)
    {
        ch = fgetc(encInfo->fptr_secret);
        if(ch == EOF)
        {
            printf("ERROR: In getting secret file data\n");
            return e_failure;
        }
        fread(buff, 1, 8, encInfo->fptr_src_image);

    
        if(encode_byte_to_lsb((char)ch, buff)== e_failure)
        {
            printf("ERROR: In encode byte to lsb\n");
            return e_failure;
        }     
        fwrite(buff, 1, 8, encInfo->fptr_stego_image);
    }

    //creat buf for 8 bit
    //run loop upto size secret fie
    //fread from src image
    //encode byte to lsb
    // seret file data
    return e_success;  
}

Status copy_remaining_img_data(FILE *fptr_dest, FILE *fptr_src)
{
    int ch;
    while((ch = fgetc(fptr_src)) != EOF)
    {
        fputc(ch, fptr_dest);
    }

    return e_success;
}
 
Status encode_byte_to_lsb(char data, char *image_buffer)       // when we have to perform single character then thsi function will be called
{
    //int len = strlen();
    int mask = 1;
    for(int i = 0; i < 8; i++)
    {
        image_buffer[7 - i] = image_buffer[7 - i] & (~1);
        image_buffer[7 - i] = image_buffer[7 - i] | ((data >> i) & 1);
        
    }
    return e_success;

}

Status encode_size_to_lsb(int size, char *imageBuffer)      // when we have extension size then this will be called
{ 
    int mask = 1;
    for(int i = 31; i >= 0; i--)
    {
        // to get the bit at msb pos
        int bit = ((size >> i) & mask);

        // to clear lsb bit 

        imageBuffer[31 -i] = imageBuffer[31 - i] & (~mask);

        // to set the lsb bit
        if(bit != 0)
        {
            imageBuffer[31-i] = imageBuffer[31- i] | bit;
        }
        
    }
    return e_success;
    

    // run a loop for(int i = 31 to 0)
    // get the bit from the 31 position msb size 
    // clear that bit at lsb of buff[0] // means the lsb of that got bit we hav to perform 
    // move the got bit to lsb 
    //set the got value and buff[0] means make that bit 1
    // return e_success
    // in else failure condition
    
}

Status do_encoding(EncodeInfo *encInfo)
{
    
     // call open_file function == e_failure 
    if (open_files(encInfo) == e_failure)
    {
        printf("ERROR: In opening file\n");
      return e_failure;        // return e_failure
    }
    if (check_capacity(encInfo) == e_failure)
    {
        printf("ERROR: In check capacity\n");
        return e_failure;
    }
    
    if((copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image)) == e_failure)
    {
        printf("ERROR : In copy bmp header\n");
        return e_failure;
    } 
   
    if((encode_magic_string_size(strlen(MAGIC_STRING) , encInfo)) == e_failure)
    {
        printf("ERROR : In encode magic string size\n");
        return e_failure;
    }
     if((encode_magic_string(MAGIC_STRING,encInfo)) == e_failure)
    {
        printf("ERROR : In encode magic string\n");
        return e_failure;
    }
    if((encode_secret_file_extn_size(strlen(encInfo->extn_secret_file),encInfo)) == e_failure)    // need to ask for passing size strlen is not hetting thats why hardcode 
    {
        printf("ERROR : In encode secret file extn size\n");
        return e_failure;
    }
    if((encode_secret_file_extn(encInfo->extn_secret_file,encInfo)) == e_failure)
    {
        printf("ERROR : In encode secret file extn\n");
        return e_failure;
    }
    if((encode_secret_file_size(encInfo->size_secret_file,encInfo)) == e_failure)         // need to ask for passing size strlen is not hetting thats why hardcode 
    {
        printf("ERROR : In encode secret file size\n");
        return e_failure;
    }
    
    if((encode_secret_file_data(encInfo)) == e_failure)
    {
        printf("ERROR : In encode secret file data\n");
        return e_failure;
    }
    if((copy_remaining_img_data(encInfo->fptr_stego_image,encInfo->fptr_src_image)) == e_failure)
    {
        printf("ERROR : In copy remaining img data\n");
        return e_failure;
    }
    
  return e_success;  
}
