#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "common.h"
#include "types.h"

/* Read and validate command line arguments */

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    char *ptr;

    /* Validate stego image */

    ptr = strstr(argv[2], ".bmp");

    if (ptr != NULL && strcmp(ptr, ".bmp") == 0)
    {
        decInfo->stego_image_fname = argv[2];
    }
    else
    {
        printf("ERROR: Invalid Stego Image\n");
        return e_failure;
    }

    /* Output file */

    if (argv[3] != NULL)
    {
        decInfo->output_fname = argv[3];
    }
    else
    {
        decInfo->output_fname = "decoded";
    }

    return e_success;
}

Status open_decode_files(DecodeInfo *decInfo)
{
    /* Open Stego Image */

    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");

    if (decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);

        return e_failure;
    }

    /* Output file will be opened later after decoding
       the secret file extension */

    return e_success;
}
Status decode_byte_from_lsb(char *data, char *image_buffer)
{
    *data = 0;

    for (int i = 0; i < 8; i++)
    {
        *data = *data << 1;
        *data = *data | (image_buffer[i] & 1);
    }

    return e_success;
}
Status decode_size_from_lsb(int *size, char *imageBuffer)
{
    *size = 0;

    for (int i = 0; i < 32; i++)
    {
        *size = *size << 1;
        *size = *size | (imageBuffer[i] & 1);
    }

    return e_success;
}
Status decode_magic_string(DecodeInfo *decInfo)
{
    char image_buffer[8];
    char magic_str[strlen(MAGIC_STRING) + 1];

    for (int i = 0; i < strlen(MAGIC_STRING); i++)
    {
        /* Read 8 bytes from stego image */
        if (fread(image_buffer, 8, 1, decInfo->fptr_stego_image) != 1)
        {
            return e_failure;
        }

        /* Decode one character */
        decode_byte_from_lsb(&magic_str[i], image_buffer);
    }

    /* Null terminate the decoded string */
    magic_str[strlen(MAGIC_STRING)] = '\0';

    /* Compare with original magic string */
    if (strcmp(magic_str, MAGIC_STRING) == 0)
    {
        return e_success;
    }

    return e_failure;
}
Status decode_secret_file_extn_size(int *size, DecodeInfo *decInfo)
{
    char image_buffer[32];

    /* Read 32 bytes from stego image */
    fread(image_buffer, 32, 1, decInfo->fptr_stego_image);

    /* Decode extension size */
    decode_size_from_lsb(size, image_buffer);

    return e_success;
}
Status decode_secret_file_extn(char *file_extn, int size, DecodeInfo *decInfo)
{
    char image_buffer[8];

    for (int i = 0; i < size; i++)
    {
        fread(image_buffer, 8, 1, decInfo->fptr_stego_image);

        decode_byte_from_lsb(&file_extn[i], image_buffer);
    }

    file_extn[size] = '\0';

    strcpy(decInfo->extn_secret_file, file_extn);

    return e_success;
}
Status decode_secret_file_size(long *file_size, DecodeInfo *decInfo)
{
    char image_buffer[32];
    int size;

    fread(image_buffer, 32, 1, decInfo->fptr_stego_image);

    decode_size_from_lsb(&size, image_buffer);

    *file_size = size;
    decInfo->size_secret_file = size;

    return e_success;
}
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char image_buffer[8];
    char ch;

    for(int i = 0; i < decInfo->size_secret_file; i++)
    {
        /* Read 8 bytes from stego image */
        fread(image_buffer, 8, 1, decInfo->fptr_stego_image);

        /* Decode one character */
        decode_byte_from_lsb(&ch, image_buffer);

        /* Write decoded character into output file */
        fputc(ch, decInfo->fptr_output);
    }

    return e_success;
}
Status do_decoding(DecodeInfo *decInfo)
{
    int extn_size;
    char extn_secret_file[50];
    long file_size;
    char filename[50];

    /* Step 1 : Open Stego Image */

    if (open_decode_files(decInfo) == e_success)
    {
        printf("INFO: Files opened successfully\n");
    }
    else
    {
        printf("ERROR: Unable to open files\n");
        return e_failure;
    }

    /* Step 2 : Skip BMP Header */

    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);

    /* Step 3 : Decode Magic String */

    if (decode_magic_string(decInfo) == e_success)
    {
        printf("INFO: Magic String Decoded Successfully\n");
    }
    else
    {
        printf("ERROR: Magic String Not Matched\n");
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    /* Step 4 : Decode Extension Size */

    if (decode_secret_file_extn_size(&extn_size, decInfo) == e_success)
    {
        printf("INFO: Extension Size Decoded Successfully\n");
    }
    else
    {
        printf("ERROR: Extension Size Decoding Failed\n");
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    /* Step 5 : Decode Extension */

    if (decode_secret_file_extn(extn_secret_file, extn_size, decInfo) == e_success)
    {
        printf("INFO: Extension Decoded Successfully\n");
    }
    else
    {
        printf("ERROR: Extension Decoding Failed\n");
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    /* Step 6 : Create Output File Name */

    strcpy(filename, decInfo->output_fname);
    strcat(filename, decInfo->extn_secret_file);

    decInfo->fptr_output = fopen(filename, "w");

    if (decInfo->fptr_output == NULL)
    {
        perror("fopen");
        printf("ERROR: Unable to create output file\n");
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    /* Step 7 : Decode Secret File Size */

    if (decode_secret_file_size(&file_size, decInfo) == e_success)
    {
        printf("INFO: Secret File Size Decoded Successfully\n");
    }
    else
    {
        printf("ERROR: Secret File Size Decoding Failed\n");
        fclose(decInfo->fptr_output);
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    /* Step 8 : Decode Secret File Data */

    if (decode_secret_file_data(decInfo) == e_success)
    {
        printf("INFO: Secret File Data Decoded Successfully\n");
    }
    else
    {
        printf("ERROR: Secret File Data Decoding Failed\n");
        fclose(decInfo->fptr_output);
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    fclose(decInfo->fptr_output);
    fclose(decInfo->fptr_stego_image);

    return e_success;
}