#include<stdio.h>
#include<string.h>
#include"common.h"
#include"decode.h"
#include"types.h"
//read and validate decodeing arguments
Status read_and_validate_Decode_args(char *argv[], DecodeInfo *decInfo)
{
    if(argv[2]==NULL)
    {
        return e_failure;
    }
    //chack the argument 2 is having .bmp file or not
    if(strstr(argv[2],".bmp")==0)
    {
        return e_failure;
    }
    //store the  stego image file
    strcpy(decInfo->stego_image_fname,argv[2]);
    //store the output file 
    strcpy(decInfo->output_fname,"output.txt");
    return e_success;
}
/* Get File pointers for i/p and o/p files */
Status open_decode_files(DecodeInfo *decInfo)
{
    //open the file stego image in readbinary mode
    decInfo->fptr_stego_image=fopen(decInfo->stego_image_fname,"rb");
    //check stego image file is null or not 
    if(decInfo->fptr_stego_image==NULL)
    {
        perror("Error opening stego image\n");
        return e_failure;
    }
    //open output file in writingbinary mode
    decInfo->fptr_output=fopen(decInfo->output_fname,"wb");
    //check output file is null or not
    if(decInfo->fptr_output==NULL)
    {
        //print error
        perror("Error opening output file");
        fclose(decInfo->fptr_stego_image);
        decInfo->fptr_stego_image = NULL;
        return e_failure;
    }
    return e_success;
}

/* Store Magic String */
Status Decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    
    char buffer[8];
    char decode_char;
    for(int i=0;i<strlen(magic_string);i++)
    {
        //step 1 -> read 8 bytes from stego image file
        if (fread(buffer, 1, 8, decInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }
        //step 2 -> call decode_byte_to_lsb(magic_string[i], buffer)
        if(Decode_byte_to_lsb(buffer,&decode_char)!=e_success)
        {
            return e_failure;
        }
        //step 3 -> compare extracted character
        if (decode_char!=magic_string[i])
        {
            return e_failure;
        }
    }
    return e_success;
}

/*Decode extension size*/
Status Decode_secret_file_extn_size(int size, DecodeInfo *decInfo)
{
    char buffer[32];
    //step 1 -> read 32 bytes from stego image file
    if(fread(buffer,1,32,decInfo->fptr_stego_image)!=32)
    {
        return e_failure;
    }
    //call decode size to lsb 
    if(Decode_size_to_lsb(&size,buffer)!=e_success)
    {
        return e_failure;
    }
    decInfo->extn_size=size;
    return e_success;
}

/* Decode secret file extenstion */
Status Decode_secret_file_extn( DecodeInfo *decInfo)
{
    char buffer[8];
    char decode_char;
    for(int i=0;i<decInfo->extn_size;i++)
    {
        //step 1 -> read 8 bytes from stego image file
        if(fread(buffer,1,8,decInfo->fptr_stego_image)!=8)
        {
            return e_failure;
        }
        //call the decode byte to lsb 
        if(Decode_byte_to_lsb(buffer,&decode_char)!=e_success)
        {
            return e_failure;
        }
        decInfo->extn_secret_file[i]=decode_char;
    }
    decInfo->extn_secret_file[decInfo->extn_size]='\0';
    return e_success;

}

/* Decode secret file size */
Status Decode_secret_file_size(long file_size, DecodeInfo *decInfo)
{
    char buffer[32];
    int size = 0;
    //read the 32 bit byte from stego.bmp
    if (fread(buffer, 1, 32, decInfo->fptr_stego_image) != 32)
    {
        return e_failure;
    }
    //call decode file size to lsb
    if (Decode_size_to_lsb(&size, buffer) != e_success)
    {
        return e_failure;
    }
    //store the decode size
    file_size = size;
    decInfo->size_secret_file = size;

    return e_success;
}

/* Decode secret file data*/
Status Decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[8];
    char decode_char;
    //read and decode each character
    for(long i=0;i<decInfo->size_secret_file;i++)
    {
        //read the 8 image byte
        if (fread(buffer, 1, 8,decInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }
        //call decode byte to lsb 
        if (Decode_byte_to_lsb(buffer, &decode_char) != e_success)
        {
            return e_failure;
        }   
        if(fwrite(&decode_char,1,1,decInfo->fptr_output)!=1)
        {
            return e_failure;
        }
    }
    return e_success;

}

/* Decode a byte into LSB of image data array */
Status Decode_byte_to_lsb(char *image_buffer, char *decode_char)
{
    unsigned char ch=0;
    for(int i=0;i<8;i++)
    {
        unsigned char bit=image_buffer[i]&1;
        ch |= (unsigned char)(bit<<i);
    }
    *decode_char=(char)ch;
    return e_success;
}

// decode a size to lsb
Status Decode_size_to_lsb(int *size, char *imageBuffer)
{
    unsigned int value=0;
    for (int i = 0; i < 32; i++)
    {
        unsigned int bit = imageBuffer[i] & 1u;
        value |=(bit<<i);
    }
    *size=(int)value;
    return e_success;
}

/* Perform the Decoding */
Status do_Decoding(DecodeInfo *decInfo)
{
    //check open_files(decInfo) is returning e_success or not
    if(open_decode_files(decInfo)!=e_success)
    {
        printf("Error: failed to open the file\n");
        return e_failure;
    }
    //skip the 54 bits
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);
    //call encode_magic_string(MAGIC_STRING, encInfo)
    if(Decode_magic_string(MAGIC_STRING,decInfo)!=e_success)
    {
        printf("Error: magic string varification failed\n");
        goto cleanup;
    }
    //call decode secret file extn size
    if(Decode_secret_file_extn_size(0,decInfo)!=e_success)
    {
        printf("Error: failed to decode exten size\n");
        goto cleanup;
    }
    //call Decode_secret_file_extn
    if(Decode_secret_file_extn(decInfo)!=e_success)
    {
        printf("Error: failed to decode exten\n");
        goto cleanup;
    }
    //call Decode_secret_file_size
    if(Decode_secret_file_size(0,decInfo)!=e_success)
    {
        printf("Error: failed to decode file size\n");
        goto cleanup;
    }
    //call Decode_secret_file_data
    if(Decode_secret_file_data(decInfo)!=e_success)
    {
        printf("Error: failed to decode file data\n");
        goto cleanup;
    }
    printf("Decoding complited successfully\n");
    //close fptr_stego_image
    fclose(decInfo->fptr_stego_image);
    //close fptr_output
    fclose(decInfo->fptr_output);
    return e_success;
cleanup:
    //check stego image file is null or not 
    if(decInfo->fptr_stego_image!=NULL)
    {
        // close the stego image file 
        fclose(decInfo->fptr_stego_image);
        // Initialize the stego image file pointer to NULL
        decInfo->fptr_stego_image=NULL;
    }
    if(decInfo->fptr_output!=NULL)
    {
        // close the output file 
        fclose(decInfo->fptr_output);
        // Initialize the output file pointer to NULL
        decInfo->fptr_output=NULL;
    }
    return e_failure;

}