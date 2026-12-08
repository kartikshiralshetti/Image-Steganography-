/*
Name:karatik SHiralashetti
project name: steganography
start date: 23/10/2026
end date: 29/20/2026
decleration:image steganography sysytem using lsb encoding and decoding.
*/
#include <stdio.h>
#include "encode.h"
#include "types.h"
#include"decode.h"

OperationType check_operation_type(char *);

int main(int argc, char *argv[]) // .aout -e <source_file> <secret_data_file> <optional>
{
    if (argc < 2)
        {
            printf("Usage:\n");
            printf("Encode: ./a.out -e source.bmp secret.txt output.bmp\n");
            printf("Decode: ./a.out -d stego.bmp\n");
            return 1;
        }

    //check check_operation_type(argv[1]) is returning e_encode or not
    if(check_operation_type(argv[1])==e_encode)
    {
        if (argc != 5)
        {
            printf("Usage: ./a.out -e source.bmp secret.txt output.bmp\n");
            return 1;
        }
        // yes -> EncodeInfo encInfo;
        EncodeInfo encInfo={0};
        // check read_and_validate_encode_args(argv, &encInfo) is returning e_success or e_failure
        if(read_and_validate_encode_args(argv,&encInfo)==e_failure)
        {
            // failure -> print error msg and stop
            printf("Error argument validation failed\n");
            return 1;
        }
        else{
             // success -> print success msg
            printf("Argument validation successfully\n");
            // check do_encoding(&encInfo) is returning e_success or e_failure
            if(do_encoding(&encInfo)==e_failure)
            {
                // failure -> print error msg and stop
                printf("Error Encoding file\n");
                return 1;
            }
            else
            {
                // success -> print success msg and stop
                printf("Encoding is successfull\n");
                return 1;
                
            }
        }
        
    }
    //check check_operation_type(argv[1]) is returning e_decode or not
    else if(check_operation_type(argv[1])==e_decode)
    {
        if(argc!=3)
        {
            printf("Usage: ./a.out -d stego.bmp\n");
            return 1;
        }
        // yes -> DecodeInfo encInfo;
        DecodeInfo DecodeInfo={0};
        // check read_and_validate_decode_args(argv, &decInfo) is returning e_success or e_failure
        if(read_and_validate_Decode_args(argv,&DecodeInfo)==e_failure)
        {
            // failure -> print error msg and stop
            printf("Decode argument validation failed\n");
            return 1;
        }
        if(do_Decoding(&DecodeInfo)==e_failure)
        {
            // failure -> print error msg and stop
            printf("Decoding failed\n");
            return 1;
        }
        // success -> print success msg and stop
        printf("Decoding successfully\n");
    }
    else
    {
        printf("Unsupported operation\n");
        printf("Encode: ./a.out -e source.bmp secret.txt output.bmp\n");
        printf("Decode: ./a.out -d stego.bmp\n");
        return 1;
    }
    return 0;                                              
}

OperationType check_operation_type(char *symbol)
{
    //step 1 -> check symbol is -e or not
    if(strcmp(symbol,"-e")==0)
    {
        return e_encode;
    }
    //step 2 -> check symbol is -d or not
    else if(strcmp(symbol,"-d")==0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }

}
