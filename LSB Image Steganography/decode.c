#include <stdio.h>
#include "decode.h"
#include "types.h"
#include<string.h>

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if(strstr(argv[2],".bmp") !=NULL)
    {
        printf(GREEN".bmp is present\n"RESET);
        decInfo ->stego_image_fname=argv[2]; 
    }
    else
    {
        printf(RED".bmp is not present\n"RESET);
        return e_failure;
    }

    if(strstr(argv[3],".txt") !=NULL)
    {
        printf(GREEN".txt is present\n"RESET);
        decInfo ->out_image_fname=argv[3]; 
    }
    else
    {
        printf(RED".txt is not present\n"RESET);
        return e_failure;
    }
    return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
    if(open_files_decode(decInfo)==e_success)
    {
        printf(GREEN"All the files are opened successfully\n"RESET);
    }
    else
    {
        printf(RED"Files are not opened\n"RESET);
        return e_failure;
    }

    if(decode_magic_string(decInfo)==e_success)
    {
        printf(GREEN"Magic string decoded successfully\n"RESET);
    }
    else
    {
        printf(RED"Magic string not decoded successfully\n"RESET);
        return e_failure;
    }
   
    if(decode_size_from_lsb(&decInfo->size_secret_extn, decInfo)==e_success)
    {
        printf(GREEN"Size extension successfully\n"RESET);
    }
    else
    {
        printf(RED"Size extension not successfully\n"RESET);
        return e_failure;
    }
    if(decode_secret_file_extn(decInfo->file_extn,decInfo)==e_success)
    {
        printf(GREEN"Secrect file decoded successfully\n"RESET);
    }
    else
    {
        printf(RED"Secrect file not decoded successfully\n"RESET);
        return e_failure;
    }
    if(decode_secret_file_size(&decInfo->size_secret_file, decInfo)==e_success)
    {
            printf(GREEN"Size of Secrect file successfully\n"RESET);
    }
    else
    {
        printf(RED"Size of Secrect file not successfully\n"RESET);
        return e_failure;
    }
    if(decode_secret_file_data(decInfo)==e_success)
    {
        printf(GREEN"Secrect file data is successfully Decoded\n"RESET);
    }
    else
    {
        printf(RED"Secrect file data is not successfully Decoded\n"RESET);
        return e_failure;
    }
    return e_success;
}

Status open_files_decode(DecodeInfo *decInfo)
{
    decInfo-> fptr_stego_image =fopen(decInfo->stego_image_fname,"r");
    if(decInfo->fptr_stego_image == NULL)
    {
        printf(RED"stego file is not present\n"RESET);
        return e_failure;
    }
    decInfo-> fptr_out_image =fopen(decInfo->out_image_fname,"w");
    if(decInfo->fptr_out_image == NULL)
    {
        printf(RED"Output file is not present\n"RESET);
        return e_failure;
    }
   return e_success;
}

Status decode_magic_string(DecodeInfo *decInfo)
{
    printf(MAGENTA"Enter magic String : "RESET);
    scanf(" %[^\n]",decInfo->magic);
    fseek(decInfo->fptr_stego_image,54,SEEK_SET);
    if(decode_data_from_image(decInfo->decode_magic, strlen(decInfo->magic), decInfo) == e_success)
    {
        if(strcmp(decInfo->decode_magic,decInfo->magic)==0)
        {
            return e_success;
        }
        else
        {
            return e_failure;
        }
    }
    return e_success;
}

Status decode_data_from_image(char *data,int size, DecodeInfo *decInfo)
{
    char data1[size+1];
    for(int i=0;i<size;i++)
    {
        fread(decInfo->image_data,8,1,decInfo->fptr_stego_image);
        decode_byte_from_lsb(&data1[i],decInfo->image_data);
    }
    data1[size] = '\0';
    strcpy(data, data1);
    return e_success;
}
Status decode_byte_from_lsb(char *data,char *image_buffer)
{
    char ch=0;
    for(int i=0;i<8;i++)
    {
        ch =ch | ((image_buffer[i] & 1) << i);
    }
    *data=ch;
    return e_success;
}
Status decode_size_from_lsb(long int *size, DecodeInfo *decInfo)
{
    char buffer[32];
    unsigned long int sz=0;
    fread(buffer, 32, 1, decInfo->fptr_stego_image);
    for(int i=0;i<32;i++)
    {
        sz =sz | ((buffer[i] & 1) << i);
    }
    *size=sz;
    return e_success;
}
Status decode_secret_file_extn(char *file_extn, DecodeInfo *decInfo)
{
    if(decode_data_from_image(decInfo->extn_secret_file, decInfo->size_secret_extn, decInfo)==e_success)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status decode_secret_file_size(long *file_size, DecodeInfo *decInfo)
{
    char buffer[32];
    long size = 0;
    fread(buffer, 32, 1, decInfo->fptr_stego_image);
    for (int i = 0; i < 32; i++)
    {
        size |= (buffer[i] & 1) << i;
    }
    *file_size = size;
    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[decInfo->size_secret_file];
    if(decode_data_from_image(buffer, decInfo->size_secret_file, decInfo) == e_success)
    {
       fwrite(buffer,decInfo->size_secret_file,1, decInfo->fptr_out_image);
       return e_success;
    }
    else
    {
        return e_failure;
    }
    return e_success;
}