#ifndef DECODE_H
#define DECODE_H

#define RESET   "\033[0m"
#define RED     "\033[0;31m"
#define GREEN   "\033[0;32m"
#define BLUE    "\033[0;34m"
#define MAGENTA "\033[0;35m"
#define CYAN    "\033[0;36m"
#include "types.h" // Contains user defined types

/* 
 * Structure to store information required for
 * decoding secret file from source Image
 * Info about output and intermediate data is
 * also stored
 */

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4

typedef struct _DecodeInfo
{
    /* Output Image info */
    char *out_image_fname;
    FILE *fptr_out_image;
    uint bits_per_pixel;
    char image_data[MAX_IMAGE_BUF_SIZE];

    /* Secret File Info */
    char *secret_fname;
    FILE *fptr_secret;
    char extn_secret_file[MAX_FILE_SUFFIX];
    char secret_data[MAX_SECRET_BUF_SIZE];
    long size_secret_file;
    long size_secret_extn;

    /* Stego Image Info */
    char *stego_image_fname;
    FILE *fptr_stego_image;
    char magic[20];  //magic string
    char decode_magic[20];
    char file_extn[50];
}DecodeInfo;



/* Check whether the operation requested is decoding */
OperationType check_operation_type(char *argv[]);

/* Read and validate the command-line arguments for decoding */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the complete decoding process from stego image to secret file */
Status do_decoding(DecodeInfo *decInfo);

/* Open all required files needed for decoding (stego image and output file) */
Status open_files_decode(DecodeInfo *decInfo);

/* Decode and verify the magic string from the stego image */
Status decode_magic_string(DecodeInfo *decInfo);

/* Decode the secret file extension from the stego image */
Status decode_secret_file_extn(char *file_extn, DecodeInfo *decInfo);

/* Decode the size of the secret file */
Status decode_secret_file_size(long *file_size, DecodeInfo *decInfo);

/* Decode the actual secret file data from the stego image */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Extract a block of data from the image using LSB decoding */
Status decode_data_from_image(char *data, int size, DecodeInfo *decInfo);

/* Decode a single byte from the LSBs of the image buffer */
Status decode_byte_from_lsb(char *data, char *image_buffer);

/* Decode size using LSB extraction */
Status decode_size_from_lsb(long int *size, DecodeInfo *decInfo);


#endif
