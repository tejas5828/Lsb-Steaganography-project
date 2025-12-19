#ifndef DECODE_H
#define DECODE_H
#include <stdio.h>

#include "types.h" // Contains user defined types

/*
 * Structure to store information required for
 * encoding secret file to source Image
 * Info about output and intermediate data is
 * also stored
 */

typedef struct _DecodeInfo
{
    /* OUTPUT File Info */
    char *src_image_fname;       // To store the src image name
    FILE *fptr_src_image;        // To store the address of src file
    //long size_secret_file;    // To store the size of the secret data

    
    char dest_file_fname[20]; //to strore the destination file name
    FILE* fptr_dest_file;  // storing the address of destination file

    // to storing the output file info
    int size_dest_file_extn; // to store destination file extension 
    long file_size_dest;      // storing the size of destination file
    
    
    // storing the size of magic string
    int magic_size;

} DecodeInfo;

/* Decoding function prototype */

/* Read and validate Decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the encoding */
Status do_decoding(DecodeInfo *decInfo);

/* Copy bmp image header */
Status skip_bmp_header(FILE*);

/* Store Magic String */
Status decode_magic_string(DecodeInfo *decInfo);

Status decode_magic_string_size(DecodeInfo *decInfo);             // to store the int size take another variable in structure member

/*decode extension size*/
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* decode secret file extenstion */
Status decode_secret_file_extn(DecodeInfo *decInfo);   // declare the file_extn variable and take it as local variavle in functioin


/* decode secret file size */
Status decode_secret_file_size(int* file_size, DecodeInfo *decInfo);       
/* decode secret file data*/
Status decode_secret_file_data(int file_size,DecodeInfo *decInfo);

/* decode a byte from LSB of image data array */
char decode_byte_from_lsb(char *image_buffer);

// decode a size from lsb
int decode_size_from_lsb(char *image_buffer);


#endif
