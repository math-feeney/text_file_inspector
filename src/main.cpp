/*
 * Author: Michael Feeney
 * filename: main.cpp
 * Date: 2025-11-17 
 * */
#include "header.h"
#ifdef LINUX_BUILD
#include "linux_header.h"
#endif

//NOTE: L1 data cache on test server is 48k
// turkeySalesData_AllYears.csv

int main(int argc, char *argv[])
{
    // this struct gets passed in to InitFile
    file_info file_info_out = {0};

    /*
     * file_info_out.file_desc <- file descriptor
     * file_info_out.file_size
     * file_info_out.col_num_guess 
     * file_info_out.first_row_size
     */
    
    printf("Reading from file: %s\n", "../test_file_good.csv");

    //This function's internals should depend on the platform
    InitFile("../data/test_file_good.csv", &file_info_out);
    
    // Using a fixed buffer size to simplify memory allocation
    size_t buffer_size = MAX_BUFF;
    
    // way overshoot the number of sections we'll actually need 
    offset_dict offset_array[(file_info_out.file_size / buffer_size) * 3] = {0};
    
    // set first value at offset_array equal to the offset of the beginning of the file
    // TODO: maybe add an option for setting this to
    // the beginning of the first row, if user wants to skip header
    //offset_array[0]->offset_begin = 0; // THIS is already zero I think
  
    //NOTE: this returns offset array index, 
    //which maybe we can use for checking
    //NOTE: this is also platform specific
    int offset_array_length = GetPartitionIndexes(offset_array, file_info_out.file_size, 
            file_info_out.file_desc, buffer_size);

    
    // define buffers 
    // NOTE: defining just a single buffer for now, which the 
    // checks will go through one at a time, 
    // TODO: figure out creating multiple buffers for multi-threading
    char read_buff[buffer_size];

    for(int i = 0; i < offset_array_length; i++)
    {
         // check if we're at the end of the offset arrays        
         if(!offset_array[i].block_length)
         {
            printf("Reached empty offset array member\n"); 
            break;
         }

         // zero out the buffer
         memset(read_buff, 0, sizeof(read_buff));
         if(lseek(file_info_out.file_desc, offset_array[i].offset_begin, SEEK_SET) < 0)
        {
           printf("Error getting file offset\n");
           return -1;
        }

        //TODO: this reads into the whole buffer
        //but we need to make sure only the designated 
        //amount from the offset is read
        //so it doesn't end in the middle of a line
        if(read(file_info_out.file_desc, read_buff, offset_array[i].block_length) < 0)
        {
            printf("Error reading rest of file\n");
            return -1;
        }

        // Search through block and identify issues
        CheckBlock(read_buff, DELIM, QUOTE, file_info_out.col_num_guess);
    }
        
    //////// TEST CODE: //////////////////////////////////////////////

#if 0
    printf("TEST CODE BELOW: ______________________________\n");
    printf("file_info->file_desc: %d\n", file_info_out.file_desc);
    printf("file_info->file_size: %lu\n", file_info_out.file_size);
    printf("file_info->col_num_guess: %d\n", file_info_out.col_num_guess);
    printf("file_info->first_row_size: %zu\n", file_info_out.first_row_size);
    printf("sizeof(off_t): %zu\n", sizeof(off_t));
    
    printf("DEBUG: offset_array[0].offset_begin: %zd\n", offset_array[0].offset_begin);
    printf("DEBUG: offset_array[0].block_length: %zd\n", offset_array[0].block_length);
    printf("DEBUG: offset_array[1].offset_begin: %zd\n", offset_array[1].offset_begin);
    printf("DEBUG: offset_array[1].block_length: %zd\n", offset_array[1].block_length);
    printf("DEBUG: offset_array[2].offset_begin: %zd\n", offset_array[2].offset_begin);
    printf("DEBUG: offset_array[2].block_length: %zd\n", offset_array[2].block_length);
#endif
	return 0;
}























