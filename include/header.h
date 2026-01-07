#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

// included just to make individual byte 
// handling easier
typedef uint8_t uint8;
typedef uint16_t uint16;
typedef uint32_t uint32, bool32;
typedef uint64_t uint64;

typedef int8_t int8;
typedef int16_t int16;
typedef int32_t int32;
typedef int64_t int64;

// just doing this as a macro for now
// TODO: add user option to set delimiter
#define DELIM 0x2c
#define QUOTE 0x2
#define MAX_BUFF 4000000

//TODO: maybe do something like:
// #define GetColId(output) output >> 32
// Not sure if that will work

// CRLF defines, since I plan on maybe looking at binaries
static uint8 EOL_1 = 0x0d;
static uint8 EOL_2 = 0x0a;

// structs
struct file_info
{
    int file_desc;
    off_t file_size;
    int col_num_guess;
    size_t first_row_size;
};

struct running_stats
{
    uint64 row_count;
    uint64 bad_rows_found;
   
};

struct offset_dict
{
    off_t offset_begin;
    off_t block_length;
};

// function declarations
void FlipBool(bool32 *input_bool);
uint64 CheckLine(char *letter, uint8 delim, uint8 quote_char);
uint32 GetLineId(uint64 line_output);
bool32 GetColumnNumber(uint64 line_output);
bool32 GetInquoteFlag(uint64 line_output);
uint64 CheckBlock(char *letter, uint8 delim, uint8 quote_char, uint32 col_num_guess);
size_t GetBuffSize(size_t buff_size, size_t max_buff);
int GetPartitionIndexes(offset_dict *offset_array, off_t file_size, int file_desc, size_t  buffer_size);
int DEBUG_BREAKPOINT(void);

#endif
