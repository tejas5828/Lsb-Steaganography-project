/*
Documentation:

Name : Tejas Narade

Date : 15/12/2025.

Title : LSB Steganography

Description :  Steganography is the technique of hiding secret information inside a 
carrier file in such a way that the existence of the hidden data is not noticeable.
In this project, image steganography is implemented using the Least Significant 
Bit (LSB) technique to securely hide a secret text file inside a BMP image.

Encoding – Hides secret data inside an image

Decoding – Extracts the hidden data from the stego image

Features
 -Secure data hiding using LSB technique

 -Magic string based authentication

 -Supports text file hiding

 -No visible change in the image

 -Platform independent


Conclusion
This project demonstrates how steganography can be used to securely hide data within digital images. 
By using the LSB technique, secret information is embedded without affecting the visual quality of the image. 
The project provides hands-on experience with file handling, bitwise operations, and real-world security concepts.


Sample input : Name : TEJAS NARADE
               Location : KOLHAPUR

Sample output : Name : TEJAS NARADE
                Location : KOLHAPUR
*/
#include <stdio.h>
#include<string.h>
#include"decode.h"
#include "encode.h"
#include "types.h"
OperationType check_operation_type(char *);

int main(int argc, char *argv[])
{
    if(argc<2)
    {
    printf("INFO : please pass valid arguments..\n");
    printf("INFO : Encoding - minimum 4 arguments ,5th optional..\n");
    printf("INFO : Decoding - minimum 3 argumets, 4th optional\n");
    return 1;
    }

    if (argc>=4)
    {
        if(check_operation_type(argv[1])==e_encode)
        {
            printf("YOU CHOSED ENCODING\n");
            EncodeInfo enc_info;
            if(read_and_validate_encode_args(argc,argv,&enc_info)==e_success)
            {
                if(do_encoding(&enc_info)==e_failure)
                {
                    printf("ERROR: %s function\n","do encoding");
                }
            }
            else
            {
                printf("Encode arguments are in validate!!\n");
                return e_failure;
            } 
        }
    }
    else if(argc>=3 && check_operation_type(argv[1])==e_decode)
    {
        DecodeInfo dec_Info;
        printf("YOU CHOSED DECODING\n");
       
        if(read_and_validate_decode_args(argv,&dec_Info)==e_failure)
        {
            printf("Decode arguments are invalidate!!\n");
            return 1;
        }
        if(do_decoding(&dec_Info)==e_failure)
        {
            printf("Invalid operation!!\n");
            return 1;
        } 
    }
    else
    {
        printf("ERROR: OPERATION TYPE IS NOT ENCODING OR DECODING\n");
    }
    
    
    return e_success;
    // Step 1 : Check the argc >= 4 true - > step 2
    // Step 2 : Call the check_operation_type(argv[1]) == e_encode )) true - > step 3
    // Step 3 : Declare structure variable EncodeInfo enc_info
    // Step 4 : Call the read_and_validate_encode_args(argv,&enc_info)== e_success)
    //  true -> Step 5 , false - > terminate the program
    // Step 5 : Call the do_encoding (&encInfo);
}

OperationType check_operation_type(char *symbol)
{
    if(!strcmp(symbol,"-e"))
    {
        return e_encode;
    }
    else if(!strcmp(symbol,"-d"))
    {
       
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
    
    
    
    // Step 1 : Check whether the symbol is -e or not true - > return e_encode false -> Step 2
    // Step 2 : Check whether the symbol is -d or not true - > return e_decode false -> return e_unsupported
}
