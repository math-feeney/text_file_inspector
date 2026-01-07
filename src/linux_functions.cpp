/*
 *Linux platform specific functions
 * Author: Michael Feeney
 * Date: 2025-11-18 
 * */
#include "linux_header.h"

// function to open file and get stats
// returns zero if succeeded
int InitFile(const char *path, file_info *file_info_in)
{
    //buffer just to check to see when row 1 ends
    char check_letter = 'a';
    int delim_counter = 0;  
    struct stat file_stats;
    int letter_counter = 0;

    //open file
    file_info_in->file_desc = open(path, O_RDONLY);

    // check for file opening error
    if(file_info_in->file_desc < 0)
    {
        printf("Error opening file\n");
        return -1;
    }
    
    //get the stats of the file
    if(fstat(file_info_in->file_desc, &file_stats) < 0)
    {
        printf("Error getting file stats\n");
        return -2;
    }
    file_info_in->file_size = file_stats.st_size;
    if(!file_stats.st_size)
    {
        printf("Error: file size is 0\n"); 
    }
    // here we read one char at a time from the file in a loop
    // and count until we finish any CRLF chars
    while((check_letter != EOL_1) && (check_letter != EOL_2))
    {
        read(file_info_in->file_desc, &check_letter, 1);
        if(!check_letter)
        {
            printf("Error, NUL encountered in init_file\n");
            return -3;
        }
        letter_counter++;
        if(check_letter == DELIM)
        {
            delim_counter++; 
        }
    }
    while((check_letter == EOL_1) || (check_letter == EOL_2))
    {
        read(file_info_in->file_desc, &check_letter, 1);
        letter_counter++; 
    }

    // move file offset back one, since it advanced above
    // to check that it was past CRLF
    if(lseek(file_info_in->file_desc, -1, SEEK_CUR) == -1)
    {
        printf("Error seeking\n");
        return -4;
    }

    // store row size
    // NOTE: not 100% sure about the - 1 but I think that's right
    file_info_in->first_row_size = letter_counter - 1;
    file_info_in->col_num_guess = delim_counter + 1;
    
    return 0;
}

// Get partitions function
int GetPartitionIndexes(offset_dict *offset_array, off_t file_size, int file_desc, size_t buffer_size)
{
    // go through file and get the partition offsets
    // cast the buffer size to off_t to align with index
    buffer_size = (off_t)buffer_size;
    int offset_array_index = 1;
    off_t current_index = 0;
    char looking_char = 'a'; // this initial value is just a placeholder
    int last_index_num = 0;
    int last_block_size = 0;
    bool end_reached = false;
    
    while((current_index <= file_size) && (!end_reached))
    //while(current_index <= 80000) // FOR DEBUG
    {
        //reset looking char
        looking_char = 'a';
        //printf("DEBUG: %zd <= %zd\n", current_index, file_info_out.file_size);
        current_index += buffer_size;
        
        //check if we are outside the file, if so,
        //go back to end of last block and just index the next char 
        if(current_index > file_size)
        {
            last_index_num = offset_array_index;
            current_index -= (buffer_size - 1);
            offset_array[offset_array_index].offset_begin = current_index;
            end_reached = true;
        }
        //printf("DEBUG: incrementing index by buffer_size: %zd\n", current_index);

        // TODO: think about what happens if current index lands
        // on an EOL char
        while((looking_char != EOL_1) && (looking_char != EOL_2))
        {
            if(offset_array_index == last_index_num)
            {
              last_block_size++; 
            }
            lseek(file_desc, current_index, SEEK_SET);

            //int DEBUG_BYTES_READ = read(file_desc, &looking_char, 1);
            if(!read(file_desc, &looking_char, 1))
            {
                //printf("looking char inside NUL read: %c\n", looking_char); 
                //printf("hit a NUL while in seeking loop\n"); 
                //printf("DEBUG: current_index: %zd, file_size: %zd\n", current_index, file_size);
                offset_array[last_index_num].block_length = last_block_size;
                break;
            }

            current_index--;
            //printf("DEBUG: incrementing index by 1: %zd\n", current_index);
        }
           
        // TODO: this 2 is hard coded so we may need to change
        // in the test file, this skips the line feed, but that
        // may not work for every file
        current_index += 2; //NOTE: Play with this value///////////////////////////////
        offset_array[offset_array_index].offset_begin = current_index;

        //TODO: check if this should be current_index - 1?
        offset_array[offset_array_index - 1].block_length = 
             current_index  - offset_array[offset_array_index - 1].offset_begin;
        offset_array_index += 1;
    }
    
    return offset_array_index;
}

// This function writes an array of lines to some txt file output
//WriteLines();















