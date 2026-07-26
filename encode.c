#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"


Status read_and_validate_encode_args(int argc,OperationType* operation_info,EncodeInfo* encode_info,char *argv[])
{
    
    if(argc<4||argc>5)
    {
        printf("ERROR:Invalid inputs from the user \n");
        return e_failure;
    }
    
    if(strstr(argv[2],".bmp")!=NULL && strstr(argv[3],".txt")!=NULL)
    {
    
        encode_info->src_image_fname=argv[2];  
        encode_info->secret_fname=argv[3];
    
        if(argc==5)
        {
            if(argv[4]!=NULL)
            {
                encode_info->stego_image_fname=argv[4];
            }
        }
   
        else
        {
            encode_info->stego_image_fname="stego_img.bmp";
        }
        return e_success;
    }
    else
    {
        return e_failure;
    }
}


uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    
    fseek(fptr_image, 18, SEEK_SET);

    
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

   
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    
    return width * height * 3;
}


Status open_files(EncodeInfo *encInfo)
{
    
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
    
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");
    
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    
    return e_success;
}



uint get_file_size(FILE* fptr_secrt)
{
    fseek(fptr_secrt,0,SEEK_END);
    uint size=ftell(fptr_secrt);
    rewind(fptr_secrt);
    return size;

}



Status check_capacity(EncodeInfo *encInfo)
{

    int required_size =
        (
        strlen(MAGIC_STRING) +
        sizeof(int) +
        strlen(encInfo->extn_secret_file) +
        sizeof(long) +
        encInfo->size_secret_file
        ) * 8;
    if((encInfo->image_capacity)>required_size)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}



Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char header[54];

    rewind(fptr_src_image);
    rewind(fptr_dest_image);

    fread(header, 54, 1, fptr_src_image);
    fwrite(header, 54, 1, fptr_dest_image);

    return e_success;
}



Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i = 0; i < 8; i++)
    {
        image_buffer[i] = (image_buffer[i] & 0xFE) | ((data >> (7 - i)) & 1);
    }
    return e_success;
}




Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char image_buffer[MAX_IMAGE_BUF_SIZE];  

    for(int i = 0; i < size; i++)
    {
        
        fread(image_buffer, MAX_IMAGE_BUF_SIZE, 1, fptr_src_image);

        
        encode_byte_to_lsb(data[i], image_buffer);

        
        fwrite(image_buffer, MAX_IMAGE_BUF_SIZE, 1, fptr_stego_image);
    }
    return e_success;
}



Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    if(encode_data_to_image((char*)magic_string, strlen(magic_string),
        encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }
    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    if(encode_data_to_image((char*)file_extn, strlen(file_extn),
        encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }
    return e_success;
}


Status encode_secret_file_size(uint file_size, EncodeInfo *encInfo)
{
    if(encode_data_to_image((char*)&file_size, sizeof(uint),
        encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }
    return e_success;
}


Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char buffer[MAX_SECRET_BUF_SIZE]; 

   
    while(fread(buffer, MAX_SECRET_BUF_SIZE, 1, encInfo->fptr_secret) > 0)
    {
       
        if(encode_data_to_image(buffer, MAX_SECRET_BUF_SIZE,
            encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
        {
            return e_failure;
        }
    }
    return e_success;
}



Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;
    while(fread(&ch, 1, 1, fptr_src) > 0)
    {
        fwrite(&ch, 1, 1, fptr_dest);
    }
    return e_success;
}