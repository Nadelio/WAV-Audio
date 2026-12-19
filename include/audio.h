#include <stdint.h>
#include <stdio.h>

typedef uint64_t u64;
typedef uint32_t u32;
typedef uint16_t u16;
typedef uint8_t u8;

typedef int64_t i64;
typedef int32_t i32;
typedef int16_t i16;
typedef int8_t i8;

typedef struct {
	char format_id[4]; //? ident "fmt "
	u32 block_size; //? chunk size - 8 bytes
	u16 audio_format; //? 1: PCM Integer, 3: IEEE 754 float
	u16 num_channels;
	u32 frequency; //? in hertz
	u32 bytes_per_sec; //? num bytes to read per second (`frequency * bytes_per_block`)
	u16 bytes_per_block; //? num bytes per block (`num_channels * bits_per_sample / 8`)
	u16 bits_per_sample;
} Metadata;

int write_metadata(Metadata* data, FILE* output_file);