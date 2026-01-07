/*
 * Author: Michael Feeney
 * filename: functions.cpp
 * Date: 2025-11-23 
 * */
#include "header.h"

int DEBUG_BREAKPOINT(void)
{
    return 0;
}


// read through an array and check for issues
// NOTE: work in progress, still not sure how this will
// report issues
// NOTE: this function returns 0 if fails
//
uint64 CheckBlock(char *letter, uint8 delim, uint8 quote_char, uint32 col_num_guess)
{
    int index = 0;
    int row_count = 0;
    uint32 delim_count = 0;
    uint32 delim_guess = col_num_guess - 1;
    bool32 INQUOTE_FLAG = false;

    //Do a quick NUL check first
    if(!letter[index])
    {
        printf("Error in CheckBlock: nothing in input array\n"); 
        return 0;
    }
    // set row count to 1 now that we know there
    // is at least one character
    row_count = 1;
    
    while(letter[index])
    {
        // check for EITHER CR OR LF 
        while((letter[index] != EOL_1) && (letter[index] != EOL_2))
        {
            if(!letter[index])
            {
                printf("Error in CheckBlock: NUL char encountered\n");
                printf("at index: %d\n", index);

            }
                 
            // is char a quote ("))
            if(letter[index] == quote_char)
            {
                // flip the inquote_flag, then goto beginning
                INQUOTE_FLAG = INQUOTE_FLAG ^ 1;
                index++;
                continue;
            }
            if(!INQUOTE_FLAG)
            {
                if(letter[index] == DELIM)
                {
                    //TODO: column counter
                    delim_count++;
                    index++;
                }
                //printf("DEBUG: here is letter: %c\n", letter[index]);
                else
                {
                    // should be not in a quote and not a delimiter
                    index++;
                }
            }
            else
            {
                //currently in a quote
                index++;
            }
                
            //printf("DEBUG: %c\n", letter[index]);
        }
        if(INQUOTE_FLAG)
        {
            //TODO: instead of stopping the check,
            // make this make a note somewhere and move on  
            printf("Error: EOL open quote found at row: %d\n", row_count);
            return 0;
        }
        row_count++;
        // once we encounter any CRLF char,
        // check if number of columns matches our guess,
        // if not, handle it
        if(delim_count != delim_guess)
        {
            //stub breakpoint function
            DEBUG_BREAKPOINT();
            //TODO: instead of stopping the function,
            //have this just log the info somewhere and move on
            printf("Unexpected number of columns found in row: %d\n", row_count);
            printf("Expected: %u\n", col_num_guess);
            printf("Found: %u\n", delim_count + 1);
        }
        // reset delim_count
        delim_count = 0;

        // now get through the CRLF bytes
        while((letter[index] == EOL_1) || (letter[index] == EOL_2))
        {
           //do nothing
           index++;
        }
    }
    //do a final check to make sure a quote is not open
    if(INQUOTE_FLAG)
    {
        //TODO: handle error for EOL open quote
        //NOTE: might instead of error just return a 
        //flag for open quote
        printf("DEBUG: error EOL open quote\n");
        return 0;
    }
    //printf("DEBUG:\n");
    //printf("%d characters checked\n", index);
    //printf("%d rows checked\n", row_count);
    
    //column number guess
    uint64 BLOCK_OFFSET = (uint64)index << 32;
    uint64 COLGUESS = (delim_count + 1) << 8;

    return BLOCK_OFFSET|COLGUESS|INQUOTE_FLAG;
}

// NOTE: these Get functions are currently set up 
// to get bit info from the return value of CheckBlock()
uint32 GetLineId(uint64 line_output)
{
    if(!line_output)
    {
        //error
    }
    // line id will be most sig 32 bits of CheckLine return
    return line_output >> 32;
}

uint32 GetColumnNumber(uint64 line_output)
{
    if(!line_output)
    {
        // error 
    }
    // column number will be 1st half of least sig 32 bits
    return(line_output & 0xffff0000) >> 16;
}

bool32 GetInquoteFlag(uint64 line_output)
{
    if(!line_output)
    {
        // error 
    }
    // returns just least sig bit
    return line_output & 0x1;
}























