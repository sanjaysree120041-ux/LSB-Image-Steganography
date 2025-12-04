/*
Author      :Sanjay S
Date        :14/11/25
Description :The Project LSB Image Steganography is a method of hiding secret data inside an image by changing the lsb of its pixels.
*/
#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
#include<string.h>

int main(int argc,char *argv[])
{
    if(argc<3 || argc>5)
    {
        printf(RED"Invalid Input : Pass correct arguments\n"RESET);
        printf(CYAN"./a.out -e beautiful.bmp secrect.txt --> for encoding\n"RESET);
        printf(CYAN"./a.out -d stego.bmp --> for decoding\n"RESET);
        return e_failure;
    }
    if(check_operation_type(argv)==e_encode)
    {
        printf(BLUE"\n⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝ENCODING⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝\n"RESET);
        printf(CYAN"You have choose encoding\n"RESET);
        EncodeInfo encInfo;
        if(read_and_validate_encode_args(argv,&encInfo) == e_success)
        {
            printf(GREEN"Read and Validate is successfull\n"RESET);
            if(do_encoding(&encInfo)==e_success)
            {
                printf(GREEN"Encoding is successfull\n"RESET);
            }
            else
            {
                printf(RED"Encoding is un-successfull\n"RESET);
                return e_failure;
            }
        }
        else
        {
            printf(RED"Read and Validate is un-successfull\n"RESET);
            return e_failure;
        }
    }
    else if(check_operation_type(argv)==e_decode)
    {
        printf(BLUE"\n⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝DECODING⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝⁝\n"RESET);
        printf(CYAN"You have choose decoding\n"RESET);
        DecodeInfo decInfo;
        if(read_and_validate_decode_args(argv,&decInfo) == e_success)
        {
            printf(GREEN"Read and Validate is successfull\n"RESET);
            if(do_decoding(&decInfo)==e_success)
            {
                printf(GREEN"Decoding is successfull\n"RESET);
            }
            else
            {
                printf(RED"Decoding is un-successfull\n"RESET);
                return e_failure;
            }
        }
    }
    else 
    {
        printf(RED"Invalid Input : Pass correct arguments\n"RESET);
        printf(CYAN"./a.out -e beautiful.bmp secrect.txt --> for encoding\n"RESET);
        printf(CYAN"./a.out -d stego.bmp --> for decoding\n"RESET);
        return e_failure;
    }
    return e_success;
    
}
OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1],"-e")==0)
        return e_encode;
    else if(strcmp(argv[1],"-d")==0)
        return e_decode;
    else
        return e_unsupported;
}
