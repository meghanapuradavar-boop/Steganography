/*Project Documentation

Project Title: Image Steganography using LSB Technique

Submitted By:
Name: Meghana Puradavar
Start Date:20/7/2026
End Date:26/7/2026

Objective:

The objective of this project is to securely hide a secret file inside a BMP image using the Least Significant 
Bit (LSB) technique and retrieve it later without affecting the visible quality of the image.

Description:

Image steganography is a technique of hiding confidential information inside an image. This project uses a 24-bit BMP 
image as the cover image. The Least Significant Bit of every image byte is modified to store the secret information.

The project supports two operations:

Encoding (-e): Hides a secret file inside a BMP image.
Decoding (-d): Extracts the hidden file from the stego image.

Features:

Supports 24-bit BMP images.
Encodes any type of file (.txt, .c, .sh, etc.).
Stores the secret file extension.
Stores the secret file size.
Recovers the original file successfully.
Uses LSB technique without noticeable image distortion.

Algorithm:

Encoding:
Read one character from the secret file.
Read 8 bytes from the BMP image.
Replace the LSB of each byte with one bit of the character.
Write the modified bytes to the output image.
Repeat until the complete file is hidden.

Decoding:
Read 8 bytes from the stego image.
Extract the LSB from each byte.
Combine 8 bits to form one character.
Repeat until the entire file is recovered. */


#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

OperationType check_operation_type(char *symbol);

int main(int argc, char *argv[])
{
    /* Check minimum number of arguments */
    if (argc < 3)
    {
        printf("ERROR: Insufficient arguments\n");
        printf("Usage:\n");
       
        return e_failure;
    }

    /* Identify operation type */
    OperationType op = check_operation_type(argv[1]);

    /* Perform Encoding */
    if (op == e_encode)
    {
        /* Check encoding arguments */
        if (argc < 4)
        {
            printf("ERROR: Insufficient arguments for encoding\n");
            return e_failure;
        }

        printf("INFO: User selected Encoding\n");

        /* Declare encoding structure */
        EncodeInfo encInfo;

        /* Validate encoding arguments */
        if (read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            printf("INFO: Read and Validate Successful\n");

            /* Start encoding */
            if (do_encoding(&encInfo) == e_success)
            {
                printf("INFO: Encoding completed successfully\n");
            }
            else
            {
                printf("ERROR: Encoding failed\n");
                return e_failure;
            }
        }
        else
        {
            printf("ERROR: Invalid command line arguments\n");
            return e_failure;
        }
    }

    /* Perform Decoding */
    else if (op == e_decode)
    {
        printf("INFO: User selected Decoding\n");

        /* Declare decoding structure */
        DecodeInfo decInfo;

        /* Validate decoding arguments */
        if (read_and_validate_decode_args(argv, &decInfo) == e_success)
        {
            printf("INFO: Read and Validate Successful\n");

            /* Start decoding */
            if (do_decoding(&decInfo) == e_success)
            {
                printf("INFO: Decoding completed successfully\n");
            }
            else
            {
                printf("ERROR: Decoding failed\n");
                return e_failure;
            }
        }
        else
        {
            printf("ERROR: Invalid command line arguments\n");
            return e_failure;
        }
    }

    /* Handle invalid operation */
    else
    {
        printf("ERROR: Unsupported Operation\n");
        return e_failure;
    }

    /* Exit successfully */
    return 0;
}

/* Check operation type from command line */
OperationType check_operation_type(char *symbol)
{
    /* Check for encoding option */
    if (strcmp(symbol, "-e") == 0)
    {
        return e_encode;
    }
    /* Check for decoding option */
    else if (strcmp(symbol, "-d") == 0)
    {
        return e_decode;
    }
    /* Invalid option */
    else
    {
        return e_unsupported;
    }
}